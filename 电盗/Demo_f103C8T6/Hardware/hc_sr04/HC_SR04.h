#ifndef __HC_SR04_H__
#define __HC_SR04_H__	 
#include "main.h"

typedef struct
{
    uint8_t(*EchoIn)(void);
    void(*TrlgHi)(void);
    void(*TrlgLo)(void);


} HCSR04_HardWareTypedef;

extern HCSR04_HardWareTypedef sr04_1;

extern uint16_t TIMER_UPDATA;
#define  hc_SR04_1	  ON 

#define SR04_Trig1_PORT            	 			 	 GPIOA
#define SR04_Trig1_PIN                			 GPIO_PIN_5
#define SR04_Trig1_CLK_ENABLE()      	 			 do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)             /* 时钟使能 */

#define SR04_Echo1_PORT              				 GPIOA
#define SR04_Echo1_PIN               		 		GPIO_PIN_6
#define SR04_Echo1_CLK_ENABLE()       			do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)    

											
											
//#define SR04_Trig2_PORT            	 			 GPIOB
//#define SR04_Trig2_PIN                			 GPIO_PIN_3
//#define SR04_Trig2_CLK_ENABLE()      	 		 do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)             /* 时钟使能 */

//#define SR04_Echo2_PORT              			 GPIOB
//#define SR04_Echo2_PIN               			 GPIO_PIN_4
//#define SR04_Echo2_CLK_ENABLE()       		do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)               



//#define SR04_Trig3_PORT            	 			 GPIOB
//#define SR04_Trig3_PIN                			 GPIO_PIN_3
//#define SR04_Trig3_CLK_ENABLE()      	 		 do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)             /* 时钟使能 */

//#define SR04_Echo3_PORT              			 GPIOB
//#define SR04_Echo3_PIN               			 GPIO_PIN_4
//#define SR04_Echo3_CLK_ENABLE()       		do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)             


//#define SR04_Trig4_PORT            	 			 GPIOB
//#define SR04_Trig4_PIN                			 GPIO_PIN_3
//#define SR04_Trig4_CLK_ENABLE()      	 		 do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)             /* 时钟使能 */

//#define SR04_Echo4_PORT              			 GPIOB
//#define SR04_Echo4_PIN               			 GPIO_PIN_4
//#define SR04_Echo4_CLK_ENABLE()       		do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)   												
											
												
void HC_SR04_Init(void);
void test_hcsr04(void);
uint16_t SR04_GetDistance(HCSR04_HardWareTypedef module);
#endif
