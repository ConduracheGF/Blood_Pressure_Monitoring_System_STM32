/*
 * bmp.c
 *	Structura BMP:
 *		ANTET (14 biti - fisier) + IMAGINE (40 octeti)
 *			octetul 0-1 = semnatura BM
 *			octetul 10 = locul de inceput a pixelilor in fisier
 *			octetul 18 = latime
 *			octetul 22 = inaltime
 *						 inaltime pozitiva = randurile sunt de jos in sus
 *			octetul 28 = biti pe pixel (24 sau 32)
 *			octetul 30 = compresie
 *						 valoarea 0 => necomprimat
 *						 valoarea 3 => BITFIELDS (acceptat doar pe 32 de biti, cu ordinea B,G,R,A)
 *		Fiecare rand e completat cu 0 pana la multiplu de 4 octeti
 *		Pe 32 de biti fiecare pixel are B, G, R si alfa (alfa se ignora)
 *
 *	Poza se citeste in grupuri de BMP_ROWS_PER_READ randuri. Ordinea in care se deseneaza
 *	grupurile da animatia. Fiecare grup se citeste o singura data.
 *
 *  Created on: 13 Oct 2026
 *      Author: Condurache Gabriel
 */

#include <stdbool.h>
#include "Gfx/Header/bmp.h"
#include "Utils/Header/lcd.h"
#include "Utils/Header/cardFS.h"

#define BMP_HEADER_SIZE 54
#define BMP_SIGNATURE 0x4D42
#define BMP_MAX_BYTES_PER_PIXEL 4
#define BMP_ROWS_PER_READ 8
#define BMP_BLINDS_STRIDE 6 // pentru jaluzele: fiecare al 6-lea grup

static uint8_t chunkBuffer[LCD_WIDTH * BMP_MAX_BYTES_PER_PIXEL * BMP_ROWS_PER_READ]; // Randul din fisier contine B,G,R (+ alfa pe 32 de biti)
static uint16_t pixelBuffer[LCD_WIDTH];

typedef struct {
	bool active;
	uint16_t x;
	uint16_t y;
	int32_t width;
	int32_t height;
	bool bottomUp;
	int32_t bytesPerPixel;
	uint32_t rowSize;
	uint32_t dataOffset;
	Transition_t transition;
	int32_t chunkCount;
	int32_t step; // numarul de grupuri deja desenate
	int32_t nextFileChunk; // grupul care urmeaza sa fie desenat
} BmpPlayer_t;

static BmpPlayer_t player = {0};

static uint16_t Read16(const uint8_t *data)
{
	return data[0] | (data[1] << 8);
}

static uint32_t Read32(const uint8_t *data)
{
	return data[0] | (data[1] << 8) | (data[2] << 16) | ((uint32_t) data[3] << 24);
}

static int32_t File_Chunk_For_Step()
{
	int32_t _count = player.chunkCount;
	int32_t _step = player.step;
	int32_t _visual = _step;

	switch (player.transition)
	{
		case TRANSITION_WIPE_DOWN:
			_visual = _step;
			break;
		case TRANSITION_WIPE_UP:
			_visual = _count - 1 - _step;
			break;
		case TRANSITION_OPEN_CENTER:
			// mijloc apoi se repeta regula: sub, deasupra
			int32_t _center = (_count - 1) / 2;
			_visual = _center + ((_step % 2) ? (_step + 1) / 2 : -(_step / 2));
			break;
		case TRANSITION_CLOSE_EDGES:
			// regula de tranzitie: sus, jos pana la intersectia scrierilor
			_visual = (_step % 2 == 0) ? (_step / 2) : (_count - 1 - _step / 2);
			break;
		case TRANSITION_BLINDS:
			// seria 0: grupurile pare, seria 1: grupurile impare
			int32_t _remaining = _step;
			for (int32_t _group = 0; _group < BMP_BLINDS_STRIDE; _group++)
			{
				int32_t _size = (_count - _group + BMP_BLINDS_STRIDE - 1) / BMP_BLINDS_STRIDE;
				if (_remaining < _size)
				{
					_visual = _remaining * BMP_BLINDS_STRIDE + _group;
					break;
				}
				_remaining -= _size;
			}
			break;
		default:
			return _step;
	}
	return player.bottomUp ? (_count - 1 - _visual) : _visual;
}

void BMP_Abort()
{
	if (player.active)
	{
		FS_Close();
		player.active = false;
	}
}

BmpStatus_t BMP_Begin(const char *name, uint16_t x, uint16_t y, Transition_t transition)
{
	uint8_t _header[BMP_HEADER_SIZE];
	uint16_t _bytesRead;

	BMP_Abort();
	if (FS_Open(name) != FS_NORMAL) {
		return BMP_ERROR_OPEN;
	}

	if (FS_Read(_header, BMP_HEADER_SIZE, &_bytesRead) != FS_NORMAL || _bytesRead != BMP_HEADER_SIZE)
	{
		FS_Close();
		return BMP_ERROR_READ;
	}

	uint32_t _dataOffset = Read32(&_header[10]);
	int32_t _width = (int32_t) Read32(&_header[18]);
	int32_t _height = (int32_t) Read32(&_header[22]);
	uint16_t _bitiPerPixel = Read16(&_header[28]);
	uint32_t _compression = Read32(&_header[30]);

	bool _bottomUp = (_height > 0);

	if (_height < 0)
	{
		_height = -_height;
	}

	bool _supportedBytes = (_bitiPerPixel == 24 && _compression == 0) ||
			(_bitiPerPixel == 32 && (_compression == 0 || _compression == 3));

	if (Read16(&_header[0]) != BMP_SIGNATURE || !_supportedBytes || _width <= 0 || _height == 0)
	{
		FS_Close();
		return BMP_ERROR_SIZE;
	}

	player.active = true;
	player.x = x;
	player.y = y;
	player.width = _width;
	player.height = _height;
	player.bottomUp = _bottomUp;
	player.bytesPerPixel = _bitiPerPixel / 8;
	player.rowSize = (uint32_t)((_width * player.bytesPerPixel + 3) & ~3);
	player.dataOffset = _dataOffset;
	player.transition = (transition < TRANSITION_COUNT) ? transition : TRANSITION_NONE;
	player.chunkCount = (_height + BMP_ROWS_PER_READ - 1) / BMP_ROWS_PER_READ;
	player.step = 0;
	player.nextFileChunk = -1; // prima citire cere cautare la inceputul pixelilor

	return BMP_IN_PROGRESS;
}

BmpStatus_t BMP_Step()
{
	if (!player.active) {
		return BMP_NORMAL;
	}

	int32_t _fileChunk = File_Chunk_For_Step();
	int32_t _firstRow = _fileChunk * BMP_ROWS_PER_READ;
	int32_t _rowsNow = player.height - _firstRow;
	uint16_t _bytesRead;

	if (_rowsNow > BMP_ROWS_PER_READ)
	{
		_rowsNow = BMP_ROWS_PER_READ;
	}

	// Cautare in fisier doar cand grupul nu urmeaza imediat dupa cel citit anterior
	if (_fileChunk != player.nextFileChunk &&
		FS_Seek(player.dataOffset + (uint32_t)_firstRow * player.rowSize) != FS_NORMAL)
	{
		BMP_Abort();
		return BMP_ERROR_READ;
	}

	uint32_t _needed = (_rowsNow - 1) * player.rowSize + player.width * player.bytesPerPixel;
	if (FS_Read(chunkBuffer, _rowsNow * player.rowSize, &_bytesRead) != FS_NORMAL || _bytesRead < _needed)
	{
		BMP_Abort();
		return BMP_ERROR_READ;
	}
	player.nextFileChunk = _fileChunk + 1;

	for (int32_t _index = 0; _index < _rowsNow; _index++){
		const uint8_t *_rowData = &chunkBuffer[_index * player.rowSize];

		// Conversie RGB565
		for (int32_t _column = 0; _column < player.width; _column++) {
			uint8_t _blue = _rowData[_column * player.bytesPerPixel];
			uint8_t _green = _rowData[_column * player.bytesPerPixel + 1];
			uint8_t _red = _rowData[_column * player.bytesPerPixel + 2];
			pixelBuffer[_column] = ((_red & 0x0F8) << 8) | ((_green & 0xFC) << 3) | (_blue >> 3);
		}

		int32_t _fileRow = _firstRow + _index;
		uint16_t _screenRow = player.bottomUp ? (player.y + player.height - 1 - _fileRow) : (player.y + _fileRow);
		LCD_Set_Window(player.x, _screenRow, player.x + player.width - 1, _screenRow);
		LCD_Write_Pixels(pixelBuffer, player.width);
	}

	player.step++;
	if (player.step >= player.chunkCount)
	{
		BMP_Abort();
		return BMP_NORMAL;
	}
	return BMP_IN_PROGRESS;
}

BmpStatus_t BMP_Draw_File(const char *name, uint16_t x, uint16_t y)
{
	BmpStatus_t _status = BMP_Begin(name, x, y, TRANSITION_NONE);

	while (_status == BMP_IN_PROGRESS)
	{
		_status = BMP_Step();
	}
	return _status;
}
