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
extern uint8_t temp,hum;
extern uint8_t data_index;
int main(void)
{

      // 1. 系统核心（必须最先）
    HAL_Init();
    SystemClock_Config(RCC_PLL_MUL9);
    delay_init(72);

    // 2. 立刻初始化 IIC + OLED（屏幕要最快速度亮）
    MX_IIC_Init();
    HAL_Delay(20);  // 给OLED上电稳定

    OLED_Init();
    OLED_CLS(); 
    Uart_Init();
    MX_ADC_Init();
    MX_SPIx_Init();
    MX_TIMx_Init();
    MX_Hard_Init(); 
		setn = 1;
		OLED_CLS();

#if(WDT_RUN)	  	
  IWDG_init(IWDG_PRESCALER_64, 625*6);//4S      /* 看门狗初始化 */
	IWDG_feed();                          				/* 喂狗 */  
#endif	
		char display_str[16];
    while (1)
    {
			KeyScanHandle();

				if(setn == 1)
				{
					Display();
					CotorFun();	
					
				}	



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
