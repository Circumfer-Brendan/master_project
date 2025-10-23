#include "sys.h"
#include "stdio.h"
#include "usart.h"

void USART_Putc(USART_TypeDef* USARTx, unsigned char c)
{
    USART_SendData(USARTx, c);
    while(USART_GetFlagStatus(USARTx, USART_FLAG_TXE) == RESET );
}

void USART_Puts(USART_TypeDef* USARTx, unsigned char * str)
{
    while(*str)
    {
        USART_SendData(USARTx, *str++);
        /* Loop until the end of transmission */
        while(USART_GetFlagStatus(USARTx, USART_FLAG_TXE) == RESET);
    }

}

