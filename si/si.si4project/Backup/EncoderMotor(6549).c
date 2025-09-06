#include "sys.h"
#include "EncoderMotor.h"

i16 GetEncoderValue(T_MotorLeftRight MotorLR     )
{
	 i16 value;
	 switch(MotorLR)
	 {
	 	case EM_MOTOR_LEFT:
			value = (i16)TIM_GetCounter(TIM2);
			break;

		case EM_MOTOR_RIGHT:
			value = (i16)TIM_GetCounter(TIM4);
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




