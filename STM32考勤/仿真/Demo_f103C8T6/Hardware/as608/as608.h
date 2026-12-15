#ifndef __AS608_H_
#define __AS608_H_

#include "main.h"


#if (AS608_UART == USART3_AS)
    #define AS608_BUF       			  U3Buffer
    #define AS608_CNT        			  UART3_Rx_cnt
    #define AS608_BUFF_SIZE   			USART_REC_LEN
    #define AS608_SEND(data, len)   USART3_send((unsigned char *)data, len)
#elif (AS608_UART == USART2_AIR)
    #define AS608_BUF         			U2Buffer
    #define AS608_CNT        			  UART2_Rx_cnt
    #define AS608_BUFF_SIZE  			  USART_REC_LEN
    #define AS608_SEND(data, len)   USART2_send((unsigned char *)data, len)
#else
    #error "Please define AIR780_UART as USART1 or USART2!"
		#error "Please define AIR780_UART as USART1 or USART2!"
#endif



#define AS608_GPIO_PORT            	   GPIOB
#define AS608_GPIO_PIN                 GPIO_PIN_1
#define AS608_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)             /* PB口时钟使能 */



#define PS_Sta   HAL_GPIO_ReadPin(AS608_GPIO_PORT,AS608_GPIO_PIN) //指纹模块感应引脚

void GPIO_Sta_Init(void);
unsigned char FINGERPRINT_Cmd_Delete_All_Model(void);
unsigned short AS608_Find_Fingerprint(void);
unsigned short AS608_Add_Fingerprint(unsigned short ID);
void FINGERPRINT_Cmd_Delete_Model(unsigned short uiID_temp);
void finger_ctrl(void);
uint8_t GetNextAvailableID(void); 
extern uint16_t user_id;					//用户指纹ID
extern uint8_t daka ;
extern uint16_t current_fingerprint_id;
#endif

