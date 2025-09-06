#ifndef __KEY_H
#define __KEY_H

#define KEY_NUM						2
#define KEY_ENTER_IO_STATE 			GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1)
#define KEY_SELECT_IO_STATE			GPIO_ReadInputDataBit(GPIOC, GPIO_Pin_13)

typedef enum
{
	EM_POWER_OFF,
	EM_POWER_ON
}T_emPowerKeyState;


typedef enum
{
	EM_NONE_PRESS,
	EM_SHORT_PRESS,
	EM_LONG_PRESS
}T_emKeyState;

typedef struct
{
	T_emKeyState KeyStatus[KEY_NUM];

	//T_emPowerKeyState KeyEnterState;
	//T_emPowerKeyState KeySelectState;
}T_KeyData;

extern volatile T_KeyData keydata;


void KeyScan(bool quick_detect);


#endif

