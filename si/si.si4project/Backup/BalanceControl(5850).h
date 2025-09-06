#ifndef __BALANCE_CONTROL_H
#define __BALANCE_CONTROL_H
#include "sys.h"






void BalanceCarWorkModeHandle(T_emBalanceCarWorkMode workmode);
void BalanceCar_Idle_But_KeepBalancing_Handle(void);
void BalanceCar_Movement_Handle(void);
void BalanceCar_PowerOff_Handle(void);
void BalanceCar_Stop_Handle(void);




#endif

