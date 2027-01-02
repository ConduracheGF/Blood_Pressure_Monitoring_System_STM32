/*
 * display.c
 *	LOGO -> PROJECT -> START -> MEASURE -> RESULTS -> MENU
 *  Created on: 19 Oct 2026
 *      Author: Condurache Gabriel
 */

#include "Worker/Header/display.h"
#include "main.h"
#include "Worker/Header/vitals.h"
#include "UI/Header/screens.h"
#include "Utils/Header/cardFS.h"
#include "Utils/Header/lcd.h"
#include "Utils/Header/touchscreen.h"
#include "IO/Header/sys_io.h"
#include "IO/Header/touchscreen_io.h"
#include "Worker/Header/acquisition.h"

static DisplayState_t displayState;
static uint32_t displayTimerMS = 0;
static uint8_t lastProgress = 0;
static bool measureStarted = false;
static bool screenWasBusy = false;

static void Enter_Logo()
{
	Screen_Show(SCREEN_LOGO);
	displayState = DISPLAY_LOGO;
}

static void Enter_Project()
{
	Screen_Show(SCREEN_PROJECT);
	displayState = DISPLAY_PROJECT;
}

static void Enter_Start()
{
	Screen_Show(SCREEN_START);
	displayState = DISPLAY_START;
}

static void Enter_Menu()
{
	Screen_Show(SCREEN_MENU);
	displayState = DISPLAY_MENU;
}

static void Enter_Results()
{
	SystemData_t *_data = System_Get_State();

	Screen_Set_Results(
			_data->finalResults.sys,
			_data->finalResults.dia,
			_data->finalResults.bpm
	);
	Screen_Show(SCREEN_RESULTS);
	displayState = DISPLAY_RESULTS;
}

static void Enter_Measure()
{
	Screen_Show(SCREEN_MEASURE);
	measureStarted = false;
	displayState = DISPLAY_MEASURE;
}

static void Update_Measure()
{
	SystemData_t *_data = System_Get_State();

	if (_data->resultsReady)
	{
		Enter_Results();
		return;
	}

	if (_data->progressPercent != lastProgress)
	{
		Screen_Measure_Update(_data->progressPercent, _data->cuffPressure);
		lastProgress = _data->progressPercent;
	}
}

void Display_Init()
{
	LCD_Lock();
	LCD_Init_Start();
	displayState = DISPLAY_BOOT;
}

void Display_Run()
{
	// displayState Machine din touch => asincron
	Touch_IO_Process();

	// Initiem conversia = IDLE & LCD nu deseneaza
	if (flagFor10ms && touchState == TOUCH_STATE_IDLE && !LCD_IsLocked() && !Screen_Busy()) {
		flagFor10ms = false;
		touchState = TOUCH_STATE_PREP_Z;
	}

	// Eveniment la 1 ms
	if (flagFor1ms){
		flagFor1ms = false;

		if (Screen_Busy())
		{
			if (touchState == TOUCH_STATE_IDLE || touchState == TOUCH_STATE_DATA_READY)
			{
				LCD_Lock();
				Screen_Run();
				LCD_Unlock();
			}
			screenWasBusy = true;
		} else {
			if (screenWasBusy)
			{
				Touch_Flush();
				screenWasBusy = false;
			}
			switch (displayState)
			{
				case DISPLAY_BOOT:
					LCD_Init_Run();
					if (LCD_Init_Done())
					{
						FS_Mount();
						Enter_Logo();
						LCD_Unlock();
						displayTimerMS = 0;
					}
					break;
				case DISPLAY_LOGO:
					displayTimerMS++;
					if (displayTimerMS >= DISPLAY_LOGO_TIME_MS)
					{
						LCD_Lock();
						Enter_Project();
						LCD_Unlock();
						displayTimerMS = 0;
					}
					break;
				case DISPLAY_PROJECT:
					displayTimerMS++;
					if (displayTimerMS >= DISPLAY_PROJECT_TIME_MS)
					{
						LCD_Lock();
						Enter_Start();
						LCD_Unlock();
						displayTimerMS = 0;
					}
					break;
				case DISPLAY_START:
					if (Screen_Start_Pressed())
					{
						LCD_Lock();
						Enter_Measure();
						LCD_Unlock();
					}
					break;
				case DISPLAY_MEASURE:
					if (!measureStarted)
					{
						LCD_Lock();
						Acquisition_Start();
						Screen_Measure_Begin();
						LCD_Unlock();
						lastProgress = 255;
						measureStarted = true;
						break;
					}

					if (Screen_Stop_Pressed())
					{
						Acquisition_Stop();
						LCD_Lock();
						Enter_Start();
						LCD_Unlock();
						break;
					}

					if (touchState == TOUCH_STATE_IDLE)
					{
						LCD_Lock();
						Update_Measure();
						LCD_Unlock();
					}
					break;
				case DISPLAY_RESULTS:
					if (Screen_Back_Pressed())
					{
						LCD_Lock();
						Enter_Menu();
						LCD_Unlock();
					}
					break;
				case DISPLAY_MENU:
					if (Screen_Restart_Pressed())
					{
						LCD_Lock();
						Enter_Measure();
						LCD_Unlock();
					}
					else if (Screen_View_Pressed())
					{
						LCD_Lock();
						Enter_Results();
						LCD_Unlock();
					}
					break;
			}
		}
	}
	__WFI();
}
