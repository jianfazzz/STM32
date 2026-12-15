#include "main.h"
#include "motors.h"

uint16_t count;
uint16_t PWM_Val = 5;
uint16_t TIM2_FLAG = 0; 
uint8_t action = 0; 
uint8_t state = 0; 
uint8_t state_old= 0; 
u8 index1 = 0;
u8 index2 = 0;
u8 index3 = 0;
u8 index4 = 0;	
u8 index5 = 0;
u8 index6 = 0;
MotorState_t MotorState = MOTOR_STOP;  // 默认停止

void MOTORS_FOOD_Init(void)
{
		GPIO_InitTypeDef GPIO_InitStruct;
		FOOD_GPIO_CLK_ENABLE();
		GPIO_InitStruct.Pin = FOOD_GPIO_PIN;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_PULLUP;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
		HAL_GPIO_Init(FOOD_GPIO_PORT, &GPIO_InitStruct);
}	

void MOTORS_STEP_Init(void)
{
		GPIO_InitTypeDef GPIO_InitStruct;
		FOOD_GPIO_CLK_ENABLE();
		GPIO_InitStruct.Pin = FOOD_GPIO_PIN;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_PULLUP;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
		HAL_GPIO_Init(FOOD_GPIO_PORT, &GPIO_InitStruct);
}	
void MOTORS_Init(void)
{
		GPIO_InitTypeDef GPIO_InitStruct;
		ST1_GPIO_CLK_ENABLE();
		GPIO_InitStruct.Pin = ST1_GPIO_PIN | ST2_GPIO_PIN | ST3_GPIO_PIN | ST4_GPIO_PIN;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_PULLUP;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
		HAL_GPIO_Init(ST1_GPIO_PORT, &GPIO_InitStruct);
}	



void PWM_Config()//PWM调节
{
	count++;
	if(count > 200)//20ms一个周期
		count = 0;
	if(count < PWM_Val)//调节占空比
		FOOD_Hi;//输出高电平
	else
		FOOD_Lo;//输出低电平
}



void TIM2_harder_1(void)//定时器2中断服务程序，用于步进电机驱动 
{ 
	if(state)
	{
		TIM2_FLAG++;
		
		if(state_old!=state)
		{
			TIM2_FLAG = 0;
			state_old = state;
		}
		
		if(TIM2_FLAG>60000)	TIM2_FLAG = 0;
	}	
		/* 步进电机1，用于控制上下 */
		if(state == 1)//状态1
		{
			switch(index1/4) 
			{
				case 0:Coil_A1; break; 
				case 1:Coil_B1;	break;  
				case 2:Coil_C1; break; 
				case 3:Coil_D1;	break; 
			}
			index1++; 
			if(index1 == 16){
				Coil_OFF;
				index1 = 0;	
			} 		
		}
		else if(state == 2)//状态2
		{
			switch(index2/6) 
			{
				case 0:Coil_D1; break; 
				case 1:Coil_C1;	break;  
				case 2:Coil_B1; break; 
				case 3:Coil_A1;	break; 
			}
			index2 ++; 
			if(index2 == 24) {
				Coil_OFF;
				index2 = 0;	
			} 
		}
		else if(state == 3)//状态3
		{
			switch(index3/5) 
			{
				case 0:Coil_A1; break; 
				case 1:Coil_B1;	break;  
				case 2:Coil_C1; break; 
				case 3:Coil_D1;	break; 
			}
			index3 ++; 
			if(index3 == 20) {
				Coil_OFF;
				index3 = 0;	
			} 	
		}
		else if(state == 4)//状态4
		{
			switch(index4/12) 
			{
				case 0:Coil_D1; break; 
				case 1:Coil_C1;	break;  
				case 2:Coil_B1; break; 
				case 3:Coil_A1;	break; 
			}
			index4 ++; 
			if(index4 == 48) {
				Coil_OFF;
				index4 = 0;	
			} 	
		}		
		
		else if(state == 5)//状态5
		{
			switch(index5/4) 
			{
				case 0:Coil_A1; break; 
				case 1:Coil_B1;	break;  
				case 2:Coil_C1; break; 
				case 3:Coil_D1;	break; 
			}
			index5 ++; 
			if(index5 == 12) {
				Coil_OFF;
				index5 = 0;	
			} 	
			
		}
		else if(state == 6)//状态4
		{
			switch(index6/12) 
			{
				case 0:Coil_D1; break; 
				case 1:Coil_C1;	break;  
				case 2:Coil_B1; break; 
				case 3:Coil_A1;	break; 
			}
			index6 ++; 
			if(index6 == 48) {
				Coil_OFF;
				index6 = 0;	
			} 	
		}	
}

