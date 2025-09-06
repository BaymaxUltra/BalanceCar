#include "includings.h"

BalParam.PID.VerticalKp = 0;

s32 EncoderLeftSpeed = 0;
s32 EncoderRightSpeed = 0;
s16 GyroX = 0;
s16 GyroY = 0;
s16 GyroZ = 0;
s16 AccX = 0;
s16 AccY = 0;
s16 AccZ = 0;





//////////////////////////////////////////////////////////////
//  函 数 名   : BalanceCarWorkModeHandle
//	参	  数: workmode平衡小车工作模式枚举
//  作     者: Baymax
//  生成日期   : 2025-07-16
//  功能描述   : 平衡小车状态机跳转
//////////////////////////////////////////////////////////////
void BalanceCarWorkModeHandle(T_emBalanceCarWorkMode workmode)
{
	switch (BalParam.BCWorkMode)
	{
		case EM_BC_IDLE:
			BalanceCar_Idle_But_KeepBalancing_Handle();
			break;

		case EM_BC_MOVE:
			BalanceCar_Movement_Handle();
			break;

		case EM_BC_POWER_OFF:
			BalanceCar_PowerOff_Handle();
			break;

		case EM_BC_STOP:
			BalanceCar_Stop_Handle();
			break;

		default:
			break;
	}
}

//////////////////////////////////////////////////////////////
//  函 数 名   : BalanceCar_Idle_But_KeepBalancing_Handle
//	参	  数: 无
//  作     者: Baymax
//  生成日期   : 2025-07-16
//  功能描述   : 平衡小车静止但保持平衡状态处理
//////////////////////////////////////////////////////////////
void BalanceCar_Idle_But_KeepBalancing_Handle(void)
{
	static bool start_init = AK_FALSE;

	//入口初始化判断
	if(start_init)
	{
		
	}



	//exit EM_BC_IDLE state
	if(BalParam.BCWorkMode != EM_BC_IDLE)
	{
		
	}
}

//////////////////////////////////////////////////////////////
//  函 数 名   : BalanceCar_Movement_Handle
//	参	  数: 无
//  作     者: Baymax
//  生成日期   : 2025-07-16
//  功能描述   : 平衡小车运动状态处理
//////////////////////////////////////////////////////////////
void BalanceCar_Movement_Handle(void)
{
	static bool start_init = AK_FALSE;

	//入口初始化判断
	if(start_init)
	{
		
	}



	//exit EM_BC_MOVE state
	if(BalParam.BCWorkMode != EM_BC_MOVE)
	{
		
	}
}

//////////////////////////////////////////////////////////////
//  函 数 名   : BalanceCar_PowerOff_Handle
//	参	  数: 无
//  作     者: Baymax
//  生成日期   : 2025-07-16
//  功能描述   : 平衡小车关机状态处理
//////////////////////////////////////////////////////////////
void BalanceCar_PowerOff_Handle(void)
{
	static bool start_init = AK_FALSE;

	//入口初始化判断
	if(start_init)
	{
		
	}



	//exit EM_BC_MOVE state
	if(BalParam.BCWorkMode != EM_BC_POWER_OFF)
	{
		
	}
}

//////////////////////////////////////////////////////////////
//  函 数 名   : BalanceCar_Stop_Handle
//	参	  数: 无
//  作     者: Baymax
//  生成日期   : 2025-07-16
//  功能描述   : 平衡小车运动停止状态处理
//////////////////////////////////////////////////////////////
void BalanceCar_Stop_Handle(void)
{
	static bool start_init = AK_FALSE;

	//入口初始化判断
	if(start_init)
	{
		
	}



	//exit EM_BC_MOVE state
	if(BalParam.BCWorkMode != EM_BC_STOP)
	{
		
	}
}

//////////////////////////////////////////////////////////////
//  函 数 名   : BalanceCarBalanceHandle
//	参	  数: 无
//  作     者: Baymax
//  生成日期   : 2025-07-19
//  功能描述   : 小车保持平衡核心
//////////////////////////////////////////////////////////////
void BalanceCarBalanceHandle(void)
{
	s32 PwmOutput = 0;

	/*1.采集编码器的速度&MPU6050信息*/
	EncoderLeftSpeed = -GetEncoderValue(EM_MOTOR_LEFT);
	EncoderRightSpeed = GetEncoderValue(EM_MOTOR_RIGHT);

	mpu_dmp_get_data(&BalParam.GyroParam.Pitch, &BalParam.GyroParam.Roll, &BalParam.GyroParam.Yaw);
	MPU_Get_Gyroscope(&	GyroX,&GyroY,&GyroZ);
	MPU_Get_Accelerometer(&AccX,&AccY,&AccZ);

	/*2.将数据代入到闭环公式中(公式详见流程图)*/
	
	
}



s32 BalCarVerticalLoopHandle(float mid_angle, float real_angle, float gyro_y)
{
	s32 PwmOutput = 0;

}





