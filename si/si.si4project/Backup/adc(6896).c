#include "includings.h"


//////////////////////////////////////////////////////////////
//  函 数 名   : Adc_Init
//	参	  数: 
//  作     者: Baymax
//  生成日期   : 2025-07-16
//  功能描述   : 平衡小车状态机跳转
//////////////////////////////////////////////////////////////
void Adc_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);
}





