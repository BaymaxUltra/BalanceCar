#include "includings.h"

/*
The table below gives the allowed values of the pre-emption priority and subpriority according
to the Priority Grouping configuration performed by NVIC_PriorityGroupConfig function
 ============================================================================================================================
   NVIC_PriorityGroup   | NVIC_IRQChannelPreemptionPriority | NVIC_IRQChannelSubPriority  | Description
 ============================================================================================================================
  NVIC_PriorityGroup_0  |                0                  |            0-15             |   0 bits for pre-emption priority
                        |                                   |                             |   4 bits for subpriority
 ----------------------------------------------------------------------------------------------------------------------------
  NVIC_PriorityGroup_1  |                0-1                |            0-7              |   1 bits for pre-emption priority
                        |                                   |                             |   3 bits for subpriority
 ----------------------------------------------------------------------------------------------------------------------------    
  NVIC_PriorityGroup_2  |                0-3                |            0-3              |   2 bits for pre-emption priority
                        |                                   |                             |   2 bits for subpriority
 ----------------------------------------------------------------------------------------------------------------------------    
  NVIC_PriorityGroup_3  |                0-7                |            0-1              |   3 bits for pre-emption priority
                        |                                   |                             |   1 bits for subpriority
 ----------------------------------------------------------------------------------------------------------------------------    
  NVIC_PriorityGroup_4  |                0-15               |            0                |   4 bits for pre-emption priority
                        |                                   |                             |   0 bits for subpriority                       
 ============================================================================================================================
*/

void Nvic_Init(void)
{
	nvic_init(EXTI9_5_IRQn, NVIC_PriorityGroup_0, 0, 0);
	nvic_init(TIM3_IRQn, NVIC_PriorityGroup_2, 0, 0);
	nvic_init(USART1_IRQn, NVIC_PriorityGroup_1, 1, 0);
	nvic_init(EXTI9_5_IRQn, NVIC_PriorityGroup_1, 1, 1);
}


void nvic_init(uint8_t Channel,uint32_t PriorityGroup,uint8_t PreemptionPriority,uint8_t SubPriority)
{
	NVIC_InitTypeDef NVIC_InitStructure;
	
	NVIC_PriorityGroupConfig(PriorityGroup);
	
	NVIC_InitStructure.NVIC_IRQChannel = Channel;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = PreemptionPriority;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = SubPriority;
	
	NVIC_Init(&NVIC_InitStructure);
}




