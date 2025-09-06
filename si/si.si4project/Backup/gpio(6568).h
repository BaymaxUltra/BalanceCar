#ifndef __GPIO_H
#define __GPIO_H
#include "sys.h"


void Gpio_Init(void);
void GpioOutputConfiguarion(void);
void GpioInputConfiguarion(void);
void gpio_init(GPIO_TypeDef* GPIOx ,uint32_t gpio_periph,uint32_t mode,uint32_t speed,uint32_t pin);


#endif





