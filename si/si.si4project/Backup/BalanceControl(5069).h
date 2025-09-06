#ifndef __BALANCE_CONTROL_H
#define __BALANCE_CONTROL_H
#include "sys.h"


extern s32 EncoderLeftSpeed;
extern s32 EncoderRightSpeed;
extern s16 GyroX;
extern s16 GyroY;
extern s16 GyroZ;
extern s16 AccX;
extern s16 AccY;
extern s16 AccZ;

void PidParamInit(void);
void BalanceCarWorkModeHandle(T_emBalanceCarWorkMode workmode);
void BalanceCar_Idle_But_KeepBalancing_Handle(void);
void BalanceCar_Movement_Handle(void);
void BalanceCar_PowerOff_Handle(void);
void BalanceCar_Stop_Handle(void);




#endif

