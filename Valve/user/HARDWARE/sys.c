#include "sys.h"
#include "flash.h"	 
/************************************************************************************
************************************************************************************

************************************************************************************
************************************************************************************/


u8	USART1_Receive[USART1_Buff_Length];		//串口接收数组
u16	USART1_count;				//串口接收计数器
u16	USART1_receive_num;			//串口接收数量
u8	USART2_Receive[USART2_Buff_Length];		//串口接收数组
u16	USART2_count;				//串口接收计数器
u16	USART2_receive_num;			//串口接收数量
u8	USART3_Receive[USART3_Buff_Length];		//串口接收数组
u16	USART3_count;				//串口接收计数器	
u16	USART3_receive_num;			//串口接收数量	 
u8	UART4_Receive[UART4_Buff_Length];		//串口接收数组
u16	UART4_count;				//串口接收计数器	
u16	UART4_receive_num;			//串口接收数量	
u8	UART5_Receive[UART5_Buff_Length];		//串口接收数组
u16	UART5_count;				//串口接收计数器	
u16	UART5_receive_num;			//串口接收数量	

u8	USART1_Send[USART1_Buff_Length];
u8	USART2_Send[USART2_Buff_Length];
u8	USART3_Send[USART3_Buff_Length];
u8	UART4_Send[UART4_Buff_Length];
u8	UART5_Send[UART5_Buff_Length];


u8	LED_GSM_Status;
u8	LED_GPS_Status;
u8	LED_Signal_Status=0;
u8	Sys_Time_Day[9]="20140526";//20140526	系统时间，从登陆服务器的Load中读
u8	Sys_TIme_Hour[7]="203031";

//信号量
OS_EVENT *USART1Sem;
OS_EVENT *USART2Sem;
OS_EVENT *USART3Sem;
OS_EVENT *UART4Sem;
OS_EVENT *GPRSSem;
OS_EVENT *GPRS_Muxtex;

void RCC_Configuration(void)
{
   ErrorStatus HSEStartUpStatus;   
  /* RCC system reset(for debug purpose) */
  RCC_DeInit();		   
  /* Enable HSE */
  RCC_HSEConfig(RCC_HSE_ON);  
  /* Wait till HSE is ready */
  HSEStartUpStatus = RCC_WaitForHSEStartUp();	  
  if(HSEStartUpStatus == SUCCESS)
  {
    /* Enable Prefetch Buffer */
    FLASH_PrefetchBufferCmd(FLASH_PrefetchBuffer_Enable); 
    /* Flash 2 wait state */
    FLASH_SetLatency(FLASH_Latency_2);	   
    /* HCLK = SYSCLK */
    RCC_HCLKConfig(RCC_SYSCLK_Div1);     
    /* PCLK2 = HCLK */
    RCC_PCLK2Config(RCC_HCLK_Div1);    
    /* PCLK1 = HCLK/2 */
    RCC_PCLK1Config(RCC_HCLK_Div2);	  
    /* PLLCLK = 8MHz * 9 = 72 MHz */
    RCC_PLLConfig(RCC_PLLSource_HSE_Div1, RCC_PLLMul_9);   
    /* Enable PLL */ 
    RCC_PLLCmd(ENABLE);	  
    /* Wait till PLL is ready */
    while(RCC_GetFlagStatus(RCC_FLAG_PLLRDY) == RESET)
    {
    }
    /* Select PLL as system clock source */
    RCC_SYSCLKConfig(RCC_SYSCLKSource_PLLCLK);	
    /* Wait till PLL is used as system clock source */
    while(RCC_GetSYSCLKSource() != 0x08)
    {
    }
   }  
	//其他所有的时钟在各个函数中自己开
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);	  
	RCC_APB2PeriphClockCmd( RCC_APB2Periph_GPIOA | RCC_APB2Periph_USART1, ENABLE);	  //串口
	/* USART2 Periph clock enable */
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2 | RCC_APB1Periph_USART3, ENABLE);
}


void NVIC_Configuration(void)
{ 
	NVIC_InitTypeDef NVIC_InitStructure;
	
	#ifdef  VECT_TAB_RAM  
	/* Set the Vector Table base location at 0x20000000 */ 
	NVIC_SetVectorTable(NVIC_VectTab_RAM, 0x0); 
	#else  /* VECT_TAB_FLASH  */
	/* Set the Vector Table base location at 0x08000000 */ 
	NVIC_SetVectorTable(NVIC_VectTab_FLASH, 0x0);   
	#endif
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_0);  
	/* Enable the SysTick Interrupt */
	NVIC_InitStructure.NVIC_IRQChannel = SysTick_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);	
	
	/* Enable the USART1 Interrupt */
	NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn ;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);	  	

	/* Enable the USART2 Interrupt */
	NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn ;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);		
	
	/* Enable the USART3 Interrupt */
	NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn ;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);	
	
	/* Enable the UART4 Interrupt */
	NVIC_InitStructure.NVIC_IRQChannel = UART4_IRQn ;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);	

	/* Enable the UART5 Interrupt */
	NVIC_InitStructure.NVIC_IRQChannel = UART5_IRQn ;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);	

	//TIM2
	NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn; //通道 2
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;//
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3; //
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);		 
	
	//定时器3 
	NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn; //通道 6
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;//
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3; //
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	//定时器4
	NVIC_InitStructure.NVIC_IRQChannel = TIM4_IRQn; //通道 5
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;//
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3; //
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	//定时器5
	NVIC_InitStructure.NVIC_IRQChannel = TIM5_IRQn; //
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;//
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3; //
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);	
	
	//定时器6
	NVIC_InitStructure.NVIC_IRQChannel = TIM6_IRQn; //
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;//
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3; //
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);	
}



void GPIO_Configuration(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOC | 
	RCC_APB2Periph_GPIOD | RCC_APB2Periph_GPIOE | RCC_APB2Periph_GPIOF | RCC_APB2Periph_GPIOG | RCC_APB2Periph_AFIO, ENABLE);		
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2|RCC_APB1Periph_USART3|RCC_APB1Periph_UART4|RCC_APB1Periph_UART5, ENABLE);	
	//串口1-5
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9 ;//USART1
	GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
	GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2 ;//USART2
	GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
	GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10 ;//USART3
	GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10 ;//UART4
	GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOC, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOC, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12 ;//UART5
	GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOC, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOD, &GPIO_InitStructure);	

	//485Control
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 ;
	GPIO_InitStructure.GPIO_Speed =GPIO_Speed_10MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOD, &GPIO_InitStructure);
	
	//LED1-3
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11 ;
	GPIO_InitStructure.GPIO_Speed =GPIO_Speed_10MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7 ;
	GPIO_InitStructure.GPIO_Speed =GPIO_Speed_10MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14 ;
	GPIO_InitStructure.GPIO_Speed =GPIO_Speed_10MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOD, &GPIO_InitStructure);
	
	//GPRS RESET
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 ;
	GPIO_InitStructure.GPIO_Speed =GPIO_Speed_10MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOD, &GPIO_InitStructure);
	
	//PCF8563 SCL PB6 SDA PB5
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_6  ;
	GPIO_InitStructure.GPIO_Speed =GPIO_Speed_10MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

}


void Timer_Config(void)//ms定时器
{
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2 | RCC_APB1Periph_TIM3 |RCC_APB1Periph_TIM4 |
	RCC_APB1Periph_TIM5 | RCC_APB1Periph_TIM6, ENABLE);
/*****************定时器2,串口接收**********************/
	TIM_DeInit(TIM2);
	TIM_TimeBaseStructure.TIM_Period = 10; //自动重装载寄存器的值,2000为1s
	TIM_TimeBaseStructure.TIM_Prescaler = (36000 - 1); //时钟预分频数
	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1; //采样分频
	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);
	TIM_ClearFlag(TIM2, TIM_FLAG_Update); //清除溢出中断标志
	TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);
/*****************定时器3,串口接收**********************/
	TIM_DeInit(TIM3);
	TIM_TimeBaseStructure.TIM_Period = 10; //自动重装载寄存器的值,2000为1s
	TIM_TimeBaseStructure.TIM_Prescaler = (36000 - 1); //时钟预分频数
	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1; //采样分频
	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);
	TIM_ClearFlag(TIM3, TIM_FLAG_Update); //清除溢出中断标志
	TIM_ITConfig(TIM3,TIM_IT_Update,ENABLE);
/****************定时器4,串口接收**************/
	TIM_DeInit(TIM4);
	TIM_TimeBaseStructure.TIM_Period = 10; //自动重装载寄存器的值,2000为1s
	TIM_TimeBaseStructure.TIM_Prescaler = (36000 - 1); //时钟预分频数
	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1; //采样分频
	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM4, &TIM_TimeBaseStructure);
	TIM_ClearFlag(TIM4, TIM_FLAG_Update); //清除溢出中断标志
	TIM_ITConfig(TIM4,TIM_IT_Update,ENABLE);
/****************定时器5,串口接收**************/
	TIM_DeInit(TIM5);
	TIM_TimeBaseStructure.TIM_Period = 10; //自动重装载寄存器的值,2000为1s
	TIM_TimeBaseStructure.TIM_Prescaler = (36000 - 1); //时钟预分频数
	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1; //采样分频
	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM5, &TIM_TimeBaseStructure);
	TIM_ClearFlag(TIM5, TIM_FLAG_Update); //清除溢出中断标志
	TIM_ITConfig(TIM5,TIM_IT_Update,ENABLE);
/****************定时器6,串口接收**************/
	TIM_DeInit(TIM6);
	TIM_TimeBaseStructure.TIM_Period = 20; //自动重装载寄存器的值,2000为1s
	TIM_TimeBaseStructure.TIM_Prescaler = (36000 - 1); //时钟预分频数
	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1; //采样分频
	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM6, &TIM_TimeBaseStructure);
	TIM_ClearFlag(TIM6, TIM_FLAG_Update); //清除溢出中断标志
	TIM_ITConfig(TIM6,TIM_IT_Update,ENABLE);
}

/*
 *函数功能：配置CPU的SPI外设的工作模式
 *
 */
void SPI_Config(void)
{
	SPI_InitTypeDef  SPI_InitStructure;		
	/*!< SPI configuration*/
	SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
	SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
	SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;
	SPI_InitStructure.SPI_CPOL = SPI_CPOL_Low;
	SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;
	SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;
	SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_32;
	SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;
	/*不明白这个是干什么的*/
	SPI_InitStructure.SPI_CRCPolynomial = 7;
	SPI_Init(SPI1, &SPI_InitStructure);	 	
	/*!< Enable SPI  */
	SPI_Cmd(SPI1, ENABLE);
}


void USART_Configuration(USART_TypeDef* USARTx, u32 BaudRate, u16 WordLength, u16 StopBits, u16 Parity)
{	
	USART_InitTypeDef USART_InitStructure; 	
	    //USART工作在异步模式下
    USART_InitStructure.USART_BaudRate = BaudRate;//波特率
    USART_InitStructure.USART_WordLength = WordLength;//数据位数
    USART_InitStructure.USART_StopBits = StopBits;//一个停止位
    USART_InitStructure.USART_Parity = Parity ;//无奇偶校验位
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//无硬件控制流
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;//发送接收均使	


    USART_Init(USARTx, &USART_InitStructure);
	  /* Enable USART2 Receive and Transmit interrupts */
 	USART_ITConfig(USARTx, USART_IT_RXNE, ENABLE);
    /* Enable the USARTx */
    USART_Cmd(USARTx, ENABLE);
}


#define CTRL_TICKINT_Set      ((u32)0x00000002)
#define CTRL_TICKINT_Reset    ((u32)0xFFFFFFFD)
void SysTick_ITConfig(FunctionalState NewState)
{
  /* Check the parameters */
  assert_param(IS_FUNCTIONAL_STATE(NewState));

  if (NewState != DISABLE)
  {
    SysTick->CTRL |= CTRL_TICKINT_Set;
  }
  else
  {
    SysTick->CTRL &= CTRL_TICKINT_Reset;
  }
}

void SysTick_Configuration(void)
{
 //	SysTick->CTRL&=~(1<<2);//SYSTICK使用外部时钟源
	/* Select HCLK/8 as SysTick clock source */
  	SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8); // 设置SysTick时钟源为AHB时钟除以8 ；
	SysTick_ITConfig(ENABLE);  //  使能SysTick中断 ；
//	SysTick->CTRL|=1<<1;   //开启SYSTICK中断
	SysTick->LOAD=9000;    //产生1ms中断
	//bit2清空,选择外部时钟  HCLK/8
	SysTick->CTRL|=1<<0;   //开启SYSTICK
}



//初始化独立看门狗
//prer:分频数:0~7(只有低3位有效!)
//分频因子=4*2^prer.但最大值只能是256!
//rlr:重装载寄存器值:低12位有效,最大只能是4096
//时间计算(大概):Tout=40K/((4*2^prer)*rlr)值.
void IWDG_Init(u8 prer,u16 rlr)
{
//	IWDG->KR=0X5555;//使能对IWDG->PR和IWDG->RLR的写
//	IWDG->PR=prer; //LSI/32=40Khz/4*2^pre
//	IWDG->RLR=rlr; //从加载寄存器 IWDG->RLR
//	IWDG->KR=0XAAAA;//reload
//	IWDG->KR=0XCCCC;//使能看门狗

	IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);/* Register write functions allow dogs*/
	IWDG_SetPrescaler(IWDG_Prescaler_256);/*  40K/256=156HZ(6.4ms) */ 	
	IWDG_SetReload(781*4); /* 喂狗时间 5s/6.4mS=781 */
	IWDG_ReloadCounter();/* 喂狗*/ //20s
	IWDG_Enable();                                                                         /* 使能*/
}

//喂独立看门狗
void IWDG_Feed(void)
{
	IWDG->KR=0XAAAA;//reload
}


void DelayMs(u32 nMs)
{
	u32 i;
	for(; nMs !=0; nMs--)
	{
 	i = 10301;
		while(i--);
	}
}


void DelayUs(u32 nUs)
{
	u32 i;
	for(; nUs !=0; nUs--)
	{
 	i = 10;
		while(i--);
	}
}




void SoftReset(void)
{
	*((u32 *)0xE000ED0C) = 0x05fa0004;    //实现系统复位
}


//写配置信息
void	Write_Config_IP(void)
{
	u16 i,j;
	u8	temp[50];
//	u16 temp[50];
	
	for(i=0;i<25;i++)  //IP和端口
	temp[i]=IP_Ports[i];
	temp[30]=Request_ID>>24;//模块地址和登录密码,均为ASCII码，不是字符
	temp[31]=Request_ID>>16;
	temp[32]=Request_ID>>8;
	temp[33]=Request_ID;
	temp[34]=Request_PWD>>8;
	temp[35]=Request_PWD;
	for(i=0;i<11;i++)
	temp[36+i]=Administrator[i];//非字符，还是ASCII码 ，管理员号码
	temp[47]=Busy_Interval;//忙时间隔
	temp[48]=Free_Interval;//显示间隔
	DataToPage_ViaBuffer_WithErase_OneWay(2,0,0,temp,Config1_Length);
//	FlashClear(Config1_Offset, Config1_Length);
//	DelayMs(200); 

//	for(i=0;i<25;i++)
//	temp[i]=IP_Ports[i];
//	temp[30]=Request_ID>>16;
//	temp[31]=Request_ID&0xFFFF;
//	temp[32]=Request_PWD;
//	for(i=0;i<11;i++)
//	temp[33+i]=Administrator[i];
//	FlashWrite(Config1_Offset, temp, Config1_Length);
}


void	Read_Config_IP(void)
{
	u16 i,j;
	u8	temp[50];
//	u16 temp[50];
	Continuous_Array_Read(0,0,temp,Config1_Length);
	for(i=0;i<25;i++)
	IP_Ports[i]=temp[i];
	Request_ID=(((u32)temp[30])<<24)+(((u32)temp[31])<<16)+(((u32)temp[32])<<8)+temp[33];
	Request_PWD=(((u16)temp[34])<<8)+temp[35];
	for(i=0;i<11;i++)
	Administrator[i]=temp[36+i]+'0';	
	Busy_Interval=temp[47];
	Free_Interval=temp[48];
	
//	FlashRead(Config1_Offset, temp, Config1_Length);
//	for(i=0;i<25;i++)
//	IP_Ports[i]=temp[i];
//	Request_ID=(((u32)temp[30])<<16)+temp[31];
//	Request_PWD=temp[32];
//	for(i=0;i<11;i++)
//	Administrator[i]=temp[33+i];
}






