#include "sys.h"
#include "timer.h"


//////////////////////////////////////////////////////////////
//  函 数 名   : Timer_Init
//	参	  数: 无
//  作     者: Baymax
//  生成日期   : 2025-07-09
//  功能描述   : 初始化配置各TIMER
//////////////////////////////////////////////////////////////
void Timer_Init(void)
{
	Timer1_ForPwm_Init(0,7199);
	Timer2_ForEncoder_Init();
	Timer3_ForCounter_Init();
	Timer4_ForEncoder_Init();
}

//////////////////////////////////////////////////////////////
//  函 数 名   : Timer1_ForPwm_Init
//	参	  数: psc预分频、period周期
//  作     者: Baymax
//  生成日期   : 2025-07-09
//  功能描述   : 定时器1用于输出PWM信号至电机
//////////////////////////////////////////////////////////////

void Timer1_ForPwm_Init(u16 psc,u16 period)
{
	timer_base_init(RCC_APB2Periph_TIM1, psc, period, TIM_CounterMode_Up, TIM_CKD_DIV1, DEFAULT);

	timer_output_compare_init(TIM1, 1, TIM_OCMode_PWM1, TIM_OutputState_Enable, DEFAULT, 0, TIM_OCPolarity_High, DEFAULT, DEFAULT,  DEFAULT);
	timer_output_compare_init(TIM1, 2, TIM_OCMode_PWM1, TIM_OutputState_Enable, DEFAULT, 0, TIM_OCPolarity_High, DEFAULT, DEFAULT,  DEFAULT);
	
	TIM_CtrlPWMOutputs(TIM1,ENABLE);//with this necessary function,senior timer1 could output PWM waves only senior timer1 has this function--MOE(MAIN OUTPUT ENABLE)
	
	TIM_OC1PreloadConfig(TIM1,ENABLE);//Output compare1 preload ENABLE
	TIM_OC4PreloadConfig(TIM1,ENABLE);//Output compare4 preload ENABLE
	
	TIM_ARRPreloadConfig(TIM1,ENABLE);//make the function ARR Preload works on the senior timer1
	
	TIM_Cmd(TIM1,ENABLE);//Turn on the TIM1
}

//////////////////////////////////////////////////////////////
//  函 数 名   : Timer2ForEncoderInit
//	参	  数: 无
//  作     者: Baymax
//  生成日期   : 2025-07-09
//  功能描述   : 定时器2用于捕获编码器1输入
//////////////////////////////////////////////////////////////
void Timer2_ForEncoder_Init(void)
{
	timer_base_init(RCC_APB1Periph_TIM2, 0, 65535, TIM_CounterMode_Up, TIM_CKD_DIV1, DEFAULT);
	
	TIM_EncoderInterfaceConfig(TIM2,TIM_EncoderMode_TI12,TIM_ICPolarity_Rising,TIM_ICPolarity_Rising);
	
	timer_input_capture_init(TIM2, DEFAULT, DEFAULT, DEFAULT, DEFAULT, 10);
	
	TIM_ClearFlag(TIM2,TIM_FLAG_Update);
	
	TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);
	
	TIM_SetCounter(TIM2,0);
	
	TIM_Cmd(TIM2,ENABLE);
}

//////////////////////////////////////////////////////////////
//  函 数 名   : Timer3_ForCounter_Init
//	参	  数: 无
//  作     者: Baymax
//  生成日期   : 2025-07-09
//  功能描述   : 定时器3用于整个系统的运行计时等
//////////////////////////////////////////////////////////////

void Timer3_ForCounter_Init(void)
{
	timer_base_init(RCC_APB1Periph_TIM3, 72-1, 1000-1, TIM_CounterMode_Up, TIM_CKD_DIV1, DEFAULT);

	TIM_ITConfig(TIM3,TIM_IT_Update,ENABLE);

	TIM_SetCounter(TIM3,0);

	TIM_Cmd(TIM3,ENABLE);
}


//////////////////////////////////////////////////////////////
//  函 数 名   : Timer4_ForEncoder_Init
//	参	  数: 无
//  作     者: Baymax
//  生成日期   : 2025-07-09
//  功能描述   : 定时器4捕获编码器2输入
//////////////////////////////////////////////////////////////
void Timer4_ForEncoder_Init(void)
{
	timer_base_init(RCC_APB1Periph_TIM4, 0, 65535, TIM_CounterMode_Up, TIM_CKD_DIV1, DEFAULT);
	
	TIM_EncoderInterfaceConfig(TIM4, TIM_EncoderMode_TI12, TIM_ICPolarity_Rising, TIM_ICPolarity_Rising);
	
	timer_input_capture_init(TIM4, DEFAULT, DEFAULT, DEFAULT, DEFAULT, 10);
	
	TIM_ClearFlag(TIM4,TIM_FLAG_Update);
	
	TIM_ITConfig(TIM4,TIM_IT_Update,ENABLE);
	
	TIM_SetCounter(TIM4,0);
	
	TIM_Cmd(TIM4,ENABLE);
}


void timer_base_init(uint32_t gpio_periph,uint16_t tim_prescaler,uint16_t tim_period,uint16_t tim_countermode,uint16_t tim_clockdivision,uint8_t tim_repetitioncounter)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	RCC_APB1PeriphClockCmd(gpio_periph,ENABLE);
	TIM_TimeBaseStructInit(&TIM_TimeBaseInitStructure);

	TIM_TimeBaseInitStructure.TIM_Prescaler = tim_prescaler;
	
	if(tim_period == 0)
		TIM_TimeBaseInitStructure.TIM_Period = 0xFFFF;
	else
		TIM_TimeBaseInitStructure.TIM_Period = tim_period;
	
	if(tim_countermode == 0)
		TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	else
		TIM_TimeBaseInitStructure.TIM_CounterMode = tim_countermode;
	
	if(tim_clockdivision == 0)
		TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	else
		TIM_TimeBaseInitStructure.TIM_ClockDivision = tim_clockdivision;
	
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = tim_repetitioncounter;
	
	if(gpio_periph == RCC_APB2Periph_TIM1)
		TIM_TimeBaseInit(TIM1,&TIM_TimeBaseInitStructure);
	else if(gpio_periph == RCC_APB1Periph_TIM2)
		TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStructure);
	else if(gpio_periph == RCC_APB1Periph_TIM3)
		TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStructure);
	else
		TIM_TimeBaseInit(TIM4,&TIM_TimeBaseInitStructure);
	
}

void timer_input_capture_init(TIM_TypeDef* TIMx, uint16_t tim_channel, uint16_t tim_icpority, uint16_t tim_icselection, uint16_t tim_icprescaler, uint16_t tim_icfilter)
{
	TIM_ICInitTypeDef TIM_ICInitStructure;

	TIM_ICStructInit(&TIM_ICInitStructure);
	if(tim_channel == 0)
		TIM_ICInitStructure.TIM_Channel = TIM_Channel_1;
	else
		TIM_ICInitStructure.TIM_Channel = tim_channel;
	
	if(tim_icpority == 0)
		TIM_ICInitStructure.TIM_ICPolarity = TIM_ICPolarity_Rising;
	else
		TIM_ICInitStructure.TIM_ICPolarity = tim_icpority;
	
	if(tim_icselection == 0)
		TIM_ICInitStructure.TIM_ICSelection = TIM_ICSelection_DirectTI;
	else
		TIM_ICInitStructure.TIM_ICSelection = tim_icselection;
	
	if(tim_icprescaler == 0)
		TIM_ICInitStructure.TIM_ICPrescaler = TIM_ICPSC_DIV1;
	else
		TIM_ICInitStructure.TIM_ICPrescaler = tim_icprescaler;
	
	TIM_ICInitStructure.TIM_ICFilter = tim_icfilter;
	TIM_ICInit(TIMx,&TIM_ICInitStructure);
}

void timer_output_compare_init(TIM_TypeDef* TIMx,uint8_t channel,uint16_t ocmode, uint16_t outputstate, uint16_t outputnstate, uint16_t pulse, uint16_t ocpolarity, uint16_t ocnpolarity, uint16_t ocidlestate, uint16_t ocnidlestate)
{
	TIM_OCInitTypeDef TIM_OCInitStructure;

	TIM_OCStructInit(&TIM_OCInitStructure);
	if(ocmode == 0)
		TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_Timing;
	else
		TIM_OCInitStructure.TIM_OCMode = ocmode;

	if(outputstate == 0)
		TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Disable;
	else
		TIM_OCInitStructure.TIM_OutputState = outputstate;

	if(outputnstate == 0)
		TIM_OCInitStructure.TIM_OutputNState = TIM_OutputNState_Disable;
	else
		TIM_OCInitStructure.TIM_OutputNState = outputnstate;
	
	TIM_OCInitStructure.TIM_Pulse = pulse;

	if(ocpolarity == 0)
		TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	else
		TIM_OCInitStructure.TIM_OCPolarity = ocpolarity;
	
	if(ocnpolarity == 0)
		TIM_OCInitStructure.TIM_OCNPolarity = TIM_OCNPolarity_High;
	else
		TIM_OCInitStructure.TIM_OCNPolarity = ocnpolarity;

	if(ocidlestate == 0)
		TIM_OCInitStructure.TIM_OCIdleState = TIM_OCIdleState_Reset;
	else
		TIM_OCInitStructure.TIM_OCIdleState = ocidlestate;

	if(ocnidlestate == 0)
		TIM_OCInitStructure.TIM_OCNIdleState = TIM_OCNIdleState_Reset;
	else
		TIM_OCInitStructure.TIM_OCNIdleState = ocnidlestate;

	if(channel == 1)
		TIM_OC1Init(TIMx,&TIM_OCInitStructure);
	else if(channel == 2)
		TIM_OC2Init(TIMx,&TIM_OCInitStructure);
	else if(channel == 3)
		TIM_OC3Init(TIMx,&TIM_OCInitStructure);
	else
		TIM_OC4Init(TIMx,&TIM_OCInitStructure);
}


