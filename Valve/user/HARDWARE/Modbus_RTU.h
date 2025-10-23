#ifndef __Modbus_RTU_H
#define __Modbus_RTU_H

#include "sys.h"

void	RTU_03_Ask(USART_TypeDef* USARTx, u16 Starting_Address, u8 Reg_Num,u8 My_RTU_Address);
void  RTU_03_Analyze(u8 My_RTU_Address,u8 *receive_array,u8 receive_num);
void	RTU_06_Set(USART_TypeDef* USARTx, u16 Register_Address, u16 Register_Value,u8 My_RTU_Address);
void	RTU_06_Receive(u8 My_RTU_Address,u8 *receive_array,u8 receive_num);



#endif





