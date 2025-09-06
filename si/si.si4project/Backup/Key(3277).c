#include "sys.h"
#include "Key.h"

void KeyScan(bool quick_detect)
{
	#define SHORT_PRESS_TIME_JUDGE				30	//unit:2ms
	#define LONG_PRESS_TIME_JUDGE				500	//unit:2ms
	#define KEY_RELEASE							0	
	#define KEY_PRESS							1
	

	static bool key_status;
	static u16 key_press_tick[KEY_NUM];
	u8 key_io_state[KEY_NUM];
	u8 i = 0;

	key_io_state[0] = KEY_ENTER_IO_STATE;			//Enter°´¼üIO×´Ì¬
	key_io_state[1] = KEY_SELECT_IO_STATE;			//Select°´¼üIO×´Ì¬

	for(i=0;i<KEY_NUM;i++)
	{
		if(key_status == KEY_RELEASE)
		{
			if(key_io_state[i] == RESET)
			{
				key_press_tick[i]++;
			}
			else
			{
				key_status = KEY_PRESS;
			}
		}
		else
		{
			if(key_press_tick[i] >= SHORT_PRESS_TIME_JUDGE)
			{
				keydata.KeyStatus[i] = EM_SHORT_PRESS;
				key_status = KEY_RELEASE;
			}
			else if(key_press_tick[i] >= LONG_PRESS_TIME_JUDGE)
			{
				keydata.KeyStatus[i] = EM_LONG_PRESS;
				key_status = KEY_RELEASE;
			}
			key_press_tick[i] = 0;
		}
	}
}





