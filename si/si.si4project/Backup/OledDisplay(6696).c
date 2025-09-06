#include "sys.h"
#include "OledDisplay.h"

void ui_display(void)
{
	
}



void OledDisplay_Init(void)
{
	
}

void ui_init(u8g2_t *u8g2)
{
	u8g2_Setup_ssd1306_i2c_128x64_noname_f(u8g2, U8G2_R0, u8x8_byte_sw_i2c, u8g2_gpio_and_delay_stm32);
	u8g2_InitDisplay(u8g2); 
	u8g2_SetPowerSave(u8g2, 0); 
	u8g2_ClearBuffer(u8g2);
	u8g2_SetFont(u8g2,u8g2_font_wqy12_t_chinese1);
}

uint8_t u8g2_gpio_and_delay_stm32(U8X8_UNUSED u8x8_t *u8x8, U8X8_UNUSED uint8_t msg, U8X8_UNUSED uint8_t arg_int, U8X8_UNUSED void *arg_ptr)
{
	switch(msg)
		{
			case U8X8_MSG_DELAY_MILLI://Function which implements a delay, arg_int contains the amount of ms
				//delay_ms(arg_int);
			break;
		
			case U8X8_MSG_DELAY_10MICRO://Function which delays 10us
				delay_us(10);
			break;
		
			case U8X8_MSG_DELAY_100NANO://Function which delays 100ns
				__NOP();
			break;
			case U8X8_MSG_GPIO_I2C_CLOCK:
				if (arg_int) OLED_SCLK_Set();
				else OLED_SCLK_Clr();
			break;
			case U8X8_MSG_GPIO_I2C_DATA:
				if (arg_int) OLED_SDIN_Set();
				else OLED_SDIN_Clr();
			break;
			default:
				return 0; //A message was received which is not implemented, return 0 to indicate an error
	}
	return 1; // command processed successfully.
}




