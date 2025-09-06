#include "sys.h"
#include "config.h"

T_emBalanceCarParam BalParam;




bool OverTimeMsCounter(uint32_t StartTime, uint32_t OverTime)
{
	uint32_t end_time = 0;
	uint32_t system_runtime = 0;

	end_time = StartTime + OverTime;
	system_runtime = GetSystemRunTimeMs();

	if(system_runtime >= end_time)
		return AK_TRUE;
	else
		return AK_FALSE;
}

uint32_t GetSystemRunTimeMs(void)
{
	return BalParam.SysParam.SystemRunTimeMs;
}



