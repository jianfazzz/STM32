#include "main.h"
#include "init.h"
//extern TCS3200_HandleTypeDef tcs;  // 声明外部变量
uint16_t speter_flag = 0;


//// TCS3200 OUT引脚中断服务函数
//void EXTI9_5_IRQHandler(void) 
//{
//    if (__HAL_GPIO_EXTI_GET_IT(TCS3200_OUT_PIN) != RESET) 
//    {	
//        speter_flag++;  // 溢出也没关系，32位无符号会自动回绕
//        __HAL_GPIO_EXTI_CLEAR_IT(TCS3200_OUT_PIN);
//    }
//}

///**
// * @brief       外部中断初始化程序
// * @param       无
// * @retval      无
// */
//// init.c
//void GPIO_EXTI_Init(void)
//{
//    GPIO_InitTypeDef GPIO_InitStruct = {0};
//    
//    // ? 使能 GPIOB 时钟
//    __HAL_RCC_GPIOB_CLK_ENABLE();
//    
//    // ? 配置 PB9 为外部中断模式
//    GPIO_InitStruct.Pin = TCS3200_OUT_PIN;  // GPIO_PIN_9
//    GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
//    GPIO_InitStruct.Pull = GPIO_PULLDOWN;   // ? 改为下拉！重要！
//    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
//    HAL_GPIO_Init(TCS3200_OUT_PORT, &GPIO_InitStruct);

//    // ? 设置中断优先级
//    HAL_NVIC_SetPriority(TCS3200_EXTI_IRQn, 1, 0);
//    HAL_NVIC_EnableIRQ(TCS3200_EXTI_IRQn);
//}


void GPIO_RELAY_Init(void)	
{	
		GPIO_InitTypeDef GPIO_InitStruct;
		FOOD_GPIO_CLK_ENABLE();
		GPIO_InitStruct.Pin = FOOD_GPIO_PIN;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_PULLUP;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
		HAL_GPIO_Init(FOOD_GPIO_PORT, &GPIO_InitStruct);
//	
//		RELAY1_GPIO_CLK_ENABLE();
//		GPIO_InitStruct.Pin = RELAY1_GPIO_PIN;
//		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
//		GPIO_InitStruct.Pull = GPIO_PULLUP;
//		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
//		HAL_GPIO_Init(RELAY1_GPIO_PORT, &GPIO_InitStruct);
//	
//		RELAY2_GPIO_CLK_ENABLE();
//		GPIO_InitStruct.Pin = RELAY2_GPIO_PIN;
//		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
//		GPIO_InitStruct.Pull = GPIO_PULLUP;
//		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
//		HAL_GPIO_Init(RELAY2_GPIO_PORT, &GPIO_InitStruct);
		
//		RELAY3_GPIO_CLK_ENABLE();
//		GPIO_InitStruct.Pin = RELAY3_GPIO_PIN;
//		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
//		GPIO_InitStruct.Pull = GPIO_PULLUP;
//		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
//		HAL_GPIO_Init(RELAY3_GPIO_PORT, &GPIO_InitStruct);
}	

void GPIO_BEEP_Init(void)	
{	
		GPIO_InitTypeDef GPIO_InitStruct;
		BEEP_GPIO_CLK_ENABLE();
		GPIO_InitStruct.Pin = BEEP_GPIO_PIN;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_PULLUP;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
		HAL_GPIO_Init(BEEP_GPIO_PORT, &GPIO_InitStruct);
}	

uint16_t count;
uint16_t PWM_Val = 0;
void PWM_Config(void)//PWM调节
{
	count++;
	if(count > 200)//20ms一个周期
		count = 0;
	if(count < PWM_Val)//调节占空比
		FOOD_Hi;//输出高电平
	else
		FOOD_Lo;//输出低电平
}


void BEEP_DOING(void)
{
	BEEP(Hi); //蜂鸣器响
	delay_ms(200);
	BEEP(Lo); 	
}	

//void BuzzerRingsNum(u8 num)//蜂鸣器函数
//{
//	  for(uint8_t i=0; i<num; i++)
//		{
//				BEEP(Hi);
//			  delay_ms(100);
//			 	BEEP(Lo);
//			  if(num!=1)
//				delay_ms(50);
//		}
//}


extern char display[16];//显示存储数组

void MX_Hard_Init(void)
{		
		HAL_Delay(50);
		KEY_Init();      //初始化选择，键盘扫描or单个按键	
	  memset(keyNum, 0, sizeof(keyNum));  // 清零按键数组	
		OLED_Init();
	  GPIO_BEEP_Init();	
		HCSR04_Init(&hcsr04_1);
    HCSR04_Init(&hcsr04_2);
    HCSR04_Init(&hcsr04_3);  
		GPIO_RELAY_Init();	
		OLED_CLS();
		


}	



