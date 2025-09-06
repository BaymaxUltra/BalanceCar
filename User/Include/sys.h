#include "stm32f10x.h"                  // Device header

#include "main.h"
#include "stdbool.h"
/*---------User/Arch Includings---------*/
#include "delay.h"
#include "uart.h"
#include "adc.h"
#include "timer.h"
#include "inv_mpu.h"
#include "inv_mpu_dmp_motion_driver.h"
#include "mpuiic.h"
#include "mpu6050.h"
#include "exti.h"
#include "nvic.h"
#include "gpio.h"
#include "oled.h"
/*---------User/App Includings---------*/
#include "EncoderMotor.h"
#include "OledDisplay.h"
#include "BalanceControl.h"
#include "Gyroscope.h"
#include "RemoteControl.h"
#include "Ultrasound.h"
#include "Bsp.h"
#include "config.h"
#include "BlueTooth.h"
/*------User/Arch/U8g2 Includings------*/
#include "u8g2.h"

/***************************************/
typedef signed char int8_t;
typedef signed short int int16_t;
typedef signed int int32_t;

typedef unsigned char uint8_t;
typedef unsigned short int uint16_t;
typedef unsigned int uint32_t;

typedef int8_t s8;
typedef int16_t s16;
typedef int32_t s32;
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
#define PARAM_FALSE	0
#define PARAM_TRUE	1
#define PARAM_NONE	0
#define DEFAULT 0
#define AK_TRUE		1
#define AK_FALSE	0
#define AK_NULL		((void)(0))
/***************************************/





//位带操作,实现51类似的GPIO控制功能
//具体实现思想,参考<<CM3权威指南>>第五章(87页~92页).
//IO口操作宏定义
#define BITBAND(addr, bitnum) ((addr & 0xF0000000)+0x2000000+((addr &0xFFFFF)<<5)+(bitnum<<2)) 
#define MEM_ADDR(addr)  *((volatile unsigned long  *)(addr)) 
#define BIT_ADDR(addr, bitnum)   MEM_ADDR(BITBAND(addr, bitnum)) 
//IO口地址映射
#define GPIOA_ODR_Addr    (GPIOA_BASE+12) //0x4001080C 
#define GPIOB_ODR_Addr    (GPIOB_BASE+12) //0x40010C0C 
#define GPIOC_ODR_Addr    (GPIOC_BASE+12) //0x4001100C 
#define GPIOD_ODR_Addr    (GPIOD_BASE+12) //0x4001140C 
#define GPIOE_ODR_Addr    (GPIOE_BASE+12) //0x4001180C 
#define GPIOF_ODR_Addr    (GPIOF_BASE+12) //0x40011A0C    
#define GPIOG_ODR_Addr    (GPIOG_BASE+12) //0x40011E0C    

#define GPIOA_IDR_Addr    (GPIOA_BASE+8) //0x40010808 
#define GPIOB_IDR_Addr    (GPIOB_BASE+8) //0x40010C08 
#define GPIOC_IDR_Addr    (GPIOC_BASE+8) //0x40011008 
#define GPIOD_IDR_Addr    (GPIOD_BASE+8) //0x40011408 
#define GPIOE_IDR_Addr    (GPIOE_BASE+8) //0x40011808 
#define GPIOF_IDR_Addr    (GPIOF_BASE+8) //0x40011A08 
#define GPIOG_IDR_Addr    (GPIOG_BASE+8) //0x40011E08 
 
//IO口操作,只对单一的IO口!
//确保n的值小于16!
#define PAout(n)   BIT_ADDR(GPIOA_ODR_Addr,n)  //输出 
#define PAin(n)    BIT_ADDR(GPIOA_IDR_Addr,n)  //输入 

#define PBout(n)   BIT_ADDR(GPIOB_ODR_Addr,n)  //输出 
#define PBin(n)    BIT_ADDR(GPIOB_IDR_Addr,n)  //输入 

#define PCout(n)   BIT_ADDR(GPIOC_ODR_Addr,n)  //输出 
#define PCin(n)    BIT_ADDR(GPIOC_IDR_Addr,n)  //输入 

#define PDout(n)   BIT_ADDR(GPIOD_ODR_Addr,n)  //输出 
#define PDin(n)    BIT_ADDR(GPIOD_IDR_Addr,n)  //输入 

#define PEout(n)   BIT_ADDR(GPIOE_ODR_Addr,n)  //输出 
#define PEin(n)    BIT_ADDR(GPIOE_IDR_Addr,n)  //输入

#define PFout(n)   BIT_ADDR(GPIOF_ODR_Addr,n)  //输出 
#define PFin(n)    BIT_ADDR(GPIOF_IDR_Addr,n)  //输入

#define PGout(n)   BIT_ADDR(GPIOG_ODR_Addr,n)  //输出 
#define PGin(n)    BIT_ADDR(GPIOG_IDR_Addr,n)  //输入

/////////////////////////////////////////////////////////////////
//Ex_NVIC_Config专用定义
#define GPIO_A 0
#define GPIO_B 1
#define GPIO_C 2
#define GPIO_D 3
#define GPIO_E 4
#define GPIO_F 5
#define GPIO_G 6 

#define FTIR   1  //下降沿触发
#define RTIR   2  //上升沿触发

//JTAG模式设置定义
#define JTAG_SWD_DISABLE   0X02
#define SWD_ENABLE         0X01
#define JTAG_SWD_ENABLE    0X00


void memset_stm(void *dest, u8 tempchar, int len);
void memcpy_stm(void *dest, const void *src, int len);
bool OverTimeCounterMs(uint32_t StartTime, uint32_t OverTime);
uint32_t GetSystemRunTimeMs(void);

#ifndef __SYS_H
#define __SYS_H

typedef enum BalanceCarWorkMode
{
	EM_BC_IDLE,					//静置但是保持平衡
	EM_BC_STOP,					//静置但是不保持平衡
	EM_BC_POWER_OFF,			//关机状态
	EM_BC_MOVE					//运动状态
}T_emBalanceCarWorkMode;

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

typedef struct PidParam
{
	float VerticalKp;	//直立环Kp(增益系数)
	float VerticalKd;	//直立环Kd(微分系数)

	float VelocityKp;	//速度环Kp(增益系数)
	float VelocityKi;	//速度环Ki(积分系数)

	float TurnKp;		//转向环Kp
}T_emPidParam;


typedef struct BalanceCarParam
{
	float BalCarTargetSpeed;	//平衡小车目标速度
	float BalCarMiddleAngle;	//平衡小车机械中值(能使小车真正平衡的角度)
	float BalCarTurnSpeed;		//平衡小车转向速度
	s32 BalCarMotorLeftSpeed;
	s32 BalCarMotorRightSpeed;
	s32 VerticalLoopOuput;
	s32 VelocityLoopOutput;
	s32 TurnLoopOutput;
	

	u8 BalCarSOC;
	u8 EnvironmentTemperature;
	u8 EnvironmentHumidity;
	u8 EnvironmentFogPpm;
	

	T_emPidParam PID;
	T_emBalanceCarWorkMode BCWorkMode;

	T_emGyroscopeParam GyroParam;
	T_emSystemParam SysParam;
	T_emRemoteController RmCtrlParam;
	
}T_emBalanceCarParam;

extern T_emBalanceCarParam BalParam;

void BalParamInit(void);
int abs_value(int p);
void CalculateFrameCRC(u8 *frame);




#endif




