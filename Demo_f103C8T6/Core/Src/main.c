/**
 ****************************************************************************************************
 * @file        main.c
 * @author      
 * @version     V1.0
 * @date        
 * @brief       公版程序组
 ****************************************************************************************************
 ****************************************************************************************************
 */
#include "main.h"

int main(void)
{

    HAL_Init();                                 /* 初始化HAL库 */
    SystemClock_Config(RCC_PLL_MUL9);        	  /* 设置时钟, 72Mhz */
    delay_init(72);                             /* 延时初始化 */
		HAL_Delay(10);
		MX_IIC_Init();
    Uart_Init();   

    MX_TIMx_Init();															/* 定时器初始化 */
		MX_Hard_Init();                             /* 所有外设初始化 */ 

#if(WDT_RUN)	  	
  IWDG_init(IWDG_PRESCALER_64, 625*6);//4S      /* 看门狗初始化 */
	IWDG_feed();                          				/* 喂狗 */  
#endif	
		char display_str[16];
    while (1)
    {
			Display();
			test_MPU6050_Tilt();
			CotorFun();		
#if(WDT_RUN)					
				IWDG_feed();														/* 喂狗 */ 
#endif				
    }
}


void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
