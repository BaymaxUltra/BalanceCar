#include "sys.h"
#include "config.h"

T_emBalanceCarParam BalParam;


//////////////////////////////////////////////////////////////
//  函 数 名   : memset
//	参	  数: *dest目标数组、char填充字符、len填充长度
//  作     者: Baymax
//  生成日期   : 2025-07-09
//  功能描述   : 用于快速填充数组
//////////////////////////////////////////////////////////////
void memset_stm(void *dest, u8 tempchar, int len)
{
	int i = 0;
	u8 *pDest;

	pDest = (u8*)dest;

	for(i=0;i<len;i++)
		pDest[i] = tempchar;
}

//////////////////////////////////////////////////////////////
//  函 数 名   : memcpy
//	参	  数: *dest目标数组、*src源数组、len复制长度
//  作     者: Baymax
//  生成日期   : 2025-07-09
//  功能描述   : 用于复制数组
//////////////////////////////////////////////////////////////
void memcpystm(void *dest, const void *src, int len)
{
	int i = 0;
	u8 *pDest, *pSrc;

	pDest = (u8*)dest;
	pSrc = (u8*)src;

	for(i=0;i < len;i++)
		pDest[i] = pSrc[i];
}

//////////////////////////////////////////////////////////////
//  函 数 名   : OverTimeCounterMs
//	参	  数: StartTime起始时间、OverTime设定超时时间
//  作     者: Baymax
//  生成日期   : 2025-07-09
//  功能描述   : 用于判断是否超时
//////////////////////////////////////////////////////////////
bool OverTimeCounterMs(uint32_t StartTime, uint32_t OverTime)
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

//////////////////////////////////////////////////////////////
//  函 数 名   : GetSystemRunTimeMs
//	参	  数: 无
//  作     者: Baymax
//  生成日期   : 2025-07-09
//  功能描述   : 获取系统运行时间
//////////////////////////////////////////////////////////////
uint32_t GetSystemRunTimeMs(void)
{
	return BalParam.SysParam.SystemRunTimeMs;
}






