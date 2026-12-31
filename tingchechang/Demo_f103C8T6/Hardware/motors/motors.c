#include "main.h"
#include "motors.h"

volatile uint16_t TIM2_FLAG = 0;
volatile uint8_t state = 0;

uint16_t count;
uint16_t PWM_Val = 5;
uint8_t action = 0; 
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
void DJ_Init(void)
{
		GPIO_InitTypeDef GPIO_InitStruct;
		IN0_GPIO_CLK_ENABLE();
		GPIO_InitStruct.Pin = IN0_GPIO_PIN;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_PULLUP;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
		HAL_GPIO_Init(IN0_GPIO_PORT, &GPIO_InitStruct);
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


void TIM2_harder_2(void)//定时器2中断服务程序，用于步进电机驱动 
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
			switch(index1/4)  //前进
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
			switch(index2/6) //后推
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




//void ControlFun(void)
//{
//	if(Distance < distanceMax || temperature > tempMax || hum > humMax)BuzzerRingsNum(1);
//	
//	switch(mode) {
//        case 0: // 超声波避障模式
//            if(Distance < distanceMax) {
//                run_mode = 3; // 右转避障
//            } else {
//                run_mode = 1; // 前进
//            }
//            break;
//            
//        case 1: // 红外循迹模式
//            if(!INFRARED_L && INFRARED_R) {
//                run_mode = 3; // 右转
//            } else if(INFRARED_L && !INFRARED_R) {
//                run_mode = 2; // 左转
//            } else if(!INFRARED_L && !INFRARED_R) {
//                run_mode = 1; // 前进
//            } else {
//                run_mode = 0; // 停止
//            }
//            break;
//            
//        case 2: // 蓝牙控制模式
//            // 蓝牙按键处理（简化版）
//            if(BlueToothFlag == 1) run_mode = 1; // 前进
//            else if(BlueToothFlag == 2) run_mode = 4; // 后退
//            else if(BlueToothFlag == 3) run_mode = 3; // 右转
//            else if(BlueToothFlag == 4) run_mode = 2; // 左转
//            else run_mode = 0; // 停止
//            break;
//				
//				case 3: // 红外遥控器
//				// 蓝牙按键处理（简化版）
//				if(InfRedFlag == 1) run_mode = 1; // 前进
//				else if(InfRedFlag == 2) run_mode = 4; // 后退
//				else if(InfRedFlag == 3) run_mode = 3; // 右转
//				else if(InfRedFlag == 4) run_mode = 2; // 左转
//				else run_mode = 0; // 停止
//				break;
//				
//    }
//	
//}

u16 PWM1_Val= 5;
u16 PWM2_Val= 55;
u16 PWM3_Val= 55; 
u16 PWM4_Val= 55;

//void PWM_Config()//PWM调节
//{
//		if(count > 200)//10ms一个周期   0--80--100
//			count = 0;
// switch(run_mode) {
//        case 0: // 停止
//            IN1(OFF); IN2(OFF); IN3(OFF); IN4(OFF);
//            break;
//        case 1: // 前进
//            IN1 = (count > PWM1_Val) ? (ON) : (OFF);
//            IN2(OFF);
//            IN3 = (count > PWM3_Val) ? (ON) : (OFF);
//            IN4(OFF);
//            break;
//        case 2: // 左转
//            IN1(OFF);
//            IN2 = (count > PWM2_Val) ? (ON) :(OFF);
//            IN3 = (count > PWM3_Val) ? (ON) :(OFF);
//            IN4(OFF);
//            break;
//        case 3: // 右转
//            IN1 = (count > PWM1_Val) ? (ON) :(OFF);
//            IN2(OFF);
//            IN3(OFF);
//            IN4 = (count > PWM4_Val) ? (ON) :(OFF);
//            break;
//    }
//}