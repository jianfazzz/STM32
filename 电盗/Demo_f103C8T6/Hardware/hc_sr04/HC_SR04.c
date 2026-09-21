#include "main.h"
#include "HC_SR04.h"
extern TIM_HandleTypeDef htim2;
HCSR04_HardWareTypedef sr04_1;
uint16_t TIMER_UPDATA = 0;



#if(hc_SR04_1) 
void SR04_1_Hi(void)
{
	  HAL_GPIO_WritePin(SR04_Trig1_PORT,SR04_Trig1_PIN,GPIO_PIN_SET);
}

void SR04_1_Lo(void)
{
	  HAL_GPIO_WritePin(SR04_Trig1_PORT,SR04_Trig1_PIN,GPIO_PIN_RESET);
}

uint8_t SR04_1_In(void)
{
	  return HAL_GPIO_ReadPin(SR04_Echo1_PORT,SR04_Echo1_PIN);
}
#endif	

#if(hc_SR04_2) 
void SR04_2_Hi(void)
{
	  HAL_GPIO_WritePin(SR04_2_PORT,SR04_2_IN_PIN,GPIO_PIN_SET);
}

void SR04_2_Lo(void)
{
	  HAL_GPIO_WritePin(SR04_2_PORT,SR04_2_IN_PIN,GPIO_PIN_RESET);
}

uint8_t SR04_2_In(void)
{
	  return HAL_GPIO_ReadPin(SR04_2_PORT,SR04_2_IN_PIN);
}
#endif	


#if(hc_SR04_3) 
void SR04_3_Hi(void)
{
	  HAL_GPIO_WritePin(SR04_3_PORT,SR04_3_IN_PIN,GPIO_PIN_SET);
}

void SR04_3_Lo(void)
{
	  HAL_GPIO_WritePin(SR04_3_PORT,SR04_3_IN_PIN,GPIO_PIN_RESET);
}

uint8_t SR04_3_In(void)
{
	  return HAL_GPIO_ReadPin(SR04_3_PORT,SR04_3_IN_PIN);
}
#endif	

#if(hc_SR04_4) 
void SR04_4_Hi(void)
{
	  HAL_GPIO_WritePin(SR04_4_PORT,SR04_4_IN_PIN,GPIO_PIN_SET);
}

void SR04_4_Lo(void)
{
	  HAL_GPIO_WritePin(SR04_4_PORT,SR04_4_IN_PIN,GPIO_PIN_RESET);
}

uint8_t SR04_4_In(void)
{
	  return HAL_GPIO_ReadPin(SR04_4_PORT,SR04_4_IN_PIN);
}
#endif



void HC_SR04_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	
#if(hc_SR04_1) 
		
		SR04_Trig1_CLK_ENABLE(); 
		GPIO_InitStruct.Pin = SR04_Trig1_PIN;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_PULLUP;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
		HAL_GPIO_Init(SR04_Trig1_PORT, &GPIO_InitStruct);
	
		SR04_Echo1_CLK_ENABLE(); 
		GPIO_InitStruct.Pin = SR04_Echo1_PIN;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
		HAL_GPIO_Init(SR04_Trig1_PORT, &GPIO_InitStruct);
	
	  sr04_1.TrlgHi = SR04_1_Hi;
		sr04_1.TrlgLo = SR04_1_Lo;
	  sr04_1.EchoIn = SR04_1_In;
	
#endif	
	
#if(hc_SR04_2) 
		GPIO_InitTypeDef GPIO_InitStruct;
		SR04_Trig2_CLK_ENABLE(); 
		GPIO_InitStruct.Pin = SR04_2_PIN;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_PULLUP;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
		HAL_GPIO_Init(SR04_2_PORT, &GPIO_InitStruct);
		SR04_Echo2_CLK_ENABLE(); 
		GPIO_InitStruct.Pin = SR04_2_IN_PIN;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
		HAL_GPIO_Init(SR04_2_PORT, &GPIO_InitStruct);

	  sr04_2.TrlgHi = SR04_2_Hi;
		sr04_2.TrlgLo = SR04_2_Lo;
	  sr04_2.EchoIn = SR04_2_In;
#endif

#if(hc_SR04_3) 
		GPIO_InitTypeDef GPIO_InitStruct;
		SR04_Trig3_CLK_ENABLE();
		GPIO_InitStruct.Pin = SR04_3_PIN;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_PULLUP;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
		HAL_GPIO_Init(SR04_3_PORT, &GPIO_InitStruct);
		SR04_Echo3_CLK_ENABLE(); 
		GPIO_InitStruct.Pin = SR04_3_IN_PIN;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
		HAL_GPIO_Init(SR04_3_PORT, &GPIO_InitStruct);
		
	  sr04_3.TrlgHi = SR04_3_Hi;
		sr04_3.TrlgLo = SR04_3_Lo;
	  sr04_3.EchoIn = SR04_3_In;		
		
#endif


#if(hc_SR04_4) 
		GPIO_InitTypeDef GPIO_InitStruct;
		SR04_Trig4_CLK_ENABLE();
		GPIO_InitStruct.Pin = SR04_4_PIN;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_PULLUP;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
		HAL_GPIO_Init(SR04_4_PORT, &GPIO_InitStruct);
		SR04_Echo4_CLK_ENABLE(); 
		GPIO_InitStruct.Pin = SR04_4_IN_PIN;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
		HAL_GPIO_Init(SR04_4_PORT, &GPIO_InitStruct);
		
	  sr04_4.TrlgHi = SR04_4_Hi;
		sr04_4.TrlgLo = SR04_4_Lo;
	  sr04_4.EchoIn = SR04_4_In;			
#endif
	
}




//TIM2_Init(7199,0);    //以10KHz计数,定时100us，计算超声波距离
// 通用超声波测量函数
uint16_t SR04_GetDistance(HCSR04_HardWareTypedef module)
{
    uint32_t temp = 0;
    
    // 发送触发信号
		module.TrlgHi();
    delay_us(20);
    module.TrlgLo();
    
    // 等待回波信号变高
    while(module.EchoIn() == GPIO_PIN_RESET);
    
    // 重置定时器计数器
    __HAL_TIM_SET_COUNTER(&htim2, 0);
    TIMER_UPDATA = 0;
    
    // 等待回波信号变低
    while(module.EchoIn() == GPIO_PIN_SET);
    
    // 暂时关闭定时器保证数据正确性
    HAL_TIM_Base_Stop(&htim2);
    
    // 计算高电平时间(us)
    temp = (uint32_t)((__HAL_TIM_GET_COUNTER(&htim2) + (7200 * TIMER_UPDATA)) / 72 / 2);
    
    // 重新启动定时器
    HAL_TIM_Base_Start(&htim2);
    
    return (uint16_t)temp;
}


uint16_t Distance;
void test_hcsr04(void)
{
	 Distance = SR04_GetDistance(sr04_1);
//	 sprintf(display,":%d",Distance);
//	 OLED_ShowStr(32,4,(uint8_t *)display,2,0);
}	



