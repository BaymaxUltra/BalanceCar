#include "sys.h"
#include "main.h"
#include "config.h"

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

	/*Device Init*/
	Gyroscope_Init();
	
}



