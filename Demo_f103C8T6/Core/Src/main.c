/**
 ****************************************************************************************************
 * @file        main.c
 * @author      
 * @version     V1.0
 * @date        
 * @brief       ¹«°æ³ÌÐò×é
 ****************************************************************************************************
 ****************************************************************************************************
 */
#include "main.h"
extern uint8_t temp,hum;
extern uint8_t data_index;
int main(void)
{

    HAL_Init();
    SystemClock_Config(RCC_PLL_MUL9);
    delay_init(72);
    MX_IIC_Init();    
	  Uart_Init();

    MX_ADC_Init();
    MX_SPIx_Init();
    MX_TIMx_Init();
    MX_Hard_Init(); 
		setn = 1;

		char display_str[16];
    while (1)
    {
			KeyScanHandle();
			if(setn < 6)
			{
				if(setn == 1)
				{
					Display();
					CotorFun();				
				}	
					DisplayTime();	
			}
			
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
