#include "includings.h"

u32 UltrasoundStartTime = 0;
u32 UltrasoundEndTime = 0;
bool UltrasoundGetDistanceFlg = AK_FALSE;


void UltrasoundGetDistance(void)
{	
	static u32 time = 0;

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
		
	}
}


void GetSpeedOfSoundPropagation(void)
{
	
}









