#include "includings.h"

u32 UltrasoundStartTime = 0;
u32 UltrasoundEndTime = 0;
bool UltrasoundGetDistanceFlg = AK_FALSE;

//////////////////////////////////////////////////////////////
//  函 数 名   : UltrasoundGetDistance
//	参	  数: 无
//  作     者: Baymax
//  生成日期   : 2025-07-17
//  功能描述   : 获取超声波模块探测到的距离
//////////////////////////////////////////////////////////////
u16 UltrasoundGetDistance(void)
{	
	static u32 time = 0;
	static u16 distance = 0;
	u16 sound_speed = 0;

	if(time == 0)
		time = GetSystemRunTimeMs();
	
	if(OverTimeCounterMs(time, 500) == AK_TRUE)
	{
		time = 0;
		HCSR04TrigPinHigh();
		delay_us(20);
		HCSR04TrigPinLow();
		UltrasoundStartTime = GetSystemRunTimeMs();
	}

	if(UltrasoundGetDistanceFlg)
	{
		sound_speed = GetSpeedOfSoundPropagation();
		distance = (UltrasoundEndTime-UltrasoundStartTime)/2*1000*sound_speed;
	}
	
	return distance;
}

//////////////////////////////////////////////////////////////
//  函 数 名   : GetSpeedOfSoundPropagation
//	参	  数: 无
//  作     者: Baymax
//  生成日期   : 2025-07-17
//  功能描述   : 获取声音传播速度，声音传播速度公式c=331.6+0.6T(T为摄氏度)
//////////////////////////////////////////////////////////////
u16 GetSpeedOfSoundPropagation(void)
{
	s8 temperature = 0;
	u16 sound_speed = 0;
	
	temperature = GetEnvironmentTemperature();

	sound_speed = 331.6 + 0.6*temperature;

	return sound_speed;
}









