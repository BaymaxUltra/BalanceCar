#ifndef __ENCODER_H
#define __ENCODER_H

#define PWM_OUTPUT_MAX			7200
#define PWM_OUTPUT_MIN			-7200
#define Ain1	PBout(14)
#define Ain2	PBout(15)
#define Bin1	PBout(12)
#define Bin2	PBout(13)


typedef enum
{
	EM_MOTOR_LEFT,
	EM_MOTOR_RIGHT
}T_MotorLeftRight;

extern T_MotorLeftRight MotorLR;

s32 GetEncoderValue(T_MotorLeftRight MotorLR);
void LimitMotorSpeed(int *MotorLeft, int *MotorRight);
void LoadPwmOutputValueInMotor(s32 MotorLeft,s32 MotorRight);


#endif


