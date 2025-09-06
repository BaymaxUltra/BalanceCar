#ifndef __BALANCE_CONTROL_H
#define __BALANCE_CONTROL_H
#include "sys.h"

#define MOVE_SPEED_MAX			25
#define TURN_SPEED_MAX			30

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


s32 BalCarVerticalLoopHandle(float mid_angle, float real_angle, float gyro_y);
s32 BalCarVelocityLoopHandle(float target_speed,s32 left_motor_speed,s32 right_motor_speed);
s32 BalCarTurnLoopHandle(s32 gyro_z, s32 turn_speed);






#endif

