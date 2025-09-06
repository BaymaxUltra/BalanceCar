#include "includings.h"

s32 EncoderLeftSpeed = 0;
s32 EncoderRightSpeed = 0;
s16 GyroX = 0;
s16 GyroY = 0;
s16 GyroZ = 0;
s16 AccX = 0;
s16 AccY = 0;
s16 AccZ = 0;


//////////////////////////////////////////////////////////////
//  函 数 名   : PidParamInit
//	参	  数: 无
//  作     者: Baymax
//  生成日期   : 2025-07-19
//  功能描述   : PID初始化参数
//////////////////////////////////////////////////////////////
void PidParamInit(void)
{
	BalParam.PID.VerticalKp = 0;
	BalParam.PID.VerticalKd = 0;
}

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
//  生成日期   : 2025-07-21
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
	BalParam.VelocityLoopOutput = BalCarVelocityLoopHandle(BalParam.BalCarTargetSpeed, EncoderLeftSpeed, EncoderRightSpeed);
	BalParam.VerticalLoopOuput = BalCarVerticalLoopHandle(BalParam.BalCarMiddleAngle + BalParam.VelocityLoopOutput, BalParam.GyroParam.Pitch, GyroY);
	BalParam.TurnLoopOutput = BalCarTurnLoopHandle(GyroZ, BalParam.BalCarTurnSpeed);

	if(BalParam.BalCarTargetSpeed > MOVE_SPEED_MAX)
		BalParam.BalCarTargetSpeed = MOVE_SPEED_MAX;
	else if(BalParam.BalCarTargetSpeed < -MOVE_SPEED_MAX)
		BalParam.BalCarTargetSpeed = -MOVE_SPEED_MAX;

	if(BalParam.BalCarTurnSpeed > TURN_SPEED_MAX)
		BalParam.BalCarTurnSpeed = TURN_SPEED_MAX;
	else if(BalParam.BalCarTurnSpeed < -TURN_SPEED_MAX)
		BalParam.BalCarTurnSpeed = -TURN_SPEED_MAX;

	PwmOutput = BalParam.VerticalLoopOuput;

	/*3.把最终闭环控制输出量输入给电机，完整最终驱动控制*/
	BalParam.BalCarMotorLeftSpeed = PwmOutput + BalParam.TurnLoopOutput;
	BalParam.BalCarMotorRightSpeed = PwmOutput - BalParam.TurnLoopOutput;
	LimitMotorSpeed(&BalParam.BalCarMotorLeftSpeed, &BalParam.BalCarMotorRightSpeed);
	LoadPwmOutputValueInMotor(BalParam.BalCarMotorLeftSpeed, BalParam.BalCarMotorRightSpeed);
}


//////////////////////////////////////////////////////////////
//  函 数 名   : BalCarVerticalLoopHandle
//	参	  数: 无
//  作     者: Baymax
//  生成日期   : 2025-07-19
//  功能描述   : 平衡小车直立环数据处理(直立环PD:Kp × Ek + Kd × Ek_D)
//////////////////////////////////////////////////////////////
s32 BalCarVerticalLoopHandle(float mid_angle, float real_angle, float gyro_y)
{
	s32 PwmOutput = 0;

	PwmOutput = BalParam.PID.VerticalKp * (real_angle - mid_angle) + BalParam.PID.VerticalKd * (gyro_y - 0);

	return PwmOutput;
}

//////////////////////////////////////////////////////////////
//  函 数 名   : BalCarVelocityLoopHandle
//	参	  数: target_speed目标速度、left_motor_speed左电机速度、right_motor_speed右电机速度
//  作     者: Baymax
//  生成日期   : 2025-07-19
//  功能描述   : 平衡小车速度环数据处理(速度环PI:Kp × Ek + Ki ×Ek_s)
//////////////////////////////////////////////////////////////
s32 BalCarVelocityLoopHandle(float target_speed,s32 left_motor_speed,s32 right_motor_speed)
{
	static s32 VelocityLoopOutput = 0;
	static s32 SpeedBias = 0;
	static s32 SpeedIntegral = 0;

	static s32 SpeedBiasLowout = 0;
	static s32 SpeedBiasLowoutLast = 0;

	float a = 0.7;

	/*1.计算速度偏差*/
	SpeedBias = left_motor_speed + right_motor_speed - target_speed;

	/*2.对速度偏差进行低通滤波(low_out=(1-a)*Ek+a*low_out_last)*/
	SpeedBiasLowout = (1-a) * SpeedBias + a * SpeedBiasLowoutLast;
	SpeedBiasLowoutLast = SpeedBiasLowout;

	/*3.对速度偏差进行累计积分*/
	SpeedIntegral += SpeedBiasLowout;

	/*4.积分限幅*/
	if(SpeedIntegral > 10000)
		SpeedIntegral = 10000;
	else if(SpeedIntegral < -10000)
		SpeedIntegral = -10000;

	/*5.速度环输出*/
	VelocityLoopOutput = BalParam.PID.VelocityKp * SpeedBiasLowout + BalParam.PID.VelocityKi * SpeedIntegral;

	return VelocityLoopOutput;
} 


//////////////////////////////////////////////////////////////
//  函 数 名   : BalCarTurnLoopHandle
//	参	  数: gyro_z陀螺仪Z轴角速度、turn_speed转向速度
//  作     者: Baymax
//  生成日期   : 2025-07-19
//  功能描述   : 平衡小车转向环数据处理(转向环P:Kp × 转向速度)
//////////////////////////////////////////////////////////////
s32 BalCarTurnLoopHandle(s32 gyro_z, s32 turn_speed)
{
	s32 pwm_out = 0;

	pwm_out = BalParam.PID.TurnKp * gyro_z + 10 * turn_speed ;

	return pwm_out;
}


