#include "includings.h"



//////////////////////////////////////////////////////////////
//  函 数 名   : NRF24L01_SingleByteRecv
//	参	  数: tempchar接收的1个字节
//  作     者: Baymax
//  生成日期   : 2025-07-09
//  功能描述   : 用于接收遥控器发来的每个字节
//////////////////////////////////////////////////////////////
void NRF24L01_SingleByteRecv(u8 tempchar)
{
	static u8 step = 0;
	static u16 checksum = 0;
	static u8 i = 0;
	
	switch(step)
	{
		case 0:
			if(tempchar == BALANCECAR_HEADER)
			{
				checksum = 0;
				step = 1;
			}
			break;

		case 1:
			if(tempchar == RC2BC_ADDR)
			{
				BalParam.RmCtrlParam.DestAddr = tempchar;
				checksum += tempchar;
				step = 2;
			}
			else
				step = 0;
			break;

		case 2:
			BalParam.RmCtrlParam.RecvDataLen = tempchar;
			checksum += tempchar;
			step = 3;
			break;

		case 3:
			if(i < RECV_BUF_LEN)
			{
				BalParam.RmCtrlParam.RecvDataBuf[i++] = tempchar;
				checksum += tempchar;
				if(i == BalParam.RmCtrlParam.RecvDataLen)
					step = 4;
				else if(i > BalParam.RmCtrlParam.RecvDataLen)
					step = 0;
			}
			else
				step = 0;	
			break;

		case 4:
			BalParam.RmCtrlParam.RecvDataCheckSum = (u16)tempchar << 8;
			step = 5;
			break;

		case 5:
			BalParam.RmCtrlParam.RecvDataCheckSum |= (u16)tempchar;
			if(checksum == BalParam.RmCtrlParam.RecvDataCheckSum)

			{
				RemoteControlRecvHandle(&BalParam.RmCtrlParam);
				step = 0;
			}
			break;
			
		default:
			step = 0;
			break;
	}
}

//////////////////////////////////////////////////////////////
//  函 数 名   : RemoteControlRecvHandle
//	参	  数: *pFrame存储遥控器发来1帧数据的结构体
//  作     者: Baymax
//  生成日期   : 2025-07-09
//  功能描述   : 用于分析遥控器的指令并回码
//////////////////////////////////////////////////////////////
void RemoteControlRecvHandle(T_emRemoteController *pFrame)
{
	u8 SendPackage[50] = {0};
	u8 data[20] = {0};
	u8 len = 0;
	u16 checksum = 0;

	if(pFrame->DestAddr == RC2BC_ADDR)
	{
		SendPackage[0] = BALANCECAR_HEADER;			//协议头帧
		SendPackage[1] = BC2RC_ADDR;				//遥控器地址
		SendPackage[2] = BC2RC_DATA_LEN;			//数据长度

		data[1] = BalParam.BalCarSOC;				//小车的SOC电量
		data [2] = BalParam.EnvironmentHumidity;	//小车环境湿度
		data[3] = BalParam.EnvironmentFogPpm;		//小车环境烟雾浓度
		
	}
}














