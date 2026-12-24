/*
 * vitals.h
 *
 *	Pentru simularea valorilor corespunzatoare generate aleatoriu
 *
 *  Created on: 18 Oct 2026
 *      Author: Condurache Gabriel
 */

#ifndef HEADER_VITALS_H_
#define HEADER_VITALS_H_

#include <stdint.h>
#include <stdbool.h>

// SYS > DIA minim 20
#define VITALS_MIN_DIFFERENCE 20

#define VITALS_SYS_MIN 80
#define VITALS_SYS_MAX 180
#define VITALS_DIA_MIN 50
#define VITALS_DIA_MAX 110
#define VITALS_BPM_MIN 50
#define VITALS_BPM_MAX 110

typedef struct {
	uint16_t sys;
	uint16_t dia;
	uint16_t bpm;
} Vitals_t;

typedef struct {
	uint16_t cuffPressure;
	uint8_t progressPercent;
	bool isMeasuring;
	bool resultsReady;
	Vitals_t finalResults;
} SystemData_t;

void Vitals_Seed(uint32_t seed);
void Vitals_Generate(Vitals_t *vitals);
void Vitals_Simulation_Init();
void Vitals_Simulation_Step(uint32_t elapsedMS);
SystemData_t* System_Get_State();

#endif /* HEADER_VITALS_H_ */
