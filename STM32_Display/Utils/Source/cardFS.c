/*
 * cardFS.c
 *
 *  Created on: 10 Oct 2026
 *      Author: Condurache Gabriel
 */

#include <stdio.h>

#include "ff.h"
#include "Utils/Header/cardFS.h"

static FATFS fileSystem;
static FIL file;

/*
 * Se citeste sectorul de boot
 * Se verifica FAT ul si intoarce statusul
 */
FsStatus_t FS_Mount()
{
	FRESULT _result = f_mount(&fileSystem, "0:", 1);
	if (_result != FR_OK)
	{
		return FS_ERROR_MOUNT;
	}
	return FS_NORMAL;
}

// Se deschide fisierul din radacina cardului: blocul 0 de memorie
FsStatus_t FS_Open(const char *name)
{
	char _path[FS_MAX_NAME_LENGTH + 4];
	snprintf(_path, sizeof(_path), "0:/%s", name);

	FRESULT _result = f_open(&file, _path, FA_READ);
	if (_result != FR_OK) {
		return FS_ERROR_OPEN;
	}
	return FS_NORMAL;
}

FsStatus_t FS_Read(void *buffer, uint16_t length, uint16_t *bytesRead)
{
	UINT _readCount = 0;
	FRESULT _result = f_read(&file, buffer, length, &_readCount);
	*bytesRead = _readCount;

	if (_result != FR_OK) {
		return FS_ERROR_READ;
	}
	return FS_NORMAL;
}

FsStatus_t FS_Seek(uint32_t offset)
{
	FRESULT _result = f_lseek(&file, offset);

	if (_result != FR_OK) {
		return FS_ERROR_READ;
	}
	return FS_NORMAL;
}

void FS_Close()
{
	f_close(&file);
}
