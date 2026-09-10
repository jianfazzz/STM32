#ifndef __HC05_H_
#define __HC05_H_
#include "sys.h"

#define REV_OK		0	//接收完成标志
#define REV_WAIT	1	//接收未完成标志


#if (ESP8266_UART == USART1_HC)
    #define HC05_BUF         			 U1Buffer
    #define HC05_RxCounter         UART1_Rx_cnt
    #define STM32_RXBUFF_SIZE   	 USART_REC_LEN
    #define HC05_SEND(data, len)   USART1_send((unsigned char *)data, len)
#elif (ESP8266_UART == USART2)
    #define ESP8266_BUF         U2Buffer
    #define ESP8266_CNT         UART2_Rx_cnt
    #define ESP8266_BUFF_SIZE   USART_REC_LEN
    #define ESP8266_SEND(data, len)  USART2_send((unsigned char *)data, len)
#else
    #error "Please define ESP8266_UART as USART1 or USART2!"
		#error "Please define ESP8266_UART as USART1 or USART2!"
#endif





void HC05_Init(void);
void HC056_Clear(void);
void UsartSendReceiveData(void);
_Bool HC05_WaitRecive(void);
u16 ReceiveData___(const char *name);
	
#endif
