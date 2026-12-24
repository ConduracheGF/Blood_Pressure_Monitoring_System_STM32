/*
 * sys_io.h
 *
 *  Created on: 2 Oct 2026
 *      Author: Condurache Gabriel
 */

#ifndef HEADER_SYS_IO_H_
#define HEADER_SYS_IO_H_

#include <stdint.h>
#include <stdbool.h>

typedef struct {
	uint32_t deadline;
	bool running;
} SoftTimer_t;

extern volatile bool flagFor1ms;
extern volatile bool flagFor10ms;
extern volatile bool flagFor100ms;

void SYS_IO_Init();
uint32_t SYS_IO_Millis();
void SYS_IO_Timer_Start(SoftTimer_t *timer, uint32_t ms);
bool SYS_IO_Timer_Expired(const SoftTimer_t *timer);

#endif /* HEADER_SYS_IO_H_ */
