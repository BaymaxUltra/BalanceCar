#include "includings.h"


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








