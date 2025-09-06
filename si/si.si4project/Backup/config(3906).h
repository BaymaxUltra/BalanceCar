#ifndef CONFIG_H
#define CONFIG_H
#include "sys.h"

#define BALANCECAR_HEADER			0xAC
#define RM2BC_ADDR					0x03
#define RECV_BUF_LEN				30
#define RMCTRL_RECV_BUF_LEN	0x08
#define RMCTRL_SEND_BUF_LEN	0x08

#define BLUETOOTH_ADDR		0x04
#define BLUETOOTH_DATANUM	0x08


typedef struct RemoteController
{
	u8 DestAddr;
	u8 RecvDataLen;
	u8 RecvDataBuf[RECV_BUF_LEN];
	u16 RecvDataCheckSum;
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
