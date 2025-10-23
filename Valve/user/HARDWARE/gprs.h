#ifndef __GPRS_H
#define __GPRS_H	 


#include "sys.h"
#include "stm32f10x.h"


#include <stdio.h>


//LED¶Ë¿Ú¶¨Òå
#define led1 PBout(8)// PA8
#define led2 PBout(9)// PD2	
#define gpspower PAout(15)	//PA11
#define accheck PAout(1)	//PA1 Íâ²¿²ğ»ú±¨¾¯
#define PW_EMERG_OFF PBout(0)	//PA12
#define pwon PAout(8)	//PA12
//#define gpspower PAout(6)	//PA12
//#define cut_output PAout(12)	//PA12 
#define beeppin PBout(13)	//PA12
#define bat_pow PBout(14)	//PA12
#define Key_ioin PBout(15)	//PA12
#define DTR PCout(13)	//PA12


/*******************************************/
#define DTR PCout(13)	//

//³õÊ¼»¯Ö¸Áî
#define		AT_INIT_0		"AT\r\n"
#define		AT_INIT_1		"ATE1\r\n"//»ØÏÔ,´ò¿ª
#define		AT_INIT_2		"AT+CPIN?\r\n"
#define		AT_INIT_3		"AT+CSQ\r\n"
#define		AT_INIT_4		"AT+COPS?\r\n"//ÍøÂçÔËÓªÉÌ×¢²á²éÑ¯
#define		AT_INIT_5		"AT+CGATT?\r\n"//GPRS×¢²á²éÑ¯

/************************GPRSÍ¨Ñ¶Ö¸Áî********************************/
#define		AT_GPRS_0			"AT^SICS=0,conType,GPRS0\r\n"	// 
#define		AT_GPRS_1			"AT^SICS=0,apn,cmnet\r\n"
#define		AT_GPRS_2			"AT^SICS=0,inactTO,20\r\n"
#define		AT_GPRS_3			"AT+CGATT?\r\n"
#define		AT_GPRS_4			"AT^SISS=0,conId,0\r\n"
#define		AT_GPRS_5			"AT^SISS=0,srvType,socket\r\n"
//#define		AT_GPRS_6			"AT^SISS=0,address,\"socktcp://119.164.140.62:12345\"\r\n"//è°ƒè¯•ç”¨
#define		AT_GPRS_6			"AT^SISS=0,address,\"socktcp://"
#define		AT_GPRS_7			"AT^SISO=0\r\n"//´ò¿ªÁ´½Ó
#define		AT_GPRS_8			"AT^SISC=0\r\n"//¹Ø±ÕÁ´½Ó


//¶ÌĞÅ³õÊ¼»¯Ö¸Áî
#define		AT_TEXT_INIT_0		"AT+CPMS?\r\n"
#define		AT_TEXT_INIT_1		"AT+CMGF=1\r\n"//ÎÄ±¾Ä£Ê½
#define		AT_TEXT_INIT_2		"AT+CMGL=\"ALL\"\r\n"//ÁĞ³öÎ´¶Á¶ÌĞÅ£¬¿ÉÒÔ²»ÓÃ
#define		AT_TEXT_INIT_3		"AT+CNMI=2,1,0,0,0\r\n"//ĞÂ¶ÌĞÅÌáÊ¾
#define		AT_TEXT_INIT_4		"AT+CMGD=1,4\r\n"//É¾³ıËùÓĞ¶ÌĞÅ

//·¢ËÍ¶ÌĞÅÖ¸ÁîAT+CNMI=1,2,0,0,1
#define		AT_TEXT_SEND_1		"AT+CMGS=\"13002511265\"\r\n"//·¢ËÍºÅÂë
#define		AT_TEXT_SEND_2		"I Love You"//¶ÌĞÅÄÚÈİ
//½ÓÊÕ¶ÌĞÅ
#define		AT_TEXT_RECEIVE_1		"AT+CMGR=1\r\n"

#define    	AT_CFUN			"AT+CFUN=1,0\r\n" 	//AT+CFUN 	È«¹¦ÄÜÄ£Ê½
#define    	AT_ATE1			"ATE1\r\n"
#define   	AT_CLIP			"AT+CLIP=1\r\n"		//AT+CLIP=1  ÏÔÊ¾½á¹ûÂë	,0²»ÏÔÊ¾
#define  	AT_CLVL			"AT+CLVL=80\r\n"		//AT+CLVL=   ÑïÉùÆ÷ÒôÁ¿µÈ¼¶
#define    	AT_CMGF			"AT+CMGF=1\r\n"		//AT+CMGF=1	 ÅäÖÃ¶ÌÏûÏ¢Ä£Ê½ 1£ºÎÄ±¾Ä£Ê½
#define    	AT_CNMI			"AT+CNMI=2,1,0,0,0\r\n"		//ÉèÖÃ½«¶ÌĞÅ´æ´¢µ½sim¿¨
#define    	AT_CMEE			"AT+CMEE=1\r\n"		//Æô¶¯½á¹ûÂë
#define    	AT_QAUDCH		"AT+QAUDCH=0\r\n"	//Æô¶¯ÒôÆµÍ¨µÀ
#define    	AT_IPR			"AT+IPR=115200\r\n"	//²¨ÌØÂÊ
#define    	AT_SAVE			"AT&W\r\n"		//±£´æ²ÎÊı 
#define   	AT_QMIC			"AT+QMIC=0,15\r\n" //Âó¿Ë·çÔöÒæ¼¶±ğ  Ö÷Í¨µÀ  15¼¶ÔöÒæ
#define   	AT_ATL3			"ATL3\r\n"	//ÉèÖÃ¼àÌıÑïÉùÆ÷ÒôÁ¿  ¸ßÑïÉùÆ÷ÒôÁ¿
#define   	AT_ATM2			"ATM2\r\n"	//ÉèÖÃ¼àÌıÑïÉùÆ÷Ä£Ê½  2  µ±TAÕª»úÊ±£¬ÑïÉùÆ÷¿ªÆô
#define   	AT_IFC			"AT+IFC=0,0\r\n"	//ÉèÖÃTE-TAÁ÷¿Ø 0ÎŞÁ÷¿Ø Ó²¼şÁ÷¿Ø£¨Ä¬ÈÏ£©
#define  	AT_QSCLK		"AT+QSCLK=1\r\n" //½ûÓÃÂıÊ±ÖÓ
#define   	AT_QLOCC		"AT+QLOCC=10,10\r\n"
#define   	AT_CCLK			"AT+CCLK?\r\n"//²éÑ¯µ±Ç°MEÊ±¼ä
#define   	AT_CSQ			"AT+CSQ\r\n"//²éÑ¯ĞÅºÅÖÊÁ¿
#define   	AT_QAUDCH		"AT+QAUDCH=0\r\n"  //Éè¶¨À®°ÈÍ¨µÀ
#define   	AT_CLVL			"AT+CLVL=55\r\n" //Éè¶¨ÒôÁ¿ 
#define   	AT_CGSN			"AT+CGSN\r\n"//²éÑ¯IMEI
#define   	AT_CGMI			"AT+CGMI\r\n"//²éÑ¯²úÆ·ĞÅÏ¢
#define   	AT_CREG			"AT+CREG?\r\n"//1ÎªÒÑ¾­µ½ĞÅºÅ 2ÎªÕıÔÚÕÒ
#define		AT_QISDE		"AT+QISDE=0\r\n"//0,TCPIPÊı¾İ²»»ØÏÔ
#define		AT_ATA			"ATA\r\n"//Ó¦´ğºô½Ğ


//#define   	AT_QIOPEN		AT+QIOPEN="TCP","202.118.67.149","20000"\r\n"

#define   	AT_QIOPEN		"AT+QIOPEN=\"TCP\",\""//123.183.212.133\",\"8067\"\r\n"//TCPÁ¬½Ó
#define   	AT_QIOPEN_1		"AT+QIOPEN=\"TCP\",\""//123.183.212.210\",\"5000\"\r\n"//TCPÁ¬½Ó  "AT+QIOPEN=\"TCP\",\"202.118.67.149\",\"20000\"\r\n"//
//#define   	AT_QIOPEN		"AT+QIOPEN=\"TCP\",\""
#define   	AT_QISEND		"AT+QISEND\r"//·¢ËÍÊı¾İ
#define   	AT_QICLOSE		"AT+QICLOSE\r"//¹Ø±ÕTCP
#define   	AT_QIDEACT		"AT+QIDEACT\r"//¹Ø±ÕGPRS³¡¾°


/*****************GPRSÄ£¿é×´Ì¬***********************/
#define		GPRS_Status_NULL					0//³õÊ¼
#define   	GPRS_Status_ConneckOK				1//Á¬½Ó³É¹¦£¬Í¼Æ¬·şÎñÆ÷
#define		GPRS_Status_ImageHeaderOK			2//Í¼Æ¬µÚÒ»Ö¡ÕıÈ·
#define		GPRS_Status_ImageHeaderError		3//Í¼Æ¬µÚÒ»Ö¡´íÎó
#define		GPRS_Status_ImageResend				4//Í¼Æ¬ÖØ´«
#define		GPRS_Status_SendReady				5//»Ø¸´ÁË>£¬¿ÉÒÔ·¢ËÍÁË
#define		GPRS_Status_SendOK					6//»Ø¸´ÁËSendOK
#define		GPRS_Status_SendFail				7//»Ø¸´ÁËSEND FAIL
#define		GPRS_Status_LOAD					8//·şÎñÆ÷»Ø¸´ÁËLOAD
#define		GPRS_Status_RecSMS					9//ÊÕµ½ÁË¶ÌĞÅ
#define		GPRS_Status_ReadSMS					10//²é¿´¶ÌĞÅ
//#define		GPRS_Status_				0//
//#define		GPRS_Status_				0//


/*****************ÏĞÊ±ºÍÃ¦Ê±µÄÉÏ´«Ê±¼ä£¬µ¥Î»Ãë***********************/
#define		GPRS_Upload_Busy_Interval	1	
#define		GPRS_Upload_Free_Interval	30

/*****************ÅäÖÃĞÅÏ¢ÔÚ´®ĞĞFlashÖĞµÄµØÖ·***********************/
#define		Addr_Config						0
/*****************ModbusÆğÊ¼¼Ä´æÆ÷µØÖ·**********************/
#define		Register_Start_Addr		40001

void AT_Init(void);
void ATcommand(void);
void AT_TCP_Connect(void);
void TCP_Send_Image_Data(void);
void TCP_Send_GPS_Data(void);
u8 SMS_Config_Analysis(u8 *addr);
void SMS_Config_Read(void);
void SMS_Config_Write(void);

#define GPRS_Send_Start		0x20004C00 //16K = 0x5000
#define	Image_Size			680//Ã¿´Î·¢ËÍµÄÍ¼Æ¬´óĞ¡



extern  u8	IMEL[16];
extern 	u8	GPRS_Init_OK;
extern	u8	GPRS_Channel_Status[3];//ĞÅºÅÖÊÁ¿,×Ö·û´®
extern  u8	GPRS_Channel_Status_Number[12];//ĞÅºÅÖÊÁ¿²éÑ¯µÄÊÖ»úºÅÂë£¬²»Ò»¶¨ÊÇ¹ÜÀíÔ±£¬ËùÒÔĞèÒª±£´æ

extern  u8	Administrator[11];//¹ÜÀíÔ±ÊÖ»úºÅ

extern u16	config_info[100];//ÅäÖÃĞÅÏ¢

extern u16	Modbus_register[25];//Modbus¼Ä´æÆ÷Êı¾İÖµ
extern u16	Modbus_register_Pre[25];//Modbus¼Ä´æÆ÷Ö®Ç°Êı¾İÖµ£¬ÓÃÓÚ¶Ô±È¼Ä´æÆ÷×´Ì¬ÊÇ·ñÓĞ±ä»¯
extern u16	Alarm_array[30][3];//±¨¾¯Êı×é
extern u8		Alarm_num;//±¨¾¯ÊıÁ¿

extern	u8	Config_Number[12];//ÅäÖÃĞÅÏ¢
extern	u8	Config_IP1[16];
extern	u8	Config_Port1[7];
extern	u8	Config_IP2[16];
extern	u8	Config_Port2[7];
extern	u8	Config_Pic[3];

#endif










