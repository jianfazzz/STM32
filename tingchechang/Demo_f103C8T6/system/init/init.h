#ifndef __INIT_h__
#define __INIT_h__
#include "main.h"

#define RELAY_GPIO_PORT            	 	GPIOA																			
#define RELAY_GPIO_PIN                GPIO_PIN_15
#define RELAY_GPIO_CLK_ENABLE()       do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0) 

#define RELAY1_GPIO_PORT            	 GPIOB																	
#define RELAY1_GPIO_PIN                GPIO_PIN_8
#define RELAY1_GPIO_CLK_ENABLE()       do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0) 

#define RELAY2_GPIO_PORT            	 	GPIOA																		
#define RELAY2_GPIO_PIN                GPIO_PIN_15
#define RELAY2_GPIO_CLK_ENABLE()       do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0) 

#define RELAY3_GPIO_PORT            	 GPIOB																	
#define RELAY3_GPIO_PIN                GPIO_PIN_8
#define RELAY3_GPIO_CLK_ENABLE()       do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0) 

#define RELAY4_GPIO_PORT            	 GPIOB																		
#define RELAY4_GPIO_PIN                GPIO_PIN_7
#define RELAY4_GPIO_CLK_ENABLE()       do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0) 

#define RELAY5_GPIO_PORT            	 	GPIOA																		
#define RELAY5_GPIO_PIN                GPIO_PIN_15
#define RELAY5_GPIO_CLK_ENABLE()       do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0) 

#define RELAY6_GPIO_PORT            	 GPIOB																	
#define RELAY6_GPIO_PIN                GPIO_PIN_8
#define RELAY6_GPIO_CLK_ENABLE()       do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0) 

#define RELAY7_GPIO_PORT            	 GPIOB																		
#define RELAY7_GPIO_PIN                GPIO_PIN_7
#define RELAY7_GPIO_CLK_ENABLE()       do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0) 


#define BEEP_GPIO_PORT            	 GPIOA
#define BEEP_GPIO_PIN                GPIO_PIN_12
#define BEEP_GPIO_CLK_ENABLE()       do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0) 


#define RELAY(x)  	  do{ x ? \
												HAL_GPIO_WritePin(RELAY_GPIO_PORT, RELAY_GPIO_PIN, GPIO_PIN_SET) : \
												HAL_GPIO_WritePin(RELAY_GPIO_PORT, RELAY_GPIO_PIN, GPIO_PIN_RESET); \
												}while(0)  

#define RELAY1(x)  	  do{ x ? \
												HAL_GPIO_WritePin(RELAY1_GPIO_PORT, RELAY1_GPIO_PIN, GPIO_PIN_SET) : \
												HAL_GPIO_WritePin(RELAY1_GPIO_PORT, RELAY1_GPIO_PIN, GPIO_PIN_RESET); \
												}while(0)  
#define RELAY2(x)  	  do{ x ? \
												HAL_GPIO_WritePin(RELAY2_GPIO_PORT, RELAY2_GPIO_PIN, GPIO_PIN_SET) : \
												HAL_GPIO_WritePin(RELAY2_GPIO_PORT, RELAY2_GPIO_PIN, GPIO_PIN_RESET); \
												}while(0)  
#define RELAY3(x)  	  do{ x ? \
												HAL_GPIO_WritePin(RELAY3_GPIO_PORT, RELAY3_GPIO_PIN, GPIO_PIN_SET) : \
												HAL_GPIO_WritePin(RELAY3_GPIO_PORT, RELAY3_GPIO_PIN, GPIO_PIN_RESET); \
												}while(0)  										
#define RELAY4(x)  	  do{ x ? \
												HAL_GPIO_WritePin(RELAY4_GPIO_PORT, RELAY4_GPIO_PIN, GPIO_PIN_SET) : \
												HAL_GPIO_WritePin(RELAY4_GPIO_PORT, RELAY4_GPIO_PIN, GPIO_PIN_RESET); \
												}while(0) 
#define RELAY5(x)  	  do{ x ? \
												HAL_GPIO_WritePin(RELAY5_GPIO_PORT, RELAY5_GPIO_PIN, GPIO_PIN_SET) : \
												HAL_GPIO_WritePin(RELAY5_GPIO_PORT, RELAY5_GPIO_PIN, GPIO_PIN_RESET); \
												}while(0)  
#define RELAY6(x)  	  do{ x ? \
												HAL_GPIO_WritePin(RELAY6_GPIO_PORT, RELAY6_GPIO_PIN, GPIO_PIN_SET) : \
												HAL_GPIO_WritePin(RELAY6_GPIO_PORT, RELAY6_GPIO_PIN, GPIO_PIN_RESET); \
												}while(0)  												
#define RELAY7(x)  	  do{ x ? \
												HAL_GPIO_WritePin(RELAY7_GPIO_PORT, RELAY7_GPIO_PIN, GPIO_PIN_SET) : \
												HAL_GPIO_WritePin(RELAY7_GPIO_PORT, RELAY7_GPIO_PIN, GPIO_PIN_RESET); \
												}while(0)  									
#define BEEP(x)  	  do{ x ? \
												HAL_GPIO_WritePin(BEEP_GPIO_PORT, BEEP_GPIO_PIN, GPIO_PIN_SET) : \
												HAL_GPIO_WritePin(BEEP_GPIO_PORT, BEEP_GPIO_PIN, GPIO_PIN_RESET); \
												}while(0)  

void MX_Hard_Init(void);

uint8_t Key_Scan(void) ;
void GPIO_EXTI_Init(void);
void BEEP_DOING(void);
void GPIO_RELAY_Init(void);	
void BuzzerRingsNum(u8 num);
#endif





