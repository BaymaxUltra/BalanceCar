#include "includings.h"



void Gyroscope_Init(void)
{
	MPU_Init();
	mpu_dmp_init();
}






