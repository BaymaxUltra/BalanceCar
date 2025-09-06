#include "sys.h"
#include "EncoderMotor.h"

s16 GetEncoderValue(T_MotorLeftRight MotorLR)
{
	 s16 value;
	 switch(MotorLR)
	 {
	 	case EM_MOTOR_LEFT:
			value = (s16)TIM_GetCounter(TIM2);
			break;

		case EM_MOTOR_RIGHT:
			value = (s16)TIM_GetCounter(TIM4);
			break;

		default:
			value = 0;
	 }
	 return value;
}

void LimitSpeed(int *MotorLeft, int *MotorRight)
{
	
}


void LoadPwmValueInMotor()
{
	
}




