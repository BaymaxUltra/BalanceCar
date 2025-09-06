#include "includings.h"

//////////////////////////////////////////////////////////////
//  函 数 名   : Adc_Init
//	参	  数: 无
//  作     者: Baymax
//  生成日期   : 2025-07-18
//  功能描述   : ADC采集MQ2浓度检测模块ADC值
//////////////////////////////////////////////////////////////
void Adc_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);

	RCC_ADCCLKConfig(RCC_PCLK2_Div6);

	ADC_InitTypeDef ADC_InitStructure;
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;
	ADC_InitStructure.ADC_NbrOfChannel = 1;
	ADC_Init(ADC1, &ADC_InitStructure);

	ADC_Cmd(ADC1, ENABLE);

	ADC_ResetCalibration(ADC1);
	while (ADC_GetResetCalibrationStatus(ADC1) == SET);
	ADC_StartCalibration(ADC1);
	while (ADC_GetCalibrationStatus(ADC1) == SET);
}

//////////////////////////////////////////////////////////////
//  函 数 名   : GetAdc1Value
//	参	  数: adc_channel ADC通道编号
//  作     者: Baymax
//  生成日期   : 2025-07-18
//  功能描述   : 获取ADC通道编号值
//////////////////////////////////////////////////////////////
u16 GetAdc1Value(u8 adc_channel)
{
	ADC_RegularChannelConfig(ADC1, adc_channel, 1, ADC_SampleTime_55Cycles5);
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);
	while (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);
	return ADC_GetConversionValue(ADC1);
}





