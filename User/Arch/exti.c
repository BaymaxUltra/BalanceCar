#include "includings.h"

void Exti_Init()
{
	EXTI9_5_ForMpu6050Exti_Init();
}


//////////////////////////////////////////////////////////////
//  函 数 名   : EXTI9_5_ForMpu6050Exti_Init
//	参	  数: 无
//  作     者: Baymax
//  生成日期   : 2025-07-22
//  功能描述   : 初始化MPU6050外部中断(MPU6050每10ms发送信号可以触发一次外部中断)
//////////////////////////////////////////////////////////////
void EXTI9_5_ForMpu6050Exti_Init(void)
{
	EXTI_InitTypeDef EXTI_InitStruct;

	EXTI_InitStruct.EXTI_Line=EXTI_Line5;
	EXTI_InitStruct.EXTI_LineCmd=ENABLE;
	EXTI_InitStruct.EXTI_Mode=EXTI_Mode_Interrupt;
	EXTI_InitStruct.EXTI_Trigger=EXTI_Trigger_Falling;
	EXTI_Init(&EXTI_InitStruct);

	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB,GPIO_PinSource5);
}








