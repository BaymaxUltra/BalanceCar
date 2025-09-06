#ifndef __ULTRASOUND_H
#define __ULTRASOUND_H

#define HCSR04TrigPinHigh()		GPIO_SetBits(GPIOC, GPIO_Pin_14)
#define HCSR04TrigPinLow()		GPIO_ResetBits(GPIOC, GPIO_Pin_14)

extern u32 UltrasoundStartTime;
extern u32 UltrasoundEndTime;
extern bool UltrasoundGetDistanceFlg;

u16 GetSpeedOfSoundPropagation(void);

#endif

