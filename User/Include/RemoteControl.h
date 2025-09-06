#ifndef __REMOTE_CONTROL_H
#define __REMOTE_CONTROL_H
#include "sys.h"

#define BALANCECAR_HEADER			0xAC
#define RC2BC_ADDR					0x03
#define BC2RC_ADDR					0x04
#define BC2RC_DATA_LEN				0x0B


void RemoteControlRecvHandle(T_emRemoteController *pFrame);



#endif
