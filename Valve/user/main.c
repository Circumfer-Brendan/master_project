/************************************************************************************
************************************************************************************

************************************************************************************
************************************************************************************/
#include <stdio.h>
#include "includes.h"			  
#include "sys.h"				 
#include "UserFlash.h"			 
#include "usart.h"				
#include "gprs.h"
#include "Modbus_RTU.h"	
#include "flash.h"	 



OS_STK  TASK_START_STK[START_STK_SIZE];
OS_STK  TASK_TASK1_STK[SMALL_STK_SIZE];
OS_STK  TASK_TASK2_STK[SMALL_STK_SIZE];
OS_STK  TASK_TASK3_STK[LARGE_STK_SIZE];
OS_STK  TASK_TASK4_STK[SMALL_STK_SIZE];
OS_STK  TASK_TASK5_STK[LARGE_STK_SIZE];
OS_STK  TASK_TASK6_STK[SMALL_STK_SIZE];



void TaskStart(void *pdata);
void TaskTASK1(void *pdata);			//
void TaskTASK2(void *pdata);		    //
void TaskTASK3(void *pdata);			//
void TaskTASK4(void *pdata);
void TaskTASK5(void *pdata);
void TaskTASK6(void *pdata);

void GPRS_Data_Receive(void);
void GPRS_Connect_Request(void);
void GPRS_Data_Upload(void);
void GPRS_Save_Offline_Data(void);
void Calc_Offline_Data(void);
void Upload_Offline_Data(u8 count);//上传离线数据匿
void Send_Mail(u8 * str,	u8 num ,u8 *Phone_num);/*发送短信*/

/* Private functions ---------------------------------------------------------*/
extern  u8	GPRS_Status;

u8	operate_mode=0;
u16 operate_reg_addr;
u16	operate_reg_value;
u8	operate_offset;
u8	IP_Ports[25];
u32	Request_ID;//本设备连接服务器时的ID,24使
u16	Request_PWD;//本设备连接服务器时的密码
u16	Receive_Data_Count=0;//接收数据接收器，超过5次没有数据，则重吿
u8	Administrator[11];//管理员手机号


u8	GPRS_Data[80];
u8	GPRS_Data_length;
u8	Device_Status=0;//设备状态：0初始状态，1已经登陆成功＿离线，需要重新连掿
u8	Busy_Interval;//忙时采样，单使0ms
u8	Free_Interval;//闲时采样，单位min

u8	GPRS_Data_Receive_OK=0;//是否收到数据
u8	GRPS_Device_Operate=0;//如果丿，服务器正在对GPRS设备操作，暂停主动上叿
u16	GPRS_Deviec_Operate_Count=0;//计数器，与GRPS_Device_Operate


//u32	Offline_Data_Addr=Config2_Offset;//离线数据初始Flash地址
u32	Offline_Data_Addr=0;//离线数据初始Flash地址
u16	Offline_Data_Num=0;//离线数据条数
u8	gb_Offline_Data_IsUploading=0;//是否正在上发离线数据

u8	_Define_Offline = 20;//离线次数判断，超过该值，判定为离线
u8 	updata_time = GPRS_Upload_Free_Interval;//定时上传周期,默认为闲时间隔
u8	GPRS_Upload_Free_Or_Busy=0;//当前是闲时还是忙时，忙时是1，闲时是0

int main(void)
{
	OSInit();
	OSTaskCreate( TaskStart,	//task pointer
					(void *)0,	//parameter
					(OS_STK *)&TASK_START_STK[START_STK_SIZE-1],	//task stack top pointer
					START_TASK_Prio );	//task priority
	OSStart();
	return 0;
}



void TaskStart(void * pdata)
{
	int	i,key2_count=0;
	u8	flash_id;
	INT8U err;
	RCC_Configuration();
	NVIC_Configuration();
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable , ENABLE); 
	GPIO_Configuration();
	SPI_GPIO_Init();//外扩Flash
	flash_id=DeviceInformation_Read();
	
	Timer_Config();
	Flash_Init(); 
	Read_Config_IP();//读IP和端口号、Request_ID、Request_PWD
//	Request_ID=1;
//	Request_PWD=123;
	IIC_PCF8563_Init();
	
	LED1_OFF;
	LED2_OFF;
	LED3_OFF;

	RS485_Receive;
	
	
	GPRSSem=OSSemCreate(0);		//收到GPRS数据
	USART1Sem=OSSemCreate(0);	  //创建USART1信号釿
	USART2Sem=OSSemCreate(0);	  //创建USART2信号釿
	USART3Sem=OSSemCreate(0);
	UART4Sem=OSSemCreate(0);
	GPRS_Muxtex=OSMutexCreate(GPRS_Muxtex_Prio , &err);
	
	SysTick_Configuration(); 


	USART_Configuration(UART5, 19200, USART_WordLength_9b,USART_StopBits_1, USART_Parity_Even);//Modbbus RS485
	USART_Configuration(USART2, 115200, USART_WordLength_8b,USART_StopBits_1, USART_Parity_No);//Modbbus RS232
	USART_Configuration(USART3, 115200, USART_WordLength_8b,USART_StopBits_1, USART_Parity_No);//配置
	USART_Configuration(UART4, 115200, USART_WordLength_8b,USART_StopBits_1, USART_Parity_No);//GPRS模块
	USART_Configuration(USART1, 9600, USART_WordLength_8b,USART_StopBits_1, USART_Parity_No);//蓝牙	

/*
	while(1)//Debug
	{

		USART_Puts(USART3, "12345");	
		USART_Puts(USART2, "12345");
		OSTimeDlyHMSM(0, 0, 1, 300);
	}
*/

	/***************************************/
	OS_ENTER_CRITICAL();
	OSTaskCreate(TaskTASK1, (void * )0, (OS_STK *)&TASK_TASK1_STK[SMALL_STK_SIZE-1], TASK1_TASK_Prio);//任务1	  GPRS接收
	OSTaskCreate(TaskTASK2, (void * )0, (OS_STK *)&TASK_TASK2_STK[SMALL_STK_SIZE-1], TASK2_TASK_Prio);//任务2		Modbus发逿
	OSTaskCreate(TaskTASK3, (void * )0, (OS_STK *)&TASK_TASK3_STK[LARGE_STK_SIZE-1], TASK3_TASK_Prio);//任务3		GPRS数据发逿
	OSTaskCreate(TaskTASK4, (void * )0, (OS_STK *)&TASK_TASK4_STK[SMALL_STK_SIZE-1], TASK4_TASK_Prio);//任务4   GPRS数据处理
	OSTaskCreate(TaskTASK5, (void * )0, (OS_STK *)&TASK_TASK5_STK[LARGE_STK_SIZE-1], TASK5_TASK_Prio);//任务5		GPRS定时上传状态数捿
	OSTaskCreate(TaskTASK6, (void * )0, (OS_STK *)&TASK_TASK6_STK[SMALL_STK_SIZE-1], TASK6_TASK_Prio);//任务6		状态监测，是否发生报警

	OSStatInit();//统计任务初始匿STATISTICS INITIALIZATION

	OSTaskDel(OS_PRIO_SELF);
	OS_EXIT_CRITICAL();
}



//任务1	GPRS接收
void TaskTASK1(void *pdata)
{
	INT8U err;
	u16  i,j,k;
	u8	temp;
	u8	temp_1[10];
	u8 *temp_addr;	
	u8 s[5];
//	RS485_Send;
//	DelayMs(200);
	while(1)
	{
		OSSemPend(UART4Sem,0,&err);//接收到一帧数捿
		//打印报文
#ifdef	Debug_GPRS_RawData
		for(i=0;i<UART4_receive_num;i++)	
{
		USART_Putc(USART2, UART4_Receive[i]);	
}				
		USART_Puts(USART2, "\r\n");
#endif
		if(strstr(UART4_Receive,"+CGATT: 1") != NULL )//链接网络
		GPRS_Status = GPRS_Status_ConneckOK;
		else if(strstr(UART4_Receive,">") != NULL )
		{
			GPRS_Status = GPRS_Status_SendReady;	
		}
		else if(strstr(UART4_Receive,"+CSQ:") != NULL )	//查询信号质量
		{
			temp_addr = strstr(UART4_Receive,"+CSQ:");//
			temp_addr +=5;//
			GPRS_Channel_Status[0]=*temp_addr;
			temp_addr++;
			GPRS_Channel_Status[1]=*temp_addr;	
		}
		else if(strstr(UART4_Receive,"^SISR: 0, 1") != NULL)//接收到GPRS数据，启动查询
		{
			USART_Puts( UART4,"AT^SISR=0,100\r\n");//查询命令
		}
		else if(strstr(UART4_Receive,"^SISR: 0,") != NULL)//查询收到的GPRS数据
		{
			temp_addr = strstr(UART4_Receive+15,"\r\n");//打开了回显，所以偏移量加大
			temp_addr +=2;//
			i=0;
			while(!((*temp_addr==0x0D)&&(*(temp_addr+1)==0x0A)))
			{
				GPRS_Data[i]=*temp_addr;
				i++;		
				temp_addr++;
				if(i>=80)
					break;
			}	
			GPRS_Data_length=i;
			GPRS_Data_Receive_OK=1;
			//打印报文
#ifdef	Debug_GPRS_AnalyzeData	
			USART_Puts(USART2, "GPRS Data:");	
			for(i=0;i<GPRS_Data_length;i++)	
			{
					sprintf(s, "%4x", GPRS_Data[i]);
					USART_Puts(USART2, s);	
			}				
			USART_Puts(USART2, "\r\n");
#endif
		}
		else if(strstr(UART4_Receive,"+CMTI: \"SM\",") != NULL )//收到短信，启动查询 +CMTI: "SM",1
		{
			GPRS_Status = GPRS_Status_RecSMS;//+CMTI: "SM",1 
			temp_addr = strstr(UART4_Receive,"\"SM\",");
			temp = *(temp_addr+5);//
			USART_Puts( UART4,"AT+CMGR=");	//AT+CMGR=1	 查询命令
			USART_Putc( UART4,temp);
			USART_Puts( UART4,"\r\n");
		}
		else if(strstr(UART4_Receive,"+CMGR:") != NULL )//查询收到的短信内容，配合上一条使用
			{//设置格式   IP:202.118.75.160:10000,ID:2,PWD:9			
				GPRS_Status = GPRS_Status_ReadSMS;	
				//设置IP等
				if(strstr(UART4_Receive,"IP:") != NULL )
				{
						temp_addr = strstr(UART4_Receive,"IP:");
						temp_addr +=3;//
						memset(IP_Ports,0,25);
						i=0;
						while(*temp_addr!=',')	
						{
							*(IP_Ports+i)=*temp_addr;
							temp_addr++;
							i++;
						}	
						
						temp_addr = strstr(UART4_Receive,"ID:");
						temp_addr +=3;//
						memset(temp_1,0,10);
						i=0;
						while(*temp_addr!=',')	
						{
							*(temp_1+i)=*temp_addr;
							temp_addr++;
							i++;
						}	
						Request_ID=atoi(temp_1);
						memset(temp_1,0,10);
						i=0;
						temp_addr+=5;
						while(*temp_addr!=0x0D)	
						{
							*(temp_1+i)=*temp_addr;
							temp_addr++;
							i++;
						}	
						Request_PWD=atoi(temp_1);
						Write_Config_IP();

						USART_Puts( UART4,"AT+CMGD=");	//AT+CMGD=1	  删除短信
						USART_Putc( UART4,temp);//短信内容
						USART_Puts( UART4,"\r\n");
						OSTimeDlyHMSM(0, 0, 1, 300);
						SoftReset(); //需要重启重新生效	  				
				}	

				//查询信道指令
				if(strstr(UART4_Receive,"check") != NULL )
				{
/**************获取手机号码，因为发送check查询时可能不是管理员发送的，也需要查询*******************/
//报文格式是+CMGR: "REC UNREAD","13873110112",,"15/07/13,13:35:57+32"check	
					if(strstr(UART4_Receive,"UNREAD\",\"") != NULL )
					{
						temp_addr = strstr(UART4_Receive,"UNREAD\",\"");
						temp_addr +=9;//
						for(i=0;i<11;i++)//获取查询命令的手机号，不一定是管理员
						GPRS_Channel_Status_Number[i]=*(temp_addr+i);	
					}
					OSTimeDlyHMSM(0, 0, 0, 200);
					Send_Mail(GPRS_Channel_Status,	3,GPRS_Channel_Status_Number);//发送信道质量值给客户
					OSTimeDlyHMSM(0, 0, 0, 800);

					USART_Puts( UART4,"AT+CMGD=");	//AT+CMGD=1	  删除短信
					USART_Putc( UART4,temp);//短信内容
					USART_Puts( UART4,"\r\n");							
				}

				
				
		}
	}
}





/*任务2,Modbus发送采样任务  UART5*/
void TaskTASK2(void *pdata)
{
	u8 i=1;
	INT8U err;
	u16 new_value;
	u8 s[5];
	while(1)
	{
		RS485_Send;
		IIC_READ_TIME();
#ifdef	Debug_Show_Time
		USART_Puts(USART2, "CPU Time:   ");
		USART_Puts(USART2, "year: ");					
		sprintf(s, "%4x", timer.w_year);
		USART_Puts(USART2, s);
		USART_Puts(USART2, "  month: ");					
		sprintf(s, "%4x", timer.w_month);
		USART_Puts(USART2, s);
		USART_Puts(USART2, "  day: ");					
		sprintf(s, "%4x", timer.w_date);
		USART_Puts(USART2, s);
		USART_Puts(USART2, "  hour: ");				
		sprintf(s, "%4x", timer.hour);
		USART_Puts(USART2, s);
		USART_Puts(USART2, "  minute: ");					
		sprintf(s, "%4x", timer.min);
		USART_Puts(USART2, s);
		USART_Puts(USART2, "  second: ");					
		sprintf(s, "%4x", timer.sec);
		USART_Puts(USART2, s);;	
		USART_Puts(USART2, "\r\n");	
#endif
		DelayMs(200);
		if(operate_mode==0)//03码查询状怿
		{//地址0对应40001
			RTU_03_Ask( UART5, 0, 16,1);//RTU_03_Ask(USART_TypeDef* USARTx, u16 Starting_Address, u8 Reg_Num,u8 My_RTU_Address)
			DelayUs(800);//切换时间要足够
			RS485_Receive;
			OSTimeDlyHMSM(0, 0, 1, 0);	
			//RTU_03_Analyze(u8 My_RTU_Address,u8 *receive_array,u8 receive_num)	  			
			RTU_03_Analyze(1,UART5_Receive,UART5_receive_num);//接收解析
			/****************判断数据是否有变化，有变化说明进入了忙时，需要调整采样频率********************/
			GPRS_Upload_Free_Or_Busy=0;//默认为闲时
			for(i=0;i<16;i++)
			{
				if(Modbus_register_Pre[i] != Modbus_register[i])
				{
					GPRS_Upload_Free_Or_Busy=1;//状态跳变，则为忙时
				}
				Modbus_register_Pre[i] = Modbus_register[i];//更新记录
			}
			//打印报文
#ifdef	Debug_Modbus_PLC
			USART_Puts(USART2, "Receive From PLC:   ");
			for(i=0;i<UART5_receive_num;i++)
			{
			sprintf(s, "%4x", UART5_Receive[i]);
			USART_Puts(USART2, s);
			}	
			USART_Puts(USART2, "\r\n");	
#endif
		}
		else if(operate_mode==1)//06码操作状怿
		{
			//RTU_06_Set(USART_TypeDef* USARTx, u16 Register_Address, u16 Register_Value,u8 My_RTU_Address)
			new_value=0;
			if(operate_offset==16)//对整个寄存器操作
				new_value=operate_reg_value;
			else//对单个位操作
			{
//				if(operate_reg_value==1)
//				new_value=Modbus_register[operate_reg_addr-40001]|(1<<operate_offset);
//				else
//				new_value=Modbus_register[operate_reg_addr-40001]&(~(1<<operate_offset));	
				new_value=(1<<operate_offset);
			}	
			//关阀开阀时间较长，PLC是接受的脉冲信号，先写入0，然后新值，再写入0	
			RTU_06_Set( UART5, operate_reg_addr-40001, 0,1);
			DelayMs(50);
			RTU_06_Set( UART5, operate_reg_addr-40001, new_value,1);		
			OSTimeDlyHMSM(0, 0, 0, 500);  //延时 作为操作时间
			RTU_06_Set( UART5, operate_reg_addr-40001, 0,1);
			DelayMs(10);
			RS485_Receive;
			OSTimeDlyHMSM(0, 0, 1, 0);
			//打印报文	
#ifdef	Debug_Modbus_PLC			
			USART_Puts(USART2, "Receive From PLC:   ");
			for(i=0;i<UART5_receive_num;i++)
			{
				sprintf(s, "%4x", UART5_Receive[i]);
				USART_Puts(USART2, s);
			}	
			USART_Puts(USART2, "\r\n");
#endif

			//RTU_06_Receive(u8 My_RTU_Address,u8 *receive_array,u8 receive_num)
			RTU_06_Receive(1,UART5_Receive,UART5_receive_num);
			operate_mode=0;//操作完归雿
		}
	} 
}


/*任务3,GPRS数据连接，负责登陆管理和断线重连*/
void TaskTASK3(void *pdata)//
{
	INT8U err;
	u8	data_status;
	u16 i,j,k; 
	
	Calc_Offline_Data();//计算出已有的离线信息地址偏移釿
S0:
	OSTimeDlyHMSM(0, 0, 0, 500);
	PDout(0)=1;
	OSTimeDlyHMSM(0, 0, 0, 200);
	PDout(0)=0;//重启GPRS
	OSTimeDlyHMSM(0, 0, 0, 200);
	PDout(0)=1;
	OSTimeDlyHMSM(0, 0, 0, 500);
	i=0;
	AT_Init();//GPRS初始匿找到信号	
	LED1_ON;
	LED2_OFF;
	LED3_OFF;
	OSMutexPend(GPRS_Muxtex,0,&err);//互斥量，保证只有一个任务使用GPRS发送
	OSTimeDlyHMSM(0, 0, 0, 500);//延时，保证上一帧数据发送完成
	AT_TCP_Connect();//发起TCP链接
	OSMutexPost(GPRS_Muxtex);//互斥量，保证只有一个任务使用GPRS发送功胿
/*	(测试短信功能)
	Administrator[0]=1;
	Administrator[1]=3;
	Administrator[2]=0;
	Administrator[3]=0;
	Administrator[4]=2;
	Administrator[5]=5;
	Administrator[6]=1;
	Administrator[7]=1;
	Administrator[8]=2;
	Administrator[9]=6;
	Administrator[10]=5;
	Send_Mail("Hello",	5);
*/	
S1:
	
	Receive_Data_Count=0;//接收数据接收器，超过5次没有数据，则重吿
	Device_Status=0;//设备状态：0初始状态，1已经登陆成功＿离线，需要重新连掿
	
	OSMutexPend(GPRS_Muxtex,0,&err);//互斥量，保证只有一个任务使用GPRS发送功胿
	OSTimeDlyHMSM(0, 0, 0, 500);//延时，保证上一帧数据发送完成
	GPRS_Connect_Request();//登陆请求
	OSMutexPost(GPRS_Muxtex);//互斥量，保证只有一个任务使用GPRS发送功胿
	OSTimeDlyHMSM(0, 0, 5, 0);
	if(Device_Status==0)//未能登陆成功
	{
		OSTimeDlyHMSM(0, 0, 10, 0);
		i++;
		if(i>5)
		goto S0; //重启模块
		goto S1;
	}
	LED2_ON;
	LED3_ON;

/*	
	Calc_Offline_Data();//计算出已有的离线信息地址偏移釿
	gb_Offline_Data_IsUploading=1;
	i=0;
	while(i<Offline_Data_Num)
	{
		Upload_Offline_Data(i);//上传离线数据匿
		OSTimeDlyHMSM(0, 0, 2, 100);
		i++;
	}
	FlashClear(Config2_Offset, Config2_Length*Offline_Max);
	gb_Offline_Data_IsUploading=0;
	Offline_Data_Addr=Config2_Offset;
	Offline_Data_Num=0;
*/	
	while(1)
	{
			if(Receive_Data_Count>=_Define_Offline)
			{//接收数据接收器，超过_Define_Offline次没有数据，则重新发起连掿
				Receive_Data_Count=0;
				Device_Status=0;//设备状态：0初始状态，1已经登陆成功＿离线，需要重新连掿
				//goto S0;
				//直接重启
				SoftReset();
			}
			if(GPRS_Upload_Free_Or_Busy == 1)//状态跳变，为忙时	,忙时时间段默认为20秒钟
			{
				updata_time = GPRS_Upload_Busy_Interval;//定时上传周期
				OSTimeDlyHMSM(0, 0, 20, 200);//忙时时间段默认为20秒钟
				GPRS_Upload_Free_Or_Busy = 0;
				updata_time = GPRS_Upload_Free_Interval;//定时上传周期	
			}
			else//闲时
			{
				updata_time = GPRS_Upload_Free_Interval;//定时上传周期,默认为闲时间隔	
			}
			OSTimeDlyHMSM(0, 0, 0, 300);//时间要短，保证能够捕获到每一个闲时到忙时的跳变
			
	} 
}




/*任务4 GPRS数据接收处理*/
void TaskTASK4(void *pdata)
{
	INT8U err;
	u16  i,j,k;		
	OSTimeDlyHMSM(0, 0, 8, 0);	
	i=0;
	while(1)
	{
		OSTimeDlyHMSM(0, 0, 0, 20);	
//接收到一帧GPRS数据
		if(GPRS_Data_Receive_OK==1)//检测到忙闲时切换
		{	
			GRPS_Device_Operate=1;//如果是1，服务器正在对GPRS设备操作，暂停主动上传
			OSMutexPend(GPRS_Muxtex,0,&err);//互斥量，保证只有一个任务使用GPRS发送功胿
			OSTimeDlyHMSM(0, 0, 0, 500);//延时，保证上一帧数据发送完成
			GPRS_Data_Receive();
			OSMutexPost(GPRS_Muxtex);//互斥量，保证只有一个任务使用GPRS发送功胿
			GPRS_Data_Receive_OK=0;
		}
		if(GRPS_Device_Operate==1)//如果是1，服务器正在对GPRS设备操作，暂停主动上传
			GPRS_Deviec_Operate_Count++;
		else
			GPRS_Deviec_Operate_Count=0;
		if(GPRS_Deviec_Operate_Count>2)
		{
				GRPS_Device_Operate=0;
				GPRS_Deviec_Operate_Count=0;
		}
		


		if((USART3_count>2)&&(USART3_Receive[0]==0xFE))//配置串口有数据
		{
			OSTimeDlyHMSM(0, 0, 0, 300);//延时，接收所有数据
			for(i=0;i<25;i++)  //IP和端口
				IP_Ports[i]=USART3_Receive[1+i];
			//模块地址
			Request_ID=(((u32)USART3_Receive[26])<<24)+(((u32)USART3_Receive[27])<<16)+(((u32)USART3_Receive[28])<<8)+USART3_Receive[29];
			Request_PWD=(((u16)USART3_Receive[30])<<8)+USART3_Receive[31];
			Busy_Interval=USART3_Receive[32];
			Free_Interval=USART3_Receive[33];
			for(i=0;i<11;i++)
				Administrator[i]=USART3_Receive[34+i];
			Write_Config_IP();
			USART_Puts(USART3, "Send OK");	//发送响应
			OSTimeDlyHMSM(0, 0, 0, 200);
			SoftReset(); //需要重启重新生效	  		
		}

	}
}




/*GPRS定时上传状态数据*/	
void TaskTASK5(void *pdata)
{
	INT8U err;	
	u16	i;
	u16	crc,temp[60]={0};
	OSTimeDlyHMSM(0,0,15,20);
	while(1)
	{
//		while(GRPS_Device_Operate==1)//正在GPRS操作，需要暂停
//		OSTimeDlyHMSM(0,0,0,100);
		
		for(i=0;i<updata_time;i++)//采用此种方式，是为了能够实时响应采样周期的变化
		{
			OSTimeDlyHMSM(0,0,1,20);//上传周期
		}	   				
		
		while(gb_Offline_Data_IsUploading==1)//是否正在上发离线数据
		{
			OSTimeDlyHMSM(0,0,5,0);//
		}
		
//		if((Device_Status==1)&&(GRPS_Device_Operate==0))
		if(Device_Status==1)//状态正常
		{
			OSMutexPend(GPRS_Muxtex,0,&err);//互斥量，保证只有一个任务使用GPRS发送功胿
			OSTimeDlyHMSM(0, 0, 0, 500);//延时，保证上一帧数据发送完成
			GPRS_Data_Upload();
			OSMutexPost(GPRS_Muxtex);//互斥量，保证只有一个任务使用GPRS发送功胿
		}			
		else//存储离线信息
		{
			GPRS_Save_Offline_Data();
			OSTimeDlyHMSM(0,0,10,0);//离线存储间隔加长
		}
	}
}




/******************
定时任务，负责判断离线断线
*************************/
void TaskTASK6(void *pdata)
{
	INT8U err;
	u16  count_check_channel_status=0;//查询信道状态
	IWDG_Init(3,25*3); //独立看门狗，与分频数为3，重载值为25，溢出时间为50s 		
	while(1)
	{
		OSTimeDlyHMSM(0,0,8,20);
		count_check_channel_status++;
		if(count_check_channel_status>5)//查询信号质量
		{
			count_check_channel_status = 0;
			OSMutexPend(GPRS_Muxtex,0,&err);//互斥量，保证只有一个任务使用GPRS发送功胿
			OSTimeDlyHMSM(0, 0, 0, 500);//延时，保证上一帧数据发送完成	 			
			USART_Puts( UART4,AT_INIT_3);//查询信号质量
			OSTimeDlyHMSM(0, 0, 0, 900);	
			OSMutexPost(GPRS_Muxtex);//互斥量，保证只有一个任务使用GPRS发送功胿
		}
		IWDG_Feed();//喂狗，长时间不喂狗，说明死机，重启
		Receive_Data_Count++;//接收数据接收器，超过5次没有数据，则重新发起连掿
		if(Receive_Data_Count>=_Define_Offline)//离线判断
		{
			Receive_Data_Count=_Define_Offline;
		}
		while(gb_Offline_Data_IsUploading==1)//是否正在上发离线数据
		{
			OSTimeDlyHMSM(0,0,5,0);//
			IWDG_Feed();//喂狗，长时间不喂狗，说明死机，重启
		}
	}
}




/******************
0X01	登陆链接操作
0X02	心跳匿
0X03	主动上发单片机当前设备状怿
0X04	服务器查询单片机当前设备状怿
0X05	远程操作单片朿
0X06	主动上发离线通讯数据
0X07	服务器设置单片机
0X08	服务器设置管理员电话号码
0X09	服务器消息推逿
0X0A	设置单片机短信配置密码
*********************/
void GPRS_Data_Receive(void)
{
	INT8U err;
	u8 	temp[50]={0};
	u8	crc_1,crc_2;
	u8 	i;
	u16	crc;
	u16 temp_port;
	u8 s[6];
	crc=CRC16(GPRS_Data,GPRS_Data_length-2);
	crc_1=(crc>>8);
	crc_2=crc&0xFF;
	if((GPRS_Data[0]==0xFE)&&(crc_1==GPRS_Data[GPRS_Data_length-2])&&(crc_2==GPRS_Data[GPRS_Data_length-1]))//CRC校验正确
	{
		Receive_Data_Count=0;//接收数据接收器，超过5次没有数据，则重吿
		switch(GPRS_Data[5])
	{
		case 0X01://登陆链接操作			
			if(GPRS_Data[6]==1)//FE	0x09	00	00	02	01	01	CRCH	CRCL  ID和密码正确：允许链接
			{
				Device_Status=1;
			}
			else if(GPRS_Data[6]==0)//FE	0x09	00	00	02	01	02	CRCH	CRCL
			{
				Device_Status=0;//登陆失败
			}	
			break;
		
		case 0x02://心跳匿 下发数据为： FE 10 00 00 02 02 00 00 45 32 12 13 04 11CRC
			//单片机响应FE	0x08	00	00	02	02	CRCH	CRCL
//			GRPS_Device_Operate=1;//如果丿，服务器正在对GPRS设备操作，暂停主动上叿		
			GPRS_Deviec_Operate_Count=0;//计数器，用来判断暂停主动上发是否已经结束
			IIC_WRITE8563(GPRS_Data[13], GPRS_Data[12],GPRS_Data[11],GPRS_Data[10], GPRS_Data[9], GPRS_Data[8]);//BCD码
			temp[0]=0xFE;
			temp[1]=0x08;
			temp[2]=Request_ID>>16;
			temp[3]=Request_ID>>8;
			temp[4]=Request_ID;
			temp[5]=0x02;
			crc=CRC16(temp,6);
			temp[6]=crc>>8;
			temp[7]=crc&0xFF;			
			USART_Puts( UART4,"AT^SISW=0,8\r\n");
			OSTimeDlyHMSM(0, 0, 0, 200);
			for(i=0;i<8;i++)
			USART_Putc( UART4,temp[i]);
//打印报文
#ifdef	Debug_GPRS_Send	
			USART_Puts(USART2, "Send To GPRS Server:   ");
			for(i=0;i<8;i++)		
			{
				sprintf(s, "%4x", temp[i]);
				USART_Puts(USART2, s);
			}	
			USART_Puts(USART2, "\r\n");	
#endif
			break;
		
		case 0X03://主动上发单片机当前设备状怿
//服务器响庿
//FE	07	00	00	02	03	CRCH	CRCL
			break;
		
		case 0X04://	服务器查询单片机当前设备状怿
//服务器发逿
//FE	07	00	00	02	04	CRCH	CRCL
//			GRPS_Device_Operate=1;//如果丿，服务器正在对GPRS设备操作，暂停主动上叿
			GPRS_Deviec_Operate_Count=0;
			temp[0]=0xFE;
			temp[1]=0x3A;
			temp[2]=Request_ID>>16;
			temp[3]=Request_ID>>8;
			temp[4]=Request_ID;
			temp[5]=0x04;//功能砿
			for(i=0;i<22;i++)
			{
				temp[6+i*2]=Modbus_register[i]>>8;
				temp[7+i*2]=Modbus_register[i]&0xFF;
			}
			//秿刿旿旿朿广
			temp[50]=Decimal_To_BCD(timer.sec);
			temp[51]=Decimal_To_BCD(timer.min);
			temp[52]=Decimal_To_BCD(timer.hour); 
			temp[53]=Decimal_To_BCD(timer.w_date); 
			temp[54]=Decimal_To_BCD(timer.w_month);
			temp[55]=Decimal_To_BCD(timer.w_year);	 
			
			crc=CRC16(temp,56);
			temp[56]=crc>>8;
			temp[57]=crc&0xFF;
			USART_Puts( UART4,"AT^SISW=0,58\r\n");
			OSTimeDlyHMSM(0, 0, 0, 200);
			for(i=0;i<58;i++)
			USART_Putc( UART4,temp[i]);
//打印报文
#ifdef	Debug_GPRS_Send	
			USART_Puts(USART2, "Send To GPRS Server:   ");
			for(i=0;i<58;i++)		
			{
				sprintf(s, "%4x", temp[i]);
				USART_Puts(USART2, s);
			}	
			USART_Puts(USART2, "\r\n");	
#endif
			break;
			
		case 0x05://服务器操作单片机指令＿
//服务器发送
//FE	0x0c	00	00	02	05	寄存器地址髿使寄存器地址使使偏移量（当非位操作时，此处写16＿寄存器新值高8使寄存器新值低8使CRCH	CRCL	
//		GRPS_Device_Operate=1;//如果丿，服务器正在对GPRS设备操作，暂停主动上叿
			GPRS_Deviec_Operate_Count=0;
			operate_offset=GPRS_Data[8];
			operate_reg_value=((u16)GPRS_Data[9]<<8)+GPRS_Data[10];
			operate_reg_addr=((u16)GPRS_Data[6]<<8)+GPRS_Data[7];
			operate_mode=1;//06码操使
//单片机响应
//FE	07	00	00	02	05	CRCH	CRCL
			temp[0]=0xFE;
			temp[1]=0x08;
			temp[2]=Request_ID>>16;
			temp[3]=Request_ID>>8;
			temp[4]=Request_ID;
			temp[5]=0x05;//功能码
			crc=CRC16(temp,6);
			temp[6]=crc>>8;
			temp[7]=crc&0xFF;
			USART_Puts( UART4,"AT^SISW=0,8\r\n");
			OSTimeDlyHMSM(0, 0, 0, 200);
			for(i=0;i<8;i++)
			USART_Putc( UART4,temp[i]);	  			
//打印报文
#ifdef	Debug_GPRS_Send	
			USART_Puts(USART2, "Send To GPRS Server:   ");
			for(i=0;i<8;i++)		
			{
				sprintf(s, "%4x", temp[i]);
				USART_Puts(USART2, s);
			}	
			USART_Puts(USART2, "\r\n");	
#endif
			
		case 0x06://网络通讯恢复后，单片机上发离线时存储的数捿
//服务器响庿
//FE	07	00	00	02	06	CRCH	CRCL
			break;
	
		case 0x07://设置单片机
//单片机响应
//FE	0x01	00	00	02	07	CRCH	CRCL
			temp[0]=0xFE;
			temp[1]=0x08;
			temp[2]=Request_ID>>16;
			temp[3]=Request_ID>>8;
			temp[4]=Request_ID;
			temp[5]=0x07;//功能砿
			crc=CRC16(temp,6);
			temp[6]=crc>>8;
			temp[7]=crc&0xFF;
			USART_Puts( UART4,"AT^SISW=0,8\r\n");
			OSTimeDlyHMSM(0, 0, 0, 200);
			for(i=0;i<8;i++)
			USART_Putc( UART4,temp[i]);//发送响庿
//打印报文
#ifdef	Debug_GPRS_Send	
			USART_Puts(USART2, "Send To GPRS Server:   ");
			for(i=0;i<8;i++)		
			{
				sprintf(s, "%4x", temp[i]);
				USART_Puts(USART2, s);
			}	
			USART_Puts(USART2, "\r\n");	
#endif
		/***********解析**************/
		//IP:6-9，格式是202.118.75.160:10000
			for(i=0;i<25;i++)
			IP_Ports[i]=0;//清零
			sprintf(s, "%d", GPRS_Data[6]);  //左对齐
			strcpy (IP_Ports,s);
			strcpy (IP_Ports,".");
			sprintf(s, "%d", GPRS_Data[7]);
			strcpy (IP_Ports,s);
			strcpy (IP_Ports,".");
			sprintf(s, "%d", GPRS_Data[8]);
			strcpy (IP_Ports,s);
			strcpy (IP_Ports,".");
			sprintf(s, "%d", GPRS_Data[9]);
			strcpy (IP_Ports,s);
		//端口:11-12
			strcpy (IP_Ports,":");
			temp_port=((u16)GPRS_Data[10])*255+GPRS_Data[11];
			sprintf(s, "%d", temp_port);
			strcpy (IP_Ports,s);
		//新地址:13-15
			Request_ID=((u32)GPRS_Data[12])*65535+((u16)GPRS_Data[13])*255+GPRS_Data[14];
		//新登陆服务器密码:16-17
			Request_PWD=((u16)GPRS_Data[15])*255+GPRS_Data[16];
		//忙时采样间隔10ms:18
			Busy_Interval=GPRS_Data[17];
		//闲时采样间隔min＿9
			Free_Interval=GPRS_Data[19];
			Write_Config_IP();//写配罿
//打印报文
#ifdef	Debug_GPRS_SettingData
			USART_Puts(USART2, "Setting the CPU board:   ");
			USART_Puts(USART2, "\r\n");
			USART_Puts(USART2, "IP setting:   ");
			USART_Puts(USART2, IP_Ports);
			USART_Puts(USART2, "\r\n");
			USART_Puts(USART2, "New address:   ");
			sprintf(s, "%x", Request_ID);
			USART_Puts(USART2, s);
			USART_Puts(USART2, "\r\n");
			USART_Puts(USART2, "New code:   ");
			sprintf(s, "%x", Request_PWD);
			USART_Puts(USART2, s);
			USART_Puts(USART2, "\r\n");
			USART_Puts(USART2, "Busy Interval:   ");
			sprintf(s, "%x", Busy_Interval);
			USART_Puts(USART2, s);
			USART_Puts(USART2, "\r\n");
			USART_Puts(USART2, "Free Interval:   ");
			sprintf(s, "%x", Free_Interval);
			USART_Puts(USART2, s);
			USART_Puts(USART2, "\r\n");
			USART_Puts(USART2, "Restart now   ");
#endif			
			OSTimeDlyHMSM(0, 0, 1, 200);
			SoftReset();
			break;
		
		case 0x08:// 设置管理员电话号码
//单片机响庿
//FE	0x01	00	00	02	08	CRCH	CRCL
			temp[0]=0xFE;
			temp[1]=0x08;
			temp[2]=Request_ID>>16;
			temp[3]=Request_ID>>8;
			temp[4]=Request_ID;
			temp[5]=0x08;//功能砿
			crc=CRC16(temp,6);
			temp[6]=crc>>8;
			temp[7]=crc&0xFF;
			for(i=0;i<11;i++)
			Administrator[i]=GPRS_Data[6+i];
//打印报文
#ifdef	Debug_GPRS_MailData
			USART_Puts(USART2, "Setting Administrator Phone:   ");
			for(i=0;i<11;i++)
			{ 				
				USART_Putc(USART2, Administrator[i]);
			}	
			USART_Puts(USART2, "\r\n");
#endif			
			Write_Config_IP();
			USART_Puts( UART4,"AT^SISW=0,8\r\n");
			OSTimeDlyHMSM(0, 0, 0, 200);
			for(i=0;i<8;i++)
			USART_Putc( UART4,temp[i]);
//打印报文
#ifdef	Debug_GPRS_Send	
			USART_Puts(USART2, "Send To GPRS Server:   ");
			for(i=0;i<8;i++)		
			{
				sprintf(s, "%4x", temp[i]);
				USART_Puts(USART2, s);
			}	
			USART_Puts(USART2, "\r\n");	
#endif
			break;
		
		case 0x09:// 消息推送
//单片机响应
//FE	0x08	00	00	02	09	CRCH	CRCL
			temp[0]=0xFE;
			temp[1]=0x08;
			temp[2]=Request_ID>>16;
			temp[3]=Request_ID>>8;
			temp[4]=Request_ID;
			temp[5]=0x09;//功能码
			crc=CRC16(temp,6);
			temp[6]=crc>>8;
			temp[7]=crc&0xFF;
			USART_Puts( UART4,"AT^SISW=0,8\r\n");
			OSTimeDlyHMSM(0, 0, 0, 200);
			for(i=0;i<8;i++)
			USART_Putc( UART4,temp[i]);
//打印报文
#ifdef	Debug_GPRS_Send	
			USART_Puts(USART2, "Send To GPRS Server:   ");
			for(i=0;i<8;i++)		
			{
				sprintf(s, "%4x", temp[i]);
				USART_Puts(USART2, s);
			}	
			USART_Puts(USART2, "\r\n");	
#endif		
			OSTimeDlyHMSM(0, 0, 0, 200);
			Send_Mail(GPRS_Data+6,GPRS_Data[1]-8,Administrator);//推送短信(u8 * str,	u8 num)	 ,发送给管理员
			break;
		
		
		case 0x0A:// 更新单片机短信设置密砿
//单片机响庿
//FE	0x08	00	00	02	09	CRCH	CRCL
			temp[0]=0xFE;
			temp[1]=0x08;
			temp[2]=Request_ID>>16;
			temp[3]=Request_ID>>8;
			temp[4]=Request_ID;
			temp[5]=0x0A;//功能砿
			crc=CRC16(temp,6);
			temp[6]=crc>>8;
			temp[7]=crc&0xFF;
			USART_Puts( UART4,"AT^SISW=0,8\r\n");
			OSTimeDlyHMSM(0, 0, 0, 200);
			for(i=0;i<8;i++)
			USART_Putc( UART4,temp[i]);
//打印报文
#ifdef	Debug_GPRS_Send	
			USART_Puts(USART2, "Send To GPRS Server:   ");
			for(i=0;i<8;i++)		
			{
				sprintf(s, "%4x", temp[i]);
				USART_Puts(USART2, s);
			}	
			USART_Puts(USART2, "\r\n");	
#endif
			break;
			
		default:
			break;		
		}
	}//CRC校验正确	
}


/***************************
单片机发逿
FE	16	单片机地址笿整数使单片机地址笿整数使单片机地址笿整数使01	密码髿使密码使使CRCH	CRCL
****************************/
void GPRS_Connect_Request(void)
{  		
		u8 s[5];
		u8	i,temp[15]={0};
		u16	crc;
		temp[0]=0xFE;
		temp[1]=0x0A;
		temp[2]=Request_ID>>16;
		temp[3]=Request_ID>>8;
		temp[4]=Request_ID;
		temp[5]=0x01;//功能砿
		temp[6]=Request_PWD>>8;
		temp[7]=Request_PWD;
		crc=CRC16(temp,8);
		temp[8]=crc>>8;
		temp[9]=crc&0xFF;
		USART_Puts( UART4,"AT^SISW=0,10\r\n");
		OSTimeDlyHMSM(0, 0, 0, 200);
		for(i=0;i<10;i++)
		USART_Putc( UART4,temp[i]);
//打印报文
#ifdef	Debug_GPRS_Send	
	USART_Puts(USART2, "Send To GPRS Server:   ");
	for(i=0;i<10;i++)	
	{
		sprintf(s, "%4x", temp[i]);
		USART_Puts(USART2, s);
	}	
	USART_Puts(USART2, "\r\n");	
#endif
}	

/***************************
单片机主动上发当前设备状态：
单片机发逿
FE	0x2C	00	00	02	03	400001髿使400001使使…?400022髿使400022使使秿刿旿旿朿广CRCH	CRCL
****************************/
void GPRS_Data_Upload(void)
{
		u8 s[5];
		u8	i,temp[60]={0};
		u16	crc;
		temp[0]=0xFE;
		temp[1]=0x3A;
		temp[2]=Request_ID>>16;
		temp[3]=Request_ID>>8;
		temp[4]=Request_ID;
		temp[5]=0x03;//功能砿
		for(i=0;i<22;i++)//22个寄存器
		{
			temp[6+i*2]=Modbus_register[i]>>8;
			temp[7+i*2]=Modbus_register[i]&0xFF;
		}
		//时间
		temp[50]=Decimal_To_BCD(timer.sec);
		temp[51]=Decimal_To_BCD(timer.min);
		temp[52]=Decimal_To_BCD(timer.hour); 
		temp[53]=Decimal_To_BCD(timer.w_date); 
		temp[54]=Decimal_To_BCD(timer.w_month);
		temp[55]=Decimal_To_BCD(timer.w_year);	 
		
		crc=CRC16(temp,56);
		temp[56]=crc>>8;
		temp[57]=crc&0xFF;
		USART_Puts( UART4,"AT^SISW=0,58\r\n");
		OSTimeDlyHMSM(0, 0, 0, 200);
		for(i=0;i<58;i++)
		USART_Putc( UART4,temp[i]);
//打印报文
#ifdef	Debug_GPRS_Send	
	USART_Puts(USART2, "Send To GPRS Server:   ");
	for(i=0;i<58;i++)		
	{
		sprintf(s, "%4x", temp[i]);
		USART_Puts(USART2, s);
	}	
	USART_Puts(USART2, "\r\n");	
#endif
}	




/***************************
6、网络通讯恢复后，单片机上发离线时存储的数捿
单片机发逿
FE	0x2E	00	00	02	06	数据包号码高8使数据包号码低8使400001髿使400001使使…?400022髿使400022使使秿刿旿旿朿广CRCH	CRCL
****************************/
void GPRS_Save_Offline_Data(void)
{
		u16	crc;
		u8	temp[60]={0};
		u8	i;

		temp[0]=0xFE;
		temp[1]=0x3A+4;
		temp[2]=Request_ID>>16;
		temp[3]=Request_ID>>8;
		temp[4]=Request_ID;
		temp[5]=0x06;//功能砿
		for(i=0;i<22;i++)
		{
			temp[6+i*2]=Modbus_register[i]>>8;
			temp[7+i*2]=Modbus_register[i]&0xFF;
		}
		//秿刿旿旿朿广
		temp[50]=Decimal_To_BCD(timer.sec);
		temp[51]=Decimal_To_BCD(timer.min);
		temp[52]=Decimal_To_BCD(timer.hour); 
		temp[53]=Decimal_To_BCD(timer.w_date); 
		temp[54]=Decimal_To_BCD(timer.w_month);
		temp[55]=Decimal_To_BCD(timer.w_year);	 
		
		crc=CRC16(temp,56);
		temp[56]=crc>>8;
		temp[57]=crc&0xFF;
		temp[58]=0xFC;//离线信息没用发送出去的标志，发送出去后改为FA
		

//		FlashWrite(Offline_Data_Addr, temp, Config2_Length);
//从第2页开姿	
		DataToPage_ViaBuffer_WithErase_OneWay(2,2+Offline_Data_Addr/528,Offline_Data_Addr%528,temp,Config2_Length);
		Offline_Data_Addr+=Config2_Length;
		Offline_Data_Num++;
}	


//计算出已有的离线信息地址偏移釿
void Calc_Offline_Data(void)
{
		u16	i,j;
		u8	temp[60]={0};
		u32	temp_addr=0;
		i=j=0;
		while(i<Offline_Max)
		{
//			FlashRead(temp_addr, temp, Config2_Length);
			Continuous_Array_Read(2+temp_addr/528,temp_addr%528,temp,Config2_Length);
			if((temp[58]==0xFC)&&(temp[0]==0xFE))//离线信息没用发送出去的标志，发送出去后改为FA
			{
				i++;
				temp_addr+=2*Config2_Length;
			}
			else
				break;
		}
		Offline_Data_Addr=temp_addr;
		Offline_Data_Num=i;
}	


//上传离线数据匿
void Upload_Offline_Data(u8 count)
{
		u16	i,j;
		u8	temp[60]={0};
		INT8U err;
		u8	temp_send[60]={0};
//		u32	temp_addr=Config2_Offset+2*count*Config2_Length;
		u32	temp_addr=count*Config2_Length;
		i=j=0;

//		FlashRead(temp_addr, temp, Config2_Length);
		Continuous_Array_Read(2+temp_addr/528,temp_addr%528,temp,Config2_Length);
		for(j=0;j<6;j++)
			temp_send[j]=temp[j];
		temp_send[6]=Offline_Data_Num>>8;//总包敿
		temp_send[7]=Offline_Data_Num&0xFF;
		temp_send[8]=(count+1)>>8;//包序叿
		temp_send[9]=(count+1)&0xFF;
		for(j=6;j<58;j++)
			temp_send[j+4]=temp[j];
		OSMutexPend(GPRS_Muxtex,0,&err);//互斥量，保证只有一个任务使用GPRS发送功胿
		OSTimeDlyHMSM(0, 0, 0, 500);//延时，保证上一帧数据发送完成
		USART_Puts( UART4,"AT^SISW=0,62\r\n");
		OSTimeDlyHMSM(0, 0, 0, 200);
		for(i=0;i<62;i++)
			USART_Putc( UART4,temp_send[i]);
		OSMutexPost(GPRS_Muxtex);//互斥量，保证只有一个任务使用GPRS发送功胿
//		temp[58]=0xFA;//离线信息没用发送出去的标志，发送出去后改为FA		
////			FlashClear(temp_addr, Config2_Length);
//		FlashWrite(temp_addr, temp, Config2_Length);
		temp_addr+=2*Config2_Length;
		
}	





/*发送短信
因为服务器发送时，不管是汉字还是英文都是2个字节，需要对其中为0的数据清理掉
Phone_num是手机号，均为'0'-'9'
*/
void Send_Mail(u8 * str,	u8 num ,u8 *Phone_num)
{
	u16	i;
	INT8U err;
	u8 s[5];
	//AT+CMGS="13899999999" 发送号码，引号引起?
	USART_Puts( UART4,"AT+CMGS=\"");
	for(i=0;i<11;i++)
	USART_Putc( UART4,Phone_num[i]);//手机号
	USART_Puts( UART4,"\"\r\n");
	DelayMs(300);
	for(i=0;i<num;i++)
	{
		if(str[i] != 0)//不会0,则发送，否则过滤掉
		USART_Putc( UART4,str[i]);				 
	}  	
	USART_Putc( UART4,0x1A);//CTRL+Z

//打印报文
#ifdef	Debug_GPRS_MailData
		USART_Puts(USART2, "Send Mail:   ");
		for(i=0;i<11;i++)
		{						 
			USART_Putc(USART2, Phone_num[i]);
		}	
		USART_Puts(USART2, "Text Length:   ");
		sprintf(s, "%4x", num);
		USART_Puts(USART2, s);
		USART_Puts(USART2, "Text:   ");
		for(i=0;i<num;i++)
		{
			USART_Putc(USART2, str[i]);
		}	
		USART_Puts(USART2, "\r\n");	
#endif
}


















