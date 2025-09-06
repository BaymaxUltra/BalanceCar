#include "includings.h"


//////////////////////////////////////////////////////////////
//  函 数 名   : GetEncoderValue
//	参	  数: MotorLR枚举左编码器和右编码器
//  作     者: Baymax
//  生成日期   : 2025-07-19
//  功能描述   : 读取编码器的值
//////////////////////////////////////////////////////////////
s32 GetEncoderValue(T_MotorLeftRight MotorLR)
{
	 s32 value;
	 switch(MotorLR)
	 {
	 	case EM_MOTOR_LEFT:
			value = (s32)TIM_GetCounter(TIM2);
			TIM_SetCounter(TIM2,0);
			break;

		case EM_MOTOR_RIGHT:
			value = (s32)TIM_GetCounter(TIM4);
			TIM_SetCounter(TIM4,0);
			break;

		default:
			value = 0;
	 }
	 return value;
}


//////////////////////////////////////////////////////////////
//  函 数 名   : LimitMotorSpeed
//	参	  数: MotorLR枚举左编码器和右编码器
//  作     者: Baymax
//  生成日期   : 2025-07-19
//  功能描述   : 限幅函数
//////////////////////////////////////////////////////////////
void LimitMotorSpeed(s32 *MotorLeft, s32 *MotorRight)
{
	if(*MotorLeft > PWM_OUTPUT_MAX)
		*MotorLeft = PWM_OUTPUT_MAX;
	else if(*MotorLeft <PWM_OUTPUT_MIN)
		*MotorLeft =PWM_OUTPUT_MIN;

	if(*MotorRight > PWM_OUTPUT_MAX)
		*MotorRight = PWM_OUTPUT_MAX;
	else if(*MotorRight <PWM_OUTPUT_MIN)
		*MotorRight =PWM_OUTPUT_MIN;
}

//////////////////////////////////////////////////////////////
//  函 数 名   : LoadPwmOutputValueInMotor
//	参	  数: MotorLeft左电机输出PWM值、MotorRight右电机输出PWM值
//  作     者: Baymax
//  生成日期   : 2025-07-19
//  功能描述   : 将闭环计算得出的最终PWM值输入给电机
//////////////////////////////////////////////////////////////
void LoadPwmOutputValueInMotor(s32 MotorLeft,s32 MotorRight)
{
	if(MotorLeft > 0)
	{
		Ain1= 1;
		Ain2 = 0;
	}
	else
	{
		Ain1=0;
		Ain2=1;
	}
	TIM_SetCompare1(TIM1,abs_value(MotorLeft));

	if(MotorRight > 0)
	{
		Bin1=0;
		Bin2=1;
	}
	else
	{
		Bin1=1;
		Bin2=0;
	}
	TIM_SetCompare1(TIM1,abs_value(MotorRight));
}




