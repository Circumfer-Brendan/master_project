#include "gprs.h"

u8	IMEL[16]="863070017699751";
u8	GPRS_Status = 0;//当前GPRS模块的AT指令状态，0表示未链接，1表示已成功TCP/IP链接上了
u8	GPRS_Init_OK=0;//有没有找到信号，找到为1，没找到为0
u8	GPRS_Channel_Status[3];//信号质量,字符串
u8	GPRS_Channel_Status_Number[12]="13554900601";//信号质量查询的手机号码，不一定是管理员，所以需要保存

u16	config_info[100];//配置信息
u16	Modbus_register[25];//Modbus寄存器数据值
u16	Modbus_register_Pre[25];//Modbus寄存器之前数据值，用于对比寄存器状态是否有变化
//u16	Alarm_array[30][3];//报警数组
u8		Alarm_num;//报警数量


u8	Config_Number[12]="13554900601";//配置信息，默认号码,是管理员号码
u8	Config_IP1[16]={0};
u8	Config_Port1[7]={0};
u8	Config_IP2[16]={0};
u8	Config_Port2[7]={0};
u8	Config_Pic[3]="0";//默认320*240

//******************************************
//功能：M35模块初始化
//入口：无
//出口：无
void AT_Init(void)
{ 
	//GPRS信号初始化
	USART_Puts( UART4,AT_INIT_0);
	OSTimeDlyHMSM(0, 0, 0, 300);
	USART_Puts( UART4,AT_INIT_1);
	OSTimeDlyHMSM(0, 0, 0, 300);
	USART_Puts( UART4,AT_INIT_2);
	OSTimeDlyHMSM(0, 0, 0, 300);
	USART_Puts( UART4,AT_INIT_3);
	OSTimeDlyHMSM(0, 0, 0, 300);
	USART_Puts( UART4,AT_INIT_4);
	OSTimeDlyHMSM(0, 0, 0, 300);
	USART_Puts( UART4,AT_INIT_5);
	GPRS_Status=GPRS_Status_NULL;
	OSTimeDlyHMSM(0, 0, 0, 200);
	while(GPRS_Status!=GPRS_Status_ConneckOK)
	{
		OSTimeDlyHMSM(0, 0, 0, 200);
		USART_Puts( UART4,AT_INIT_5);
		OSTimeDlyHMSM(0, 0, 0, 200);
	}	
	//短信功能初始化
	USART_Puts( UART4,AT_TEXT_INIT_0);
	OSTimeDlyHMSM(0, 0, 0, 300);
	USART_Puts( UART4,AT_TEXT_INIT_1);
	OSTimeDlyHMSM(0, 0, 0, 400);
	USART_Puts( UART4,AT_TEXT_INIT_3);
	OSTimeDlyHMSM(0, 0, 0, 300);
	USART_Puts( UART4,AT_TEXT_INIT_4);
	OSTimeDlyHMSM(0, 0, 5, 300);
}


//发起TCP链接
void AT_TCP_Connect(void)
{
		USART_Puts( UART4,AT_GPRS_8);//先关闭链接
		OSTimeDlyHMSM(0, 0, 0, 300);
		USART_Puts( UART4,AT_GPRS_0);
		OSTimeDlyHMSM(0, 0, 0, 300);
		USART_Puts( UART4,AT_GPRS_1);
		OSTimeDlyHMSM(0, 0, 0, 300);

		USART_Puts( UART4,AT_GPRS_3);
		OSTimeDlyHMSM(0, 0, 0, 300);
		USART_Puts( UART4,AT_GPRS_4);
		OSTimeDlyHMSM(0, 0, 0, 300);
		USART_Puts( UART4,AT_GPRS_5);
		OSTimeDlyHMSM(0, 0, 0, 300);
		USART_Puts( UART4,AT_GPRS_6);//
		USART_Puts( UART4,IP_Ports);
		USART_Puts( UART4,"\"\r\n");
	
		OSTimeDlyHMSM(0, 0, 0, 300);
		USART_Puts( UART4,AT_GPRS_7);
		OSTimeDlyHMSM(0, 0, 8, 300);
}



void ATcommand(void)
{
	u16 i; 
	u8	temp[10]={0};
	
	
	
	
//	USART_Puts( UART4,"AT^SICS?\r\n");
//	OSTimeDlyHMSM(0, 0, 10, 300);
	
	for(i=0;i<1;i++)
	{
		
		
		
		USART_Puts( UART4,"AT^SISW=0,5\r\n");
		OSTimeDlyHMSM(0, 0, 0, 300);
		USART_Puts( UART4,"hello");
	} 
	
	


//		while(1)
//		{
//			USART_Puts( UART4,"AT+CMGR=1\r\n");
//			OSTimeDlyHMSM(0, 0, 8, 300);
//		}
		
//		GPRS_Status=GPRS_Status_NULL;
//		USART_Puts( UART4,AT_TEXT_4);	
//		OSTimeDlyHMSM(0, 0, 0, 200);
//		while(GPRS_Status!=GPRS_Status_SendReady)
//		{
//			OSTimeDlyHMSM(0, 0, 0, 200);
//			USART_Puts( UART4,AT_TEXT_4);
//			OSTimeDlyHMSM(0, 0, 0, 200);
//		}
//		
//		GPRS_Status=GPRS_Status_NULL;
//		USART_Puts( UART4,AT_TEXT_5);	
//		USART_Putc( UART4,0x1A);//CTRL+Z 发送数据结束 
//		OSTimeDlyHMSM(0, 0, 0, 300);
		
//		USART_Puts( UART4,AT_TEXT_6);	
//		OSTimeDlyHMSM(0, 0, 0, 300);

	
	
//	USART_Puts( UART4,AT_CLVL);
//	DelayMs(300);
//	OSTimeDlyHMSM(0, 0, 0, 300);

//	for(i=0;i<3;i++)
//	{
//		USART_Puts( UART4,"AT+CMGF=1\r\n");
//		OSTimeDlyHMSM(0, 0, 0, 300);
//	}  

//	USART_Puts( UART4,AT_CNMI);
//	OSTimeDlyHMSM(0, 0, 0, 300);


//	USART_Puts( UART4,AT_CMEE);
//	OSTimeDlyHMSM(0, 0, 0, 300);


//	USART_Puts( UART4,AT_QAUDCH);
//	OSTimeDlyHMSM(0, 0, 0, 300); 	

//	USART_Puts( UART4,AT_QSCLK);
//	OSTimeDlyHMSM(0, 0, 0, 300); 


//	USART_Puts( UART4,AT_ATL3);
//	OSTimeDlyHMSM(0, 0, 0, 300);


//	USART_Puts( UART4,AT_ATM2);
//	OSTimeDlyHMSM(0, 0, 0, 300);


//	USART_Puts( UART4,AT_IFC);
//	OSTimeDlyHMSM(0, 0, 0, 300);


//	USART_Puts( UART4,AT_QLOCC);
//	OSTimeDlyHMSM(0, 0, 0, 300);


//	USART_Puts( UART4,AT_QAUDCH);
//	OSTimeDlyHMSM(0, 0, 0, 300);  
//		

//	USART_Puts( UART4,AT_IPR);
//	OSTimeDlyHMSM(0, 0, 0, 300);


//	for(i=0;i<3;i++)
//	{
//		USART_Puts( UART4,AT_CLVL);//AT+CLVL=   扬声器音量等级
//		OSTimeDlyHMSM(0, 0, 0, 300); 		
//	}

//	for(i=0;i<3;i++)
//	{
//		USART_Puts( UART4,AT_CGSN);//查询IMEI
//		OSTimeDlyHMSM(0, 0, 0, 300); 		
//	}

//	for(i=0;i<3;i++)
//	{		
//		USART_Puts( UART4,"AT+QISDE=0\r\n");//0,TCPIP数据不回显
//		OSTimeDlyHMSM(0, 0, 0, 300);
//	}

//	for(i=0;i<3;i++)
//	{
//		USART_Puts( UART4,AT_QMIC);
//		OSTimeDlyHMSM(0, 0, 0, 300); 		
//	} 
//	 
//	i=0;
//	GPRS_Init_OK = 0;
//	while(i<Timeout_1)
//	{
//		USART_Puts( UART4,AT_CREG);
//		OSTimeDlyHMSM(0, 0, 0, 300);
////		if((UART4_Receive[12]=='C')&&(UART4_Receive[13]=='R')&&(UART4_Receive[14]=='E')&&(UART4_Receive[20]=='1'))//'1'为找到信号，'2'正在找
//		if(strstr(UART4_Receive,"+CREG: 0,1") != NULL )
//		break;
//		i++;
//	}
//	if(i!=Timeout_1) //找到了信号
//	GPRS_Init_OK = 1;

//	Camera_Power=1;//开机
//	OSTimeDlyHMSM(0,0,1,500);//延时1s，保证开机
//	Camera_Power=0;//脉冲开机,GPS是高电平开机

//	USART_Puts( UART4,AT_SAVE);
//	OSTimeDlyHMSM(0, 0, 0, 300);
/***********************以下为GPS发送的TCP/IP请求****************************/	
//	while(i<Timeout_2)
//	{
//		GPRS_Status = 0;//准备链接
//		USART_Puts( UART4,AT_QIOPEN);//TCP连接
//		OSTimeDlyHMSM(0, 0, 4, 0);	
//		if(GPRS_Status == 1)//已经链接上了
//		break;		
//	}	
//
//
//	USART_Puts( UART4,AT_QISEND);//请求发送
//   	while(i<Timeout_2)
//	{
//		OSTimeDlyHMSM(0, 0, 0, 50);	
//		if(strstr(UART4_Receive,">") != NULL )
//		break;	
//	}
//	memset(GPRS_Send,0,GPRS_Send_MAX);
//	memcpy(GPRS_Send,"##,imei:",strlen("##,imei:"));//发送登陆请求
//	strcat(GPRS_Send,IMEL);
//	strcat(GPRS_Send,",A;");  
//	USART_Puts( UART4,GPRS_Send); 
//	USART_Putc( UART4, 0x1A);//发送数据结束符
//	while(i<Timeout_1)
//	{
//		OSTimeDlyHMSM(0, 0, 0, 50);	
//		if(strstr(UART4_Receive,"SEND OK") != NULL )
//		break;	
//	}
//	OSTimeDlyHMSM(0, 0, 2, 0);	


/***********************以下为图片发送的TCP/IP请求****************************/		 
//	i=0;
//	while(i<Timeout_2)
//	{
//		GPRS_Status = 0;//准备链接
//		USART_Puts( UART4,AT_QIOPEN_1);//TCP连接
//		OSTimeDlyHMSM(0, 0, 4, 0);	
//		if(GPRS_Status == 1)//已经链接上了
//		break;		
//	} 
//
//
//
//S0:
//	USART_Puts( UART4,AT_QISEND);//请求发送
//	OSTimeDlyHMSM(0, 0, 0, 50);
//	USART_Puts( UART4,GPRS_Send); 
//	USART_Putc( UART4, 0x1A);//发送数据结束
//	i=0;
//	while(i<Timeout_1)
//	{
//		GPRS_Status = 0;
//		OSTimeDlyHMSM(0, 0, 0, 50);	
//		if(GPRS_Status == 2 )
//		break;
//		else if(GPRS_Status == 3 )
//		goto S0;	
//	}
//	
//		
//	
//	OSTimeDlyHMSM(0, 0, 0, 300);
//		
//	USART_Puts( UART4,AT_QISEND);
//	OSTimeDlyHMSM(0, 0, 0, 300);
//
//
//	memset(GPRS_Send,0,GPRS_Send_MAX);
//	memcpy(GPRS_Send,"imei:",strlen("imei:"));
//	strcat(GPRS_Send,IMEL);
//	strcat(GPRS_Send,",imei:000000000000000,ImageData,1, 0000FA01FFD8FFDB0084124578;");  
//	USART_Puts( UART4,GPRS_Send); 
//	USART_Putc( UART4, 0x1A);//发送数据结束符
//
//	OSTimeDlyHMSM(0, 0, 0, 300);
//		
//	USART_Puts( UART4,AT_QISEND);
//	OSTimeDlyHMSM(0, 0, 0, 300);
//
//
//	memset(GPRS_Send,0,GPRS_Send_MAX);
//	memcpy(GPRS_Send,"imei:",strlen("imei:"));
//	strcat(GPRS_Send,IMEL);
//	strcat(GPRS_Send,",imei:000000000000000,ImageData,2, 0000FA01FFD8FFDB0084124578;");  
//	USART_Puts( UART4,GPRS_Send); 
//	USART_Putc( UART4, 0x1A);//发送数据结束符
//
//	OSTimeDlyHMSM(0, 0, 0, 300);
//		
//	USART_Puts( UART4,AT_QISEND);
//	OSTimeDlyHMSM(0, 0, 0, 300);
//
//
//	memset(GPRS_Send,0,GPRS_Send_MAX);
//	memcpy(GPRS_Send,"imei:",strlen("imei:"));
//	strcat(GPRS_Send,IMEL);
//	strcat(GPRS_Send,",imei:000000000000000,ImageData,3, 0000FA01FFD8FFDB0084124578;");  
//	USART_Puts( UART4,GPRS_Send); 
//	USART_Putc( UART4, 0x1A);//发送数据结束符
}




/**********************
读配置信息，从Flash中读配置参数
全部为16位
0-3:IP地址
4-5:端口
6:PLC的Modbus从站地址
7:主动采样周期，单位s
8:主动上传周期，单位s
9:报警位数量
10:报警寄存器地址
11:寄存器偏移量
12:报警值，0报警还是1报警
...
*************************/
void SMS_Config_Read(void)
{
	u16 i,j;
	u16 temp[100];

	FlashRead(Addr_Config, temp, 100);
	for(i=0;i<100;i++)
	config_info[i]=temp[i];
}





/**********************
写配置信息，串行Flash中
*************************/
void SMS_Config_Write(void)
{
	u16 i,j;
	u16 temp[100];
	FlashClear(Addr_Config, 180);
	DelayMs(200); 

	for(i=0;i<100;i++)
	temp[i]=config_info[i];
	FlashWrite(Addr_Config, temp, 100);
}










