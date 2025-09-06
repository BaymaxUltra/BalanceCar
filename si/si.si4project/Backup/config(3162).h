#ifndef CONFIG_H
#define CONFIG_H
#include "sys.h"

typedef struct SystemParam
{
	volatile u32 SystemRunTimeMs;
}T_emSystemParam;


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
	T_emSystemParam SysParam;
	
	
}T_emBalanceCarParam;

extern T_emBalanceCarParam BalParam;


#endif
