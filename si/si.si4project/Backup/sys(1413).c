#include "sys.h"

volatile uint32_t SystemRunTimeMs = 0;

bool OverTimeMsCounter(uint32_t StartTime, uint32_t OverTime)
{
	uint32_t end_time = 0;
	uint32_t system_runtime = 0;

	end_time = StartTime + OverTime;
	system_runtime = GetSystemTimerMsCounter();

	if(system_runtime >= end_time)
		return AK_TRUE;
	else
		return AK_FALSE;
}

uint32_t GetSystemTimerMsCounter(void)
{
	return SystemRunTimeMs;
}



