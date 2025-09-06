#include "sys.h"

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
			if(tempchar == RM2BC_ADDR)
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
				ReadRemoteControlCommand(&BalParam.RmCtrlParam);
				step = 0;
			}
			break;
			
		default:
			step = 0;
			break;
	}
}


void ReadRemoteControlCommand(T_emRemoteController *pFrame)
{
	
}

void NRF24L01_PackageSend(void)
{
	
}













