#ifndef __SYS_H
#define __SYS_H	 

//#include <stm32f10x_lib.h>
#include "stm32f10x.h"
#include "includes.h"			  //UCOSII的相关头文件
#include "UserFlash.h"
#include "pcf8563.h"
#include "gprs.h" 
/********************************************************************/
//#define		Debug_Modbus_PLC	 //PLC通讯数据
#define		Debug_GPRS_RawData	 //GPRS原始数据
#define		Debug_GPRS_AnalyzeData//GPRS解析数据
#define		Debug_GPRS_MailData	  //GPRS短信数据
#define		Debug_GPRS_SettingData	  //GPRS远程设置数据
#define		Debug_GPRS_Send		  //
//#define		Debug_Show_Time		  //显示时间

#define		USART1_Buff_Length	100
#define		USART2_Buff_Length	100
#define		USART3_Buff_Length	100
#define		UART4_Buff_Length	200//GPRS接口，数据量较多
#define		UART5_Buff_Length	100


//设置任务堆栈大小
#define SMALL_STK_SIZE   	128
#define MEDIUM_STK_SIZE  	128
#define LARGE_STK_SIZE   	512	//
#define START_STK_SIZE   	128	//

//设置任务优先级
#define START_TASK_Prio     35
#define TASK1_TASK_Prio     6
#define TASK2_TASK_Prio     12
#define TASK3_TASK_Prio     10
#define TASK4_TASK_Prio     15
#define TASK5_TASK_Prio     18
#define TASK6_TASK_Prio     20
#define GPRS_Muxtex_Prio		8//

//任务堆栈
extern OS_STK  TASK_START_STK[START_STK_SIZE];
extern OS_STK  TASK_TASK1_STK[SMALL_STK_SIZE];
extern OS_STK  TASK_TASK2_STK[SMALL_STK_SIZE];
extern OS_STK  TASK_TASK3_STK[LARGE_STK_SIZE];
extern OS_STK  TASK_TASK4_STK[SMALL_STK_SIZE];
extern OS_STK  TASK_TASK5_STK[LARGE_STK_SIZE];
extern OS_STK  TASK_TASK6_STK[SMALL_STK_SIZE];







#define		LED1_ON			{PAout(11)=0;LED_GSM_Status=1;}
#define		LED1_OFF		{PAout(11)=1;LED_GSM_Status=0;}
#define		LED2_ON			{PCout(7)=0;LED_GPS_Status=1;}
#define		LED2_OFF		{PCout(7)=1;LED_GPS_Status=0;}
#define		LED3_ON			{PDout(14)=1;LED_Signal_Status=1;}
#define		LED3_OFF		{PDout(14)=0;LED_Signal_Status=0;}


#define		RS485_Receive	{PDout(4)=0;}
#define		RS485_Send		{PDout(4)=1;}

///////////////////////////////////////////////////////////////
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






#define Read_DI1 		PCin(5)
#define Read_DI2 		PBin(0)
#define Read_DI3 		PBin(1)
#define Read_DI4 		PFin(11)


#define Timeout_1			100//超时次数
#define Timeout_2			5//
typedef enum 
{
	OFF = 0,
	ON = 1,
}LED_Status;



///////////////////////////////////////////////////////////////// 
extern void System_Sleep(void);
extern void	RCC_Configuration(void);
extern void	NVIC_Configuration(void);
extern void	GPIO_Configuration(void);
extern void	SysTick_Configuration(void);
extern void TIM2_ETR_Configuration(void); //只用一个外部脉冲端口
extern void USART_Configuration(USART_TypeDef* USARTx, u32 BaudRate, u16 WordLength, u16 StopBits, u16 Parity);
extern void Timer_Config(void);
extern void SoftReset(void);//软复位	
extern void DelayUs(u32 nUs);
extern void DelayMs(u32 nMs);




extern  u8	USART1_Receive[USART1_Buff_Length];		//串口接收数组
extern  u16	USART1_count;				//串口接收计数器
extern  u16	USART1_receive_num;			//串口接收数量
extern  u8	USART2_Receive[USART2_Buff_Length];		//串口接收数组
extern  u16	USART2_count;				//串口接收计数器
extern  u16	USART2_receive_num;			//串口接收数量
extern  u8	USART3_Receive[USART3_Buff_Length];		//串口接收数组
extern  u16	USART3_count;				//串口接收计数器	
extern  u16	USART3_receive_num;			//串口接收数量	 
extern  u8	UART4_Receive[UART4_Buff_Length];		//串口接收数组
extern  u16	UART4_count;				//串口接收计数器	
extern  u16	UART4_receive_num;			//串口接收数量	
extern  u8	UART5_Receive[UART5_Buff_Length];		//串口接收数组
extern  u16	UART5_count;				//串口接收计数器	
extern  u16	UART5_receive_num;			//串口接收数量	

extern u8	USART1_Send[USART1_Buff_Length];
extern u8	USART2_Send[USART2_Buff_Length];
extern u8	USART3_Send[USART3_Buff_Length];
extern u8	UART4_Send[UART4_Buff_Length];
extern u8	UART5_Send[UART5_Buff_Length];

extern  u8	LED_GSM_Status;
extern  u8	LED_GPS_Status;
extern	u8	LED_Signal_Status;

extern	u8	Sys_Time_Day[9];//20140526  1303	系统时间，从登陆服务器的Load中读
extern	u8	Sys_TIme_Hour[7];

extern  u8	IP_Ports[25];//IP和端口
extern	u32	Request_ID;//??????????ID,24?
extern	u16	Request_PWD;//????????????

extern u8	Busy_Interval;//????,??10ms
extern u8	Free_Interval;//????,??min
//信号量
extern OS_EVENT *USART1Sem;
extern OS_EVENT *USART2Sem;
extern OS_EVENT *USART3Sem;
extern OS_EVENT *UART4Sem;
extern OS_EVENT *GPRSSem;
extern OS_EVENT *GPRS_Muxtex;


void	Write_Config_IP(void);
void	Read_Config_IP(void);
void	Write_Config_ID_PWD(void);
void	Read_Config_ID_PWD(void);





#endif







