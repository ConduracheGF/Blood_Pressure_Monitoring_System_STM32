/*
 * screens.c
 *
 *  Created on: 4 Oct 2026
 *      Author: Condurache Gabriel
 */

#include <stdio.h>
#include <stdbool.h>
#include "UI/Header/screens.h"
#include "UI/Header/widgets.h"
#include "UI/Header/layout.h"
#include "Gfx/Header/gfx.h"
#include "Gfx/Header/bmp.h"
#include "Utils/Header/touchscreen.h"
#include "Utils/Header/lcd.h"
#include "IO/Header/sys_io.h"

#define PRESSURE_TEXT_SCALE 4

#if UI_DEBUG_ZONE
#define DEBUG_ZONE(zone) GFX_Draw_Border((zone)->x, (zone)->y, (zone)->width, (zone)->height, 2, CULOARE_ROSU)
#else
#define DEBUG_ZONE(zone)
#endif

static const Rect_t zoneStart = LAYOUT_ZONE_START;
static const Rect_t zoneBack = LAYOUT_ZONE_BACK;
static const Rect_t zoneStop = LAYOUT_ZONE_STOP;
static const Rect_t zoneRestart = LAYOUT_ZONE_RESTART;
static const Rect_t zoneView = LAYOUT_ZONE_VIEW;
static const Rect_t pressureField = LAYOUT_PRESSURE_FIELD;

static uint16_t heartFilledRows = 0;

static void Draw_Image(const char *name)
{
	uint32_t _start = SYS_IO_Millis(); // TEMPORAR
	BmpStatus_t _status = BMP_Draw_File(name, 0, 0);
	uint32_t _elapsed = SYS_IO_Millis() - _start;	// TEMPORAR
	if (_status != BMP_NORMAL)
	{
		char _text[32];
		GFX_Clear(UI_COLOR_BACKGROUND);
		snprintf(_text, sizeof(_text), "%s BMP: %d", name, _status);
		GFX_Draw_Text(10, 10, _text, CULOARE_ROSU, UI_COLOR_BACKGROUND, 2);
	}
	char _time[16];	// TEMPORAR
	snprintf(_time, sizeof(_time), "%lu MS", _elapsed);	// TEMPORAR
	GFX_Draw_Text(5, LCD_HEIGHT - 20, _time, CULOARE_ALB, CULOARE_NEGRU, 2);	// TEMPORAR
}

/*
 * Verifica daca punctul scalat (nx, ny) unde 10 = 1.0 este in interiorul inimii
 * Ecuatia: (x^2 + y^2 - 1)^3 - x^2 * y^3 <= 0
 */
static bool Heart_Inside(int32_t nx, int32_t ny)
{
	int32_t _x2 = nx * nx;
	int32_t _y2 = ny * ny;
	int32_t _a = _x2 + _y2 - 100;
	int32_t _a3 = _a * _a * _a;
	int32_t _produs = _x2 * _y2 * ny * 10;
	return (_a3 - _produs) <= 0;
}

static void Heart_Draw_Row(uint16_t y)
{
	int32_t _height = (int32_t)(LAYOUT_HEART_BOTTOM_Y - LAYOUT_HEART_TOP_Y);
	int32_t _ny = 12 - (23 * (int32_t)(y - LAYOUT_HEART_TOP_Y)) / _height;

	int16_t _startOffset = -1;
	int16_t _endOffset = -1;

	for (uint16_t dx = 0; dx <= LAYOUT_HEART_HALF_W; dx++)
	{
		int32_t _nx = (12 * (int32_t)dx) / (int32_t)LAYOUT_HEART_HALF_W;

		if (Heart_Inside(_nx, _ny))
		{
			if (_startOffset < 0)
			{
				_startOffset = (int16_t)dx;
			}
			_endOffset = (int16_t)dx;
		} else if (_startOffset >= 0)
		{
			break;
		}
	}

	if (_startOffset >= 0)
	{
		uint16_t _width = (uint16_t)(_endOffset - _startOffset + 1);

		// Jumatate dreapta
		LCD_Fill_Rect(LAYOUT_HEART_CENTER_X + _startOffset, y, _width, 1, CULOARE_ROSU);

		// Jumatate stanga prin oglindire
		if (_endOffset > 0)
		{
			LCD_Fill_Rect(LAYOUT_HEART_CENTER_X - _endOffset, y, _width, 1, CULOARE_ROSU);
		}
	}
}

static bool Zone_Pressed(const Rect_t *zone)
{
	TouchPoint_t _point;
	return Touch_Get_Point(&_point) && Widget_Contains(zone, _point.x, _point.y);
}

void Screen_Logo_Draw()
{
	Draw_Image(IMAGE_LOGO);
}

void Screen_Project_Draw()
{
	Draw_Image(IMAGE_PROJECT);
}

void Screen_Start_Draw()
{
	Draw_Image(IMAGE_START);
	DEBUG_ZONE(&zoneStart);
}

void Screen_Menu_Draw()
{
	Draw_Image(IMAGE_MENU);
	DEBUG_ZONE(&zoneRestart);
	DEBUG_ZONE(&zoneView);
}

void Screen_Measure_Draw()
{
	Draw_Image(IMAGE_MEASURE);
	DEBUG_ZONE(&zoneStop);
}

static bool compareThreshold(uint16_t prag)
{
	return (prag > 100) ? true : false;
}

void Screen_Results_Draw(uint16_t sys, uint16_t dia, uint16_t bpm)
{
	char _text[24];

	Draw_Image(IMAGE_RESULTS);

	snprintf(_text, sizeof(_text), "%u", sys);
	if (compareThreshold(sys)){
		GFX_Draw_Text_Overlay(LAYOUT_RESULT_SYS_X100, LAYOUT_RESULT_SYS_Y, _text, UI_COLOR_OVERLAY, LAYOUT_RESULT_SCALE);
	} else {
		GFX_Draw_Text_Overlay(LAYOUT_RESULT_SYS_X, LAYOUT_RESULT_SYS_Y, _text, UI_COLOR_OVERLAY, LAYOUT_RESULT_SCALE);
	}

	snprintf(_text, sizeof(_text), "%u", dia);
	if (compareThreshold(dia))
	{
		GFX_Draw_Text_Overlay(LAYOUT_RESULT_DIA_X100, LAYOUT_RESULT_DIA_Y, _text, UI_COLOR_OVERLAY, LAYOUT_RESULT_SCALE);
	} else {
		GFX_Draw_Text_Overlay(LAYOUT_RESULT_DIA_X, LAYOUT_RESULT_DIA_Y, _text, UI_COLOR_OVERLAY, LAYOUT_RESULT_SCALE);
	}

	snprintf(_text, sizeof(_text), "%u", bpm);
	if (compareThreshold(bpm))
	{
		GFX_Draw_Text_Overlay(LAYOUT_RESULT_BPM_X100, LAYOUT_RESULT_BPM_Y, _text, UI_COLOR_OVERLAY, LAYOUT_RESULT_SCALE);
	} else {
		GFX_Draw_Text_Overlay(LAYOUT_RESULT_BPM_X, LAYOUT_RESULT_BPM_Y, _text, UI_COLOR_OVERLAY, LAYOUT_RESULT_SCALE);
	}

	DEBUG_ZONE(&zoneBack);
}

void Screen_Measure_Begin()
{
	heartFilledRows = 0;
}

void Screen_Measure_Update(uint8_t progressPercent, uint16_t pressure)
{
	char _text[16];
	uint16_t _totalRows = LAYOUT_HEART_BOTTOM_Y - LAYOUT_HEART_TOP_Y;
	uint16_t _newRows = (uint32_t)progressPercent * _totalRows / 100;

	for (uint16_t _row = heartFilledRows; _row < _newRows; _row++)
	{
		uint16_t _y = LAYOUT_HEART_BOTTOM_Y - _row;
		Heart_Draw_Row(_y);
	}
	if (_newRows > heartFilledRows)
	{
		heartFilledRows = _newRows;
	}

	snprintf(_text, sizeof(_text), "%3u", pressure);
	uint16_t _textY = pressureField.y + (pressureField.height - GFX_Text_Height(LAYOUT_RESULT_SCALE)) / 2;
	LCD_Fill_Rect(pressureField.x, pressureField.y, pressureField.width, pressureField.height, UI_COLOR_FIELD);
	Widget_Draw_Text_Centered(&pressureField, _textY, _text, UI_COLOR_OVERLAY, LAYOUT_RESULT_SCALE);
}

static bool Button_Pressed(const Button_t *button)
{
	TouchPoint_t _point;
	return Touch_Get_Point(&_point) && Widget_Contains(&button->area, _point.x, _point.y);
}

bool Screen_Start_Pressed()
{
	return Zone_Pressed(&zoneStart);
}

bool Screen_Back_Pressed()
{
	return Zone_Pressed(&zoneBack);
}

bool Screen_Stop_Pressed()
{
	return Zone_Pressed(&zoneStop);
}

bool Screen_Restart_Pressed()
{
	return Zone_Pressed(&zoneRestart);
}

bool Screen_View_Pressed()
{
	return Zone_Pressed(&zoneView);
}
