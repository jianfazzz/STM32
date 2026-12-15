#ifndef __DUSTLE_H__
#define __DUSTLE_H__
#include "main.h"

#define PM_GPIO_PORT            	 GPIOA																		
#define PM_GPIO_PIN                GPIO_PIN_0
#define PM_GPIO_CLK_ENABLE()       do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0) 


#define PM25_LED_Hi		HAL_GPIO_WritePin(PM_GPIO_PORT,PM_GPIO_PIN,GPIO_PIN_SET)
#define PM25_LED_LO		HAL_GPIO_WritePin(PM_GPIO_PORT,PM_GPIO_PIN,GPIO_PIN_RESET)

void PM_init(void);
float Get_dustlevel(void);
#endif





