#ifndef __ESP32_H__
#define __ESP32_H__
#include "main.h"


#define ESP32_UART1 OFF
#define ESP32_UART2 ON
void ESP32_Get_URL_DirectMode(void); 
const char* ESP32_Get_URL(void); 
void ESP32_Clear_BUF(void);
void Extract_IP_For_LCD(void);
extern uint8_t len_num3,len_num1,len_num2;
extern uint8_t len_num4;
extern uint16_t num1,num2,num3,num4;
extern volatile char g_display_ip[16];
#endif





