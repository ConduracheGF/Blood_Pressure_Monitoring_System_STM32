/*
 * acquisition.c
 *
 *  Created on: 8 Nov 2026
 *      Author: Condurache Gabriel
 */
#include "Worker/Header/acquisition.h"
#include "Worker/Header/vitals.h"
#include "IO/Header/sys_io.h"

static AcquisitionState_t acqState = ACQ_STATE_IDLE;
static uint32_t acqStartMS = 0;

void Acquisition_Init()
{
	acqState = ACQ_STATE_IDLE;
}

void Acquisition_Start()
{
	SystemData_t *_sysData = System_Get_State();
	Vitals_Seed(SYS_IO_Millis());
	acqState = ACQ_STATE_INFLATING;
	acqStartMS = SYS_IO_Millis();

	_sysData->resultsReady = false;
}

void Acquisition_Stop()
{
	SystemData_t *_sysData = System_Get_State();
	acqState = ACQ_STATE_IDLE;

	_sysData->resultsReady = false;
	_sysData->cuffPressure = 0;
	_sysData->progressPercent = 0;
}

void Acquisition_Run()
{
	SystemData_t *_sysData = System_Get_State();
	uint32_t _elapsedMS = SYS_IO_Millis() - acqStartMS;

	switch (acqState)
	{
		case ACQ_STATE_INFLATING:
			if (_elapsedMS <= 4000)
			{
				_sysData->cuffPressure = (_elapsedMS * 180) / 4000;
				_sysData->progressPercent = (_elapsedMS * 50) / 4000;
			} else {
				acqState = ACQ_STATE_MEASURING;
			}
			break;
		case ACQ_STATE_MEASURING:
			if (_elapsedMS <= 10000)
			{
				_sysData->cuffPressure = 180 - ((_elapsedMS - 4000) * 140) / 6000;
				_sysData->progressPercent = 50 + ((_elapsedMS - 4000) * 50) / 6000;
			} else {
				acqState = ACQ_STATE_COMPUTING;
			}
			break;
		case ACQ_STATE_COMPUTING:
			Vitals_Generate(&_sysData->finalResults);
			_sysData->resultsReady = true;
			acqState = ACQ_STATE_FINISHED;
			break;
		default:
			/*
			 *  Se asteapta Start sau Stop
			 *  Suntem in IDLE sau Finished
			 */
			break;
	}
}
