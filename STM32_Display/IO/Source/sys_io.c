/*
 * sys_io.c
 *
 *  Created on: 2 Oct 2026
 *      Author: Condurache Gabriel
 */

#include "main.h"
#include "IO/Header/sys_io.h"

extern TIM_HandleTypeDef htim2;

volatile bool flagFor1ms = false;
volatile bool flagFor10ms = false;
volatile bool flagFor100ms = false;

static volatile uint32_t msCounter = 0;

void SYS_IO_Init()
{
	HAL_TIM_Base_Start_IT(&htim2);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	static uint8_t _count10ms = 0;
	static uint8_t _count100ms = 0;

	if (htim->Instance != TIM2)
	{
		return;
	}

	msCounter++;
	flagFor1ms = true;

	if (++_count10ms >= 10) {
		flagFor10ms = true;
		_count10ms = 0;
	}

	if (++_count100ms >= 100) {
		flagFor100ms = true;
		_count100ms = 0;
	}
}

uint32_t SYS_IO_Millis()
{
	return msCounter;
}

void SYS_IO_Timer_Start(SoftTimer_t *timer, uint32_t ms)
{
	timer->deadline = msCounter + ms;
	timer->running = true;
}

bool SYS_IO_Timer_Expired(const SoftTimer_t *timer)
{
	return timer->running && ((int32_t)(msCounter - timer->deadline) >= 0);
}
