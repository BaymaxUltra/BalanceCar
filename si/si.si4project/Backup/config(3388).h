#ifndef __CONFIG_H
#define __CONFIG_H
#include "sys.h"



typedef struct BalanceCarParam
{
	float TargetSpeed;
	int VerticalLoopOuput;
	int VelocityLoopOutput;
	int TurnLoopOutput;
	

	
	
	
}T_emBalanceCarParam;

extern T_emBalanceCarParam BalParam;




#endif

