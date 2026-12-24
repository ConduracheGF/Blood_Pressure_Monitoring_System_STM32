/*
 * vitals.c
 *
 *  Created on: 18 Oct 2026
 *      Author: Condurache Gabriel
 */

#include <stdlib.h>
#include "Worker/Header/vitals.h"

static SystemData_t systemState = {0};
static Vitals_t tempVitals = {0};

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

void Vitals_Simulation_Init()
{
	systemState.isMeasuring = true;
	systemState.resultsReady = false;
	systemState.progressPercent = 0;
	systemState.cuffPressure = 0;

	Vitals_Generate(&tempVitals);
	systemState.finalResults = tempVitals;
}

void Vitals_Simulation_Step(uint32_t elapsedMS)
{
	uint32_t totalDurationMS = 10000;

	if (elapsedMS >= totalDurationMS)
	{
		systemState.isMeasuring = false;
		systemState.resultsReady = true;
		systemState.progressPercent = 100;
		return;
	}

	uint8_t _progress = (uint32_t)elapsedMS * 100 / totalDurationMS;
	uint16_t _simulatedPressure = _progress * 180 / 100;

	systemState.progressPercent = _progress;
	systemState.cuffPressure = _simulatedPressure;
}

SystemData_t* System_Get_State()
{
	return &systemState;
}
