
#ifndef  _USERFLASH_H_
#define  _USERFLASH_H_

//#include "stm32f10x.h"
#include "stm32f10x_conf.h"
#include <stdio.h>
						 
#define FLASH_START_ADDR 0x0805FF00 // Flash start address ，stm32f103zet6的flash从0x08000000到0x0807FFFF
#define FLASH_SIZE 0xD000 // 	  可改
#define FLASH_PAGE_SIZE 0x400 // 1K per page 
#define FLASH_WAIT_TIMEOUT 100000 


//Flash操作地址和离线信息操作
#define		Offline_Max			100//离线信息块最大数量
#define		Config1_Offset	0	//配置信息头存放的偏移地址,包括IP和Request_ID/Request_PWD
//#define		Config1_Length	46//35+11,11是管理员手机号
#define		Config1_Length	49//36+11+2,11是管理员手机号,2是忙时采样时间和闲时采样时间
#define		Config2_Offset	100//第一个离线数据包的地址
#define		Config2_Length	59//离线数据包长度


void Flash_Init(void);
void FlashClear(u32 Memory_Offset, u16 Transfer_Length);
void FlashWrite(u32 Memory_Offset, u16 *Writebuff, u16 Transfer_Length); 
void FlashRead(u32 Memory_Offset, u16 *Readbuff, u16 Transfer_Length);

#endif
