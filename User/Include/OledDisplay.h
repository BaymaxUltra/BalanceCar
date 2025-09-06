#ifndef __OLED_DISPLAY_H
#define __OLED_DISPLAY_H
#include "u8x8.h"


void OledDisplayInit(void);

uint8_t u8g2_gpio_and_delay_stm32(U8X8_UNUSED u8x8_t *u8x8, U8X8_UNUSED uint8_t msg, U8X8_UNUSED uint8_t arg_int, U8X8_UNUSED void *arg_ptr);


#endif


