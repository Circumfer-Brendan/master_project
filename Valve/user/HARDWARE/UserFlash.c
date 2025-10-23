#include "UserFlash.h"


void Flash_Init(void) 
 { 
 	FLASH_Unlock();
 } 
/*******************************************************************************
* Function Name  : FlashClear
* Description    : 擦写未用的Flash空间
* Input          : 	Memory_Offset：偏移地址，数据存储的起始地址，以字节为单位
					*Writebuff ：待写入数据
					Transfer_Length ：需要写入的数据长度(以字为单位)
* Output         : 无
* Return         : 无
* PS			 : 2010.8.3  整理，  注意：有擦写次数限制， 刘磊
*******************************************************************************/
void FlashClear(u32 Memory_Offset, u16 Transfer_Length) 
{
	u16	i;
	 for(i=0; i<2*Transfer_Length;i+=FLASH_PAGE_SIZE)
	 { 
		 if(FLASH_WaitForLastOperation(FLASH_WAIT_TIMEOUT)!=FLASH_TIMEOUT)
		 { 
			FLASH_ClearFlag(FLASH_FLAG_EOP|FLASH_FLAG_PGERR|FLASH_FLAG_WRPRTERR); 
		 } 
		 FLASH_ErasePage(FLASH_START_ADDR + Memory_Offset + i); 
	 } 
}

/*******************************************************************************
* Function Name  : FlashWrite 
* Description    : 写入未用的Flash空间
* Input          : 	Memory_Offset：偏移地址，数据存储的起始地址，以字节为单位
					*Writebuff ：待写入数据
					Transfer_Length ：需要写入的数据长度(以字为单位)
* Output         : 无
* Return         : 无
* PS			 : 2010.8.3  整理，  注意：有擦写次数限制， 刘磊
*******************************************************************************/

void FlashWrite(u32 Memory_Offset, u16 *Writebuff, u16 Transfer_Length)
{
	u16	i;
	 for(i=0;i<2*Transfer_Length;i+=2)
	 { 
		 if(FLASH_WaitForLastOperation(FLASH_WAIT_TIMEOUT)!=FLASH_TIMEOUT)
		 { 
			FLASH_ClearFlag(FLASH_FLAG_EOP|FLASH_FLAG_PGERR|FLASH_FLAG_WRPRTERR); 
		 } 
		 FLASH_ProgramHalfWord(FLASH_START_ADDR + Memory_Offset + i , Writebuff[i>>1]); 
	 } 
}

/*******************************************************************************
* Function Name  : FlashRead 
* Description    : 
* Input          : 	Memory_Offset：偏移地址，数据存储的起始地址，以字节为单位
					*Readbuff ：
					Transfer_Length ：需要的数据长度(以字为单位)
* Output         : 无
* Return         : 无
*******************************************************************************/
void FlashRead(u32 Memory_Offset, u16 *Readbuff, u16 Transfer_Length) 
 { 
	u16	i;
	for(i=0;i<2*Transfer_Length;i+=2)
	{ 
 	Readbuff[i>>1] = ((vu16*)(FLASH_START_ADDR + Memory_Offset))[i>>1]; 
	} 
 } 


