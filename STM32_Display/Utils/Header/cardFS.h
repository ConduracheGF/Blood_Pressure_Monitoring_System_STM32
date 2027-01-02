/*
 * cardFS.h
 *
 *  Created on: 10 Oct 2026
 *      Author: Condurache Gabriel
 */

#ifndef HEADER_CARDFS_H_
#define HEADER_CARDFS_H_

#include <stdint.h>

#define FS_MAX_NAME_LENGTH 13

typedef enum {
	FS_NORMAL,
	FS_ERROR_MOUNT,
	FS_ERROR_OPEN,
	FS_ERROR_READ
} FsStatus_t;

FsStatus_t FS_Mount();
FsStatus_t FS_Open(const char *name);
FsStatus_t FS_Read(void *buffer, uint16_t length, uint16_t *bytesRead);
FsStatus_t FS_Seek(uint32_t offset);
void FS_Close();

#endif /* HEADER_CARDFS_H_ */
