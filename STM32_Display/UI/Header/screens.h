/*
 * screens.h
 *
 *  Created on: 4 Oct 2026
 *      Author: Condurache Gabriel
 */

#ifndef HEADER_SCREENS_H_
#define HEADER_SCREENS_H_

#include <stdint.h>
#include <stdbool.h>
#include "Gfx/Header/bmp.h"

typedef enum {
	SCREEN_LOGO,
	SCREEN_PROJECT,
	SCREEN_START,
	SCREEN_MEASURE,
	SCREEN_RESULTS,
	SCREEN_MENU,
	SCREEN_COUNT
} ScreenId_t;

// Ecrane din poze
void Screen_Show(ScreenId_t screen);
void Screen_Run();
bool Screen_Busy();
void Screen_Set_Transition(ScreenId_t screen, Transition_t transaction);
void Screen_Set_Results(uint16_t sys, uint16_t dia, uint16_t bpm);

// Masurare cu bara colorata si presiunea din manseta
void Screen_Measure_Begin();
void Screen_Measure_Update(uint8_t progressPercent, uint16_t pressure);

// Zonele de atingere
bool Screen_Start_Pressed();
bool Screen_Stop_Pressed();
bool Screen_Restart_Pressed();
bool Screen_Back_Pressed();
bool Screen_View_Pressed();

#endif /* HEADER_SCREENS_H_ */
