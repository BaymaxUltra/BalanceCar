#include "sys.h"



void NRF24L01_DataRecvHandle(uint8_t *recv_data)
{
	static u8 step = 0;

	switch(step)
	{
		case 0:
			if(recv_data[0] == HEADER_ONE)
			{
				
				step++;
			}
			break;

		case 1:

			break;

		default:
			break;
	}
}

void NRF24L01_PackageSend(void)
{
	
}













