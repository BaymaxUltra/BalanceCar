#ifndef CONFIG_H
#define CONFIG_H
#include "sys.h"

#define HEADER_ONE			0xAC
#define REMOTECTRL_ADDR		0x03
#define REMOTECTRL_DATANUM	0x04
#define RMCTRL_RECV_BUF_LEN	0x08
#define RMCTRL_SEND_BUF_LEN	0x08

#define BLUETOOTH_ADDR		0x04
#define BLUETOOTH_DATANUM	0x08


typedef struct RemoteController
{
	u8 RemoteCtrlRecvData[RMCTRL_RECV_BUF_LEN];
	u8 RemoteCtrlSendData[RMCTRL_SEND_BUF_LEN];
}T_emRemoteController;


typedef struct SystemParam
{
	volatile u32 SystemRunTimeMs;
}T_emSystemParam;


typedef struct GyroscopeParam
{
	float Pitch;
	float Roll;
	float Yaw;
}T_emGyroscopeParam;

typedef struct BalanceCarParam
{
	float TargetSpeed;
	int VerticalLoopOuput;
	int VelocityLoopOutput;
	int TurnLoopOutput;

	T_emGyroscopeParam GyroParam;
	T_emSystemParam SysParam;
	T_emRemoteController RmCtrlParam;
	
}T_emBalanceCarParam;

extern T_emBalanceCarParam BalParam;


#endif
