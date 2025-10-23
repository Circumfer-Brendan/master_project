#include "sys.h"
#include "Modbus_RTU.h"				 
#include "gprs.h"


/*
Slave Address 01
Function 03
Starting Address Hi  
Starting Address Lo  
No. of Registers Hi 
No. of Registers Lo 
Error Check
*/
void	RTU_03_Ask(USART_TypeDef* USARTx, u16 Starting_Address, u8 Reg_Num,u8 My_RTU_Address)
{
	u8 i,send[10],send_num;
	u16 crc;
	u8 s[5];
	//地址、功能码、长度(不包含CRC)
	send[0]=My_RTU_Address;//采集器地址
	send[1]=3;
	send[2]=Starting_Address>>8;
	send[3]=Starting_Address&0xFF;	
	send[4]=0;
	send[5]=Reg_Num;
	crc=CRC16(send,6);
	send[6]=crc>>8;
	send[7]=crc&0xFF;
	send_num = 6;//不包含CRC校验码 
	
//打印报文
#ifdef	Debug_Modbus_PLC
	USART_Puts(USART2, "Send To PLC:   ");
	for(i=0;i<send_num+2;i++)		
	{
		sprintf(s, "%4x", send[i]);
		USART_Puts(USART2, s);
	}	
	USART_Puts(USART2, "\r\n");
#endif		 		
	
	//发送报文
	for(i=0;i<send_num+2;i++)		
		USART_Putc(USARTx, send[i]);
		//地址、功能码、长度、CRC
//	if((My_RTU_Address==receive_array[0])&&(receive_array[1]==3)&&(receive_array_num==8)&&
//	((u16)receive_array[6]<<8|(u16)receive_array[7])==CRC16(receive_array,6))  
//	return 1;	//接收数据无误
}

/**********
Slave Address 8
Function 03 
Byte Count 06 
Data Hi 02 
Data Lo 2B 
Data Hi 00  
Data Lo 00  
Data Hi 00  
Data Lo 63  
Error Check
***********/
void RTU_03_Analyze(u8 My_RTU_Address,u8 *receive_array,u8 receive_num)
{//03码接收解析
	u8	i,j,crc;
	u16	soe_addr;	
	u8	UART5_Send_num;
	if((My_RTU_Address==receive_array[0])&&(receive_array[1]==3)&&
	((u16)receive_array[receive_num-2]<<8|(u16)receive_array[receive_num-1])==CRC16(receive_array,receive_num-2))  
	{
		for(i=0;i<16;i++)
		Modbus_register[i]=(u16)receive_array[3+i*2]<<8|(u16)receive_array[4+i*2];
	}			
}




/*
Slave Address
Function
Register Address Hi
Register Address Lo
Preset Data Hi
Preset Data Lo
Error Check (LRC or CRC)
*/
void	RTU_06_Set(USART_TypeDef* USARTx, u16 Register_Address, u16 Register_Value,u8 My_RTU_Address)
{
	u8 i,send[10],send_num;
	u8 s[5];
	u16	crc;
	//地址、功能码、长度(不包含CRC)
	send[0]=My_RTU_Address;//采集器地址
	send[1]=6;	
	send[2]=Register_Address>>8;
	send[3]=Register_Address&0xFF;
	send[4]=Register_Value>>8;
	send[5]=Register_Value&0xFF;
	crc=CRC16(send,6);
	send[6]=crc>>8;
	send[7]=crc&0xFF;
	send_num = 6;//不包含CRC校验码 
	for(i=0;i<send_num+2;i++)		
		USART_Putc(USARTx, send[i]);	
	

	
	//打印报文
#ifdef	Debug_Modbus_PLC	
	USART_Puts(USART2, "Send To PLC:   ");
	for(i=0;i<send_num+2;i++)		
	{
		sprintf(s, "%4x", send[i]);
		USART_Puts(USART2, s);
	}	
	USART_Puts(USART2, "\r\n");	
#endif
}



/*
Slave Address
Function
Register Address Hi
Register Address Lo
Preset Data Hi
Preset Data Lo
Error Check (LRC or CRC)
*/
void	RTU_06_Receive(u8 My_RTU_Address,u8 *receive_array,u8 receive_num)
{
	u8	i,j,crc;
	u16	reg_addr=((u16)receive_array[2]<<8|(u16)receive_array[3]);
	u8	UART5_Send_num;
	if((My_RTU_Address==receive_array[0])&&(receive_array[1]==3)&&
	((u16)receive_array[receive_num-2]<<8|(u16)receive_array[receive_num-1])==CRC16(receive_array,receive_num-2))  
	{
		Modbus_register[reg_addr-Register_Start_Addr]=(u16)receive_array[4]<<8|(u16)receive_array[5];
	}			
}















