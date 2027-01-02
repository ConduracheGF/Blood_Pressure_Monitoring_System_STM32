/*
 * vitals.c
 *
 *  Created on: 18 Oct 2026
 *      Author: Condurache Gabriel
 */

#include <stdlib.h>
#include "Worker/Header/vitals.h"

static SystemData_t systemState = {0};

static uint16_t Random_Between(uint16_t minim, uint16_t maxim)
{
	return minim + rand() % (maxim - minim + 1);
}

void Vitals_Seed(uint32_t seed)
{
	srand(seed);
}

void Vitals_Generate(Vitals_t *vitals)
{
	vitals->dia = Random_Between(VITALS_DIA_MIN, VITALS_DIA_MAX);
	vitals->sys = Random_Between(VITALS_SYS_MIN, VITALS_SYS_MAX);
	vitals->bpm = Random_Between(VITALS_BPM_MIN, VITALS_BPM_MAX);

	if (vitals->sys < vitals->dia + VITALS_MIN_DIFFERENCE)
	{
		vitals->sys = vitals->dia + VITALS_MIN_DIFFERENCE;
	}
}

SystemData_t* System_Get_State()
{
	return &systemState;
}
