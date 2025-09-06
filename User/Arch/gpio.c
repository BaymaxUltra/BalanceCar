#include "includings.h"

void Gpio_Init(void)
{
	GpioOutputConfiguarion();
	GpioInputConfiguarion();
}


void GpioOutputConfiguarion(void)
{
	gpio_init(GPIOA, RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, GPIO_Mode_Out_PP, GPIO_Speed_50MHz, GPIO_Pin_2);			//PA2 NRF24L01 CSN
	gpio_init(GPIOA, RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, GPIO_Mode_Out_PP, GPIO_Speed_50MHz, GPIO_Pin_3);			//PA3 NRF24L01 CE
	gpio_init(GPIOA, RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, GPIO_Mode_Out_PP, GPIO_Speed_50MHz, GPIO_Pin_4);			//PA4 NRF24L01 MOSI
	gpio_init(GPIOA, RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, GPIO_Mode_Out_PP, GPIO_Speed_50MHz, GPIO_Pin_5);			//PA5 NRF24L01 SCK
	gpio_init(GPIOA, RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, GPIO_Mode_AF_PP, GPIO_Speed_50MHz, GPIO_Pin_8);			//PA8 PWM output1
	gpio_init(GPIOA, RCC_APB2Periph_GPIOA, GPIO_Mode_AF_PP, GPIO_Speed_50MHz, GPIO_Pin_9);									//PA9 UART TX
	gpio_init(GPIOA, RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, GPIO_Mode_AF_PP, GPIO_Speed_50MHz, GPIO_Pin_11);			//PA11 PWM output2
	gpio_init(GPIOA, RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, GPIO_Mode_Out_PP, GPIO_Speed_50MHz, GPIO_Pin_15);			//PA15 Buzzer Output
	gpio_init(GPIOB, RCC_APB2Periph_GPIOB, GPIO_Mode_Out_PP, GPIO_Speed_50MHz, GPIO_Pin_3);									//PB3 MPU6050_SDA
	gpio_init(GPIOB, RCC_APB2Periph_GPIOB, GPIO_Mode_Out_PP, GPIO_Speed_50MHz, GPIO_Pin_4);									//PB4 MPU6050_SCL
	gpio_init(GPIOB, RCC_APB2Periph_GPIOB |RCC_APB2Periph_AFIO, GPIO_Mode_IPU, GPIO_Speed_50MHz, GPIO_Pin_5);				//PB5 MPU6050_EXTI
	gpio_init(GPIOB, RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, GPIO_Mode_Out_PP, GPIO_Speed_50MHz, GPIO_Pin_8);			//PB8 OLED_SCL
	gpio_init(GPIOB, RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, GPIO_Mode_Out_PP, GPIO_Speed_50MHz, GPIO_Pin_9);			//PB9 OLED_SDA
	gpio_init(GPIOB, RCC_APB2Periph_GPIOB, GPIO_Mode_Out_PP, GPIO_Speed_50MHz, GPIO_Pin_12);								//PB12 TB6612 MotorDriver
	gpio_init(GPIOB, RCC_APB2Periph_GPIOB, GPIO_Mode_Out_PP, GPIO_Speed_50MHz, GPIO_Pin_13);								//PB13 TB6612 MotorDriver
	gpio_init(GPIOB, RCC_APB2Periph_GPIOB, GPIO_Mode_Out_PP, GPIO_Speed_50MHz, GPIO_Pin_14);								//PB14 TB6612 MotorDriver
	gpio_init(GPIOB, RCC_APB2Periph_GPIOB, GPIO_Mode_Out_PP, GPIO_Speed_50MHz, GPIO_Pin_15);								//PB15 TB6612 MotorDriver
	gpio_init(GPIOC, RCC_APB2Periph_GPIOC | RCC_APB2Periph_AFIO, GPIO_Mode_Out_PP, GPIO_Speed_2MHz, GPIO_Pin_14);			//PC14 Ultrasound Trigger Pin

	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable,ENABLE);																	//Disable JTAG Remap Pin
	
	GPIO_SetBits(GPIOA, GPIO_Pin_7);
	GPIO_SetBits(GPIOA, GPIO_Pin_15);																						//Buzzer Off
}

void GpioInputConfiguarion(void)
{
	gpio_init(GPIOA, RCC_APB2Periph_GPIOA, GPIO_Mode_IN_FLOATING, GPIO_Speed_50MHz, GPIO_Pin_0);							//PA0 Encoder1 positive input
	gpio_init(GPIOA, RCC_APB2Periph_GPIOA, GPIO_Mode_IN_FLOATING, GPIO_Speed_50MHz, GPIO_Pin_1);							//PA1 Encoder1 negative input
	gpio_init(GPIOA, RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, GPIO_Mode_IPU, GPIO_Speed_50MHz, GPIO_Pin_6);				//PA6 NRF24L01 MISO
	gpio_init(GPIOA, RCC_APB2Periph_GPIOA, GPIO_Mode_IN_FLOATING, GPIO_Speed_50MHz, GPIO_Pin_10);							//PA10 UART RX
	gpio_init(GPIOA, RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, GPIO_Mode_IPU, GPIO_Speed_50MHz, GPIO_Pin_12);				//PA12 NRF24L01 IRQ
	gpio_init(GPIOB, RCC_APB2Periph_GPIOB, GPIO_Mode_AIN, GPIO_Speed_50MHz, GPIO_Pin_0);									//PB0 MQ2 Detect Smoke
	gpio_init(GPIOB, RCC_APB2Periph_GPIOB, GPIO_Mode_IPU, GPIO_Speed_50MHz, GPIO_Pin_1);									//PB1 Key Enter
	gpio_init(GPIOB, RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, GPIO_Mode_IPU,GPIO_Speed_50MHz, GPIO_Pin_5);				//PB5 MPU6050
	gpio_init(GPIOB, RCC_APB2Periph_GPIOB, GPIO_Mode_IN_FLOATING, GPIO_Speed_50MHz, GPIO_Pin_6);							//PB6 Encoder2 positive input
	gpio_init(GPIOB, RCC_APB2Periph_GPIOB, GPIO_Mode_IN_FLOATING, GPIO_Speed_50MHz, GPIO_Pin_7);							//PB7 Encoder2 negative input
	gpio_init(GPIOC, RCC_APB2Periph_GPIOC, GPIO_Mode_IPU, GPIO_Speed_50MHz, GPIO_Pin_13);									//PC13 Key Select
	gpio_init(GPIOC, RCC_APB2Periph_GPIOC | RCC_APB2Periph_AFIO, GPIO_Mode_IPD, GPIO_Speed_2MHz, GPIO_Pin_15);				//PC15 Ultrasound Echo Pin
	
}

void gpio_init(GPIO_TypeDef* GPIOx ,uint32_t gpio_periph,GPIOMode_TypeDef mode,GPIOSpeed_TypeDef speed,uint16_t pin)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_APB2PeriphClockCmd(gpio_periph,ENABLE);
	
	GPIO_InitStructure.GPIO_Mode = mode;
	GPIO_InitStructure.GPIO_Pin= pin;
	GPIO_InitStructure.GPIO_Speed = speed;
	
	GPIO_Init(GPIOx,&GPIO_InitStructure);
}





