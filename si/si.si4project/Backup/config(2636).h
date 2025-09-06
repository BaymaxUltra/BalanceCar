#ifndef __CONFIG_H
#define __CONFIG_H
#include "sys.h"

typedef struct GyroscopeParam
{
	float Pitch;
	float Roll;
	float Yaw;
}T_emGyroscopeParam;

typedef struct BalanceCarParam
{
	float TargetSpeed;
	int VerticalLoopOuput;
	int VelocityLoopOutput;
	int TurnLoopOutput;
	
	T_emGyroscopeParam GyroParam;
	
	
	
}T_emBalanceCarParam;




extern T_emBalanceCarParam BalParam;




#endif

