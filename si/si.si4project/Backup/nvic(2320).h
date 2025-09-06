#ifndef __NVIC_H
#define __NVIC_H
#include "sys.h"


void NvicPriorityInit(void);
void nvic_init(uint8_t Channel,uint32_t PriorityGroup,uint8_t PreemptionPriority,uint8_t SubPriority);
void Nvic_Init(void);



#endif

