#include "includings.h"

void Balancecar_Init(void);

int main(void)
{	
	Balancecar_Init();
	
	while (1)
	{
		
	}
}



void Balancecar_Init(void)
{
	/*Periphral Init*/
	Gpio_Init();
	Timer_Init();
	Nvic_Init();
	Uart1_Init(115200);

	/*Device Init*/
	Gyroscope_Init();
	
}



