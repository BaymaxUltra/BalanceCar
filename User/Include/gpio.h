#ifndef __GPIO_H
#define __GPIO_H
#include "includings.h"


void Gpio_Init(void);
void GpioOutputConfiguarion(void);
void GpioInputConfiguarion(void);
void gpio_init(GPIO_TypeDef* GPIOx ,uint32_t gpio_periph,GPIOMode_TypeDef mode,GPIOSpeed_TypeDef speed,uint16_t pin);



#endif





