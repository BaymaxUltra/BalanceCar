#include "Gyroscope.h"
#include "sys.h"



void Gyroscope_Init(void)
{
	MPU_Init();
	mpu_dmp_init();
}






