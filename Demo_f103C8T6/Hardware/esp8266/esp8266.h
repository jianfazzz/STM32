#ifndef _ESP8266_H_
#define _ESP8266_H_

#include "main.h"

#define REV_OK		0	//接收完成标志
#define REV_WAIT	1	//接收未完成标志

#define SEND_BUF_SIZE  256         //发送

#define	USART1_ESP      ON
#define	USART2_ESP      OFF








void ESP8266_Init(void);
void ESP8266_Clear(void);
void ESP8266_SendData(unsigned char *data, unsigned short len);
unsigned char *ESP8266_GetIPD(unsigned short timeOut);
void UsartSendReceiveData(void);
void UsartReceive(void);
u16 ReceiveData_(unsigned char *dataPtr,const char *name);
void ESP8266_Sendmessage(uint16_t value);

#endif
