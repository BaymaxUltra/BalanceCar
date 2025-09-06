#ifndef __TIMER_H
#define __TIMER_H
#include "sys.h"



void Timer_Init(void);
void Timer1_ForPwm_Init(u16 psc,u16 period);
void Timer2_ForEncoder_Init(void);
void Timer3_ForCounter_Init(void);
void Timer4_ForEncoder_Init(void);

void timer_base_init(uint32_t gpio_periph,uint16_t tim_prescaler,uint16_t tim_period,uint16_t tim_countermode,uint16_t tim_clockdivision,uint8_t tim_repetitioncounter);
void timer_input_capture_init(TIM_TypeDef* TIMx, uint16_t tim_channel, uint16_t tim_icpority, uint16_t tim_icselection, uint16_t tim_icprescaler, uint16_t tim_icfilter);
void timer_output_compare_init(TIM_TypeDef* TIMx,uint8_t channel,uint16_t ocmode, uint16_t outputstate, uint16_t outputnstate, uint16_t pulse, uint16_t ocpolarity, uint16_t ocnpolarity, uint16_t ocidlestate, uint16_t ocnidlestate);





#endif

