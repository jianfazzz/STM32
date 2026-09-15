#ifndef __HX711_H_
#define __HX711_H_
#include "main.h"


#define HX711_SCK_GPIO_PORT            	  GPIOA
#define HX711_SCK_GPIO_PIN                 GPIO_PIN_6
#define HX711_SCK_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOC_CLK_ENABLE(); }while(0)             /* PB口时钟使能 */

#define HX711_DI_GPIO_PORT               GPIOA
#define HX711_DI_GPIO_PIN                GPIO_PIN_5
#define HX711_DI_GPIO_CLK_ENABLE()       do{ __HAL_RCC_GPIOC_CLK_ENABLE(); }while(0)             /* PB口时钟使能 */


#define HX711_SCK(x)    do{ x ? \
												HAL_GPIO_WritePin(HX711_SCK_GPIO_PORT, HX711_SCK_GPIO_PIN, GPIO_PIN_SET) : \
												HAL_GPIO_WritePin(HX711_SCK_GPIO_PORT, HX711_SCK_GPIO_PIN, GPIO_PIN_RESET); \
												}while(0) 

#define HX711_DI    		HAL_GPIO_ReadPin(HX711_DI_GPIO_PORT, HX711_DI_GPIO_PIN) 

void HX711_Init(void);
int32_t HX711_Read(void);
int32_t HX711_Read_Average(uint8_t times);
float HX711_Get_Weight(uint8_t times);
void To_Zero(void);
void HX711_Calibration(float known_weight);												
void test_hx711(void);	
extern float weight;		
extern float HX711_SCALE;												
#endif
