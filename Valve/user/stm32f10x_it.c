/**
  ******************************************************************************
  	  中断处理函数
  */ 

/* Includes ------------------------------------------------------------------*/
//#include "stm32f10x_it.h"
#include "includes.h"
#include "usart.h"				   //串口的字符串操作
#include "sys.h"				  //系统硬件初始化操作
#include "stdio.h"





void SysTick_Handler(void)
{
	OS_ENTER_CRITICAL(); /* Tell uC/OS-II that we are starting an ISR  */
    OSIntNesting++;
    OS_EXIT_CRITICAL();	  
    OSTimeTick();        /* Call uC/OS-II's OSTimeTick()               */  
    OSIntExit();         /* Tell uC/OS-II that we are leaving the ISR  */
}




void USART1_IRQHandler(void)
{	 	
	OS_ENTER_CRITICAL(); /* Tell uC/OS-II that we are starting an ISR  */
    OSIntNesting++;
    OS_EXIT_CRITICAL();	 																											
	if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
	{
//		TIM_Cmd(TIM2, ENABLE); //开启定时器
//		TIM_SetCounter(TIM2, 0);   //计数器清零		
		USART1_Receive[USART1_count++]=USART_ReceiveData(USART1);   	//读寄存器，否则出错 
		if(USART1_count>=2)
		{
			if((USART1_Receive[USART1_count-2]==0x0D)&&(USART1_Receive[USART1_count-1]==0x0A))
			{
				USART1_receive_num=USART1_count;  //1帧数据结束，告诉主程序进行数据解析
				USART1_Receive[USART1_receive_num]=0;//字符串结束
				USART1_count=0;
				OSSemPost(USART1Sem);
			}
		}
		if(USART1_count>=USART1_Buff_Length)	  
		USART1_count = 0;
	} 
  	OSIntExit();         /* Tell uC/OS-II that we are leaving the ISR  */ 
}

void USART2_IRQHandler(void)
{	 	
	OS_ENTER_CRITICAL(); /* Tell uC/OS-II that we are starting an ISR  */
    OSIntNesting++;
    OS_EXIT_CRITICAL();	 																											
	if(USART_GetITStatus(USART2, USART_IT_RXNE) != RESET)
	{
		TIM_Cmd(TIM3, ENABLE); //开启定时器
		TIM_SetCounter(TIM3, 0);   //计数器清零		
		USART2_Receive[USART2_count++]=USART_ReceiveData(USART2);   	//读寄存器，否则出错 
//		if(USART2_count>=USART2_Buff_Length)	  
//		USART2_count = 0;	  
	} 
  	OSIntExit();         /* Tell uC/OS-II that we are leaving the ISR  */ 
}

void USART3_IRQHandler(void)
{	 	
	OS_ENTER_CRITICAL(); /* Tell uC/OS-II that we are starting an ISR  */
    OSIntNesting++;
    OS_EXIT_CRITICAL();	 																											
	if(USART_GetITStatus(USART3, USART_IT_RXNE) != RESET)
	{	
//		TIM_Cmd(TIM4, ENABLE); //开启定时器
//		TIM_SetCounter(TIM4, 0);   //计数器清零	
		USART3_Receive[USART3_count++]=USART_ReceiveData(USART3);   	//读寄存器，否则出错 	  
	} 
  	OSIntExit();         /* Tell uC/OS-II that we are leaving the ISR  */ 
}



void UART4_IRQHandler(void)
{	 	
	OS_ENTER_CRITICAL(); /* Tell uC/OS-II that we are starting an ISR  */
    OSIntNesting++;
    OS_EXIT_CRITICAL();	 																											
	if(USART_GetITStatus(UART4, USART_IT_RXNE) != RESET)
	{	
		TIM_Cmd(TIM5, ENABLE); //开启定时器
		TIM_SetCounter(TIM5, 0);   //计数器清零	
		UART4_Receive[UART4_count++]=USART_ReceiveData(UART4);   	//读寄存器，否则出错 	  
	} 
  	OSIntExit();         /* Tell uC/OS-II that we are leaving the ISR  */ 
}

void UART5_IRQHandler(void)
{	 	
	OS_ENTER_CRITICAL(); /* Tell uC/OS-II that we are starting an ISR  */
    OSIntNesting++;
    OS_EXIT_CRITICAL();	 																											
	if(USART_GetITStatus(UART5, USART_IT_RXNE) != RESET)
	{	
		TIM_Cmd(TIM6, ENABLE); //开启定时器
		TIM_SetCounter(TIM6, 0);   //计数器清零	
		UART5_Receive[UART5_count++]=USART_ReceiveData(UART5);   	//读寄存器，否则出错 	  
	} 
  	OSIntExit();         /* Tell uC/OS-II that we are leaving the ISR  */ 
}


//定时器2
void TIM2_IRQHandler(void)
{
	OS_ENTER_CRITICAL(); /* Tell uC/OS-II that we are starting an ISR  */
    OSIntNesting++;
    OS_EXIT_CRITICAL();	
	if ( TIM_GetITStatus(TIM2 , TIM_IT_Update) != RESET ) 
	{
		USART1_receive_num=USART1_count;  //1帧数据结束，告诉主程序进行数据解析
		USART1_Receive[USART1_receive_num]=0;//字符串结束
		USART1_count=0;
		//$GNRMC,054717.000,A,2238.5282,N,11400.0275,E,0.02,143.96,280514,,,A*73   北斗模块信号
		if((USART1_Receive[0]=='$')&&(USART1_Receive[1]=='G')&&(USART1_Receive[2]=='N')
		&&(USART1_Receive[3]=='R')&&(USART1_Receive[4]=='M')&&(USART1_Receive[5]=='C'))
		OSSemPost(USART1Sem);

//$GPRMC,083042.00,A,3853.25316,N,12131.58824,E,0.176,,250514,,,A*77  GPS
//		if((USART1_Receive[0]=='$')&&(USART1_Receive[1]=='G')&&(USART1_Receive[2]=='P')
//		&&(USART1_Receive[3]=='R')&&(USART1_Receive[4]=='M')&&(USART1_Receive[5]=='C'))
//		OSSemPost(USART1Sem);
		TIM_Cmd(TIM2, DISABLE); //关闭定时器
		TIM_ClearITPendingBit(TIM2 , TIM_FLAG_Update);	
	}									   
	OSIntExit();         /* Tell uC/OS-II that we are leaving the ISR  */
} 

//定时器3 ,  串口
void TIM3_IRQHandler(void)
{
	OS_ENTER_CRITICAL(); /* Tell uC/OS-II that we are starting an ISR  */
    OSIntNesting++;
    OS_EXIT_CRITICAL();	
	if ( TIM_GetITStatus(TIM3 , TIM_IT_Update) != RESET ) 
	{
		USART2_receive_num=USART2_count;  //1帧数据结束，告诉主程序进行数据解析
		USART2_Receive[USART2_receive_num]=0;//字符串结束
		USART2_count=0;
		OSSemPost(USART2Sem);
		TIM_Cmd(TIM3, DISABLE); //关闭定时器
		TIM_ClearITPendingBit(TIM3 , TIM_FLAG_Update);	
	}									   
	OSIntExit();         /* Tell uC/OS-II that we are leaving the ISR  */
}






//定时器4
void TIM4_IRQHandler(void)
{		
	OS_ENTER_CRITICAL(); /* Tell uC/OS-II that we are starting an ISR  */
    OSIntNesting++;
    OS_EXIT_CRITICAL();	
	if ( TIM_GetITStatus(TIM4 , TIM_IT_Update) != RESET ) 
	{
		USART3_receive_num=USART3_count;  //1帧数据结束，告诉主程序进行数据解析
		USART3_Receive[USART3_receive_num]=0;//字符串结束
		USART3_count=0;
		OSSemPost(USART3Sem);
		TIM_Cmd(TIM4, DISABLE); //关闭定时器
		TIM_ClearITPendingBit(TIM4 , TIM_FLAG_Update);	
	}									   
	OSIntExit();         /* Tell uC/OS-II that we are leaving the ISR  */
}


//定时器5
u8 temp_light=0;
void TIM5_IRQHandler(void)
{		
	OS_ENTER_CRITICAL(); /* Tell uC/OS-II that we are starting an ISR  */
    OSIntNesting++;
    OS_EXIT_CRITICAL();	
	if ( TIM_GetITStatus(TIM5 , TIM_IT_Update) != RESET ) 
	{
		UART4_receive_num=UART4_count;  //1帧数据结束，告诉主程序进行数据解析
		UART4_Receive[UART4_receive_num]=0;//字符串结束
		UART4_count=0;
		if(UART4_receive_num<=UART4_Buff_Length)
		OSSemPost(UART4Sem);
		TIM_Cmd(TIM5, DISABLE); //关闭定时器
		TIM_ClearITPendingBit(TIM5 , TIM_FLAG_Update);	
	}										   
	OSIntExit();         /* Tell uC/OS-II that we are leaving the ISR  */
}


void TIM6_IRQHandler(void)
{		
	OS_ENTER_CRITICAL(); /* Tell uC/OS-II that we are starting an ISR  */
    OSIntNesting++;
    OS_EXIT_CRITICAL();	
	if ( TIM_GetITStatus(TIM6 , TIM_IT_Update) != RESET ) 
	{
		UART5_receive_num=UART5_count;  //1帧数据结束，告诉主程序进行数据解析
		UART5_Receive[UART5_receive_num]=0;//字符串结束
		UART5_count=0;
		TIM_Cmd(TIM6, DISABLE); //关闭定时器
		TIM_ClearITPendingBit(TIM6 , TIM_FLAG_Update);	
	}										   
	OSIntExit();         /* Tell uC/OS-II that we are leaving the ISR  */
}




/*******************************************************************************
* Function Name  : USB_LP_CAN_RX0_IRQHandler
* Description    : This function handles USB Low Priority or CAN RX0 interrupts 
*                  requests.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void USB_LP_CAN1_RX0_IRQHandler(void)
{		
}

/******************* (C) COPYRIGHT 2010 STMicroelectronics *****END OF FILE****/










