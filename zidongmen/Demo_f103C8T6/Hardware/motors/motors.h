#ifndef __MOTORS_H__
#define __MOTORS_H__
#include "main.h"


typedef enum {
    MOTOR_STOP,
    MOTOR_CW,    // 正转
    MOTOR_CCW    // 反转
} MotorState_t;

#define FOOD_GPIO_PORT            	  GPIOA
#define FOOD_GPIO_PIN                 GPIO_PIN_12
#define FOOD_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)             /* PB口时钟使能 */

#define FOOD_Hi		HAL_GPIO_WritePin(FOOD_GPIO_PORT,FOOD_GPIO_PIN,GPIO_PIN_SET)
#define FOOD_Lo		HAL_GPIO_WritePin(FOOD_GPIO_PORT,FOOD_GPIO_PIN,GPIO_PIN_RESET)


#define ST1_GPIO_PORT            	   GPIOB
#define ST1_GPIO_PIN                 GPIO_PIN_9
#define ST1_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)             /* PB口时钟使能 */


#define ST2_GPIO_PORT            	  	GPIOB
#define ST2_GPIO_PIN                 GPIO_PIN_8
#define ST2_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)             /* PB口时钟使能 */


#define ST3_GPIO_PORT            	 	 GPIOB
#define ST3_GPIO_PIN                 GPIO_PIN_7
#define ST3_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)             /* PB口时钟使能 */


#define ST4_GPIO_PORT            	  GPIOB
#define ST4_GPIO_PIN                 GPIO_PIN_6
#define ST4_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)             /* PB口时钟使能 */

// 步进电机线圈控制宏
#define Coil_A1 { \
    HAL_GPIO_WritePin(ST1_GPIO_PORT, ST1_GPIO_PIN, GPIO_PIN_SET); \
    HAL_GPIO_WritePin(ST2_GPIO_PORT, ST2_GPIO_PIN, GPIO_PIN_RESET); \
    HAL_GPIO_WritePin(ST3_GPIO_PORT, ST3_GPIO_PIN, GPIO_PIN_RESET); \
    HAL_GPIO_WritePin(ST4_GPIO_PORT, ST4_GPIO_PIN, GPIO_PIN_RESET); \
}
#define Coil_B1 { \
    HAL_GPIO_WritePin(ST1_GPIO_PORT, ST1_GPIO_PIN, GPIO_PIN_RESET); \
    HAL_GPIO_WritePin(ST2_GPIO_PORT, ST2_GPIO_PIN, GPIO_PIN_SET); \
    HAL_GPIO_WritePin(ST3_GPIO_PORT, ST3_GPIO_PIN, GPIO_PIN_RESET); \
    HAL_GPIO_WritePin(ST4_GPIO_PORT, ST4_GPIO_PIN, GPIO_PIN_RESET); \
}
#define Coil_C1 { \
    HAL_GPIO_WritePin(ST1_GPIO_PORT, ST1_GPIO_PIN, GPIO_PIN_RESET); \
    HAL_GPIO_WritePin(ST2_GPIO_PORT, ST2_GPIO_PIN, GPIO_PIN_RESET); \
    HAL_GPIO_WritePin(ST3_GPIO_PORT, ST3_GPIO_PIN, GPIO_PIN_SET); \
    HAL_GPIO_WritePin(ST4_GPIO_PORT, ST4_GPIO_PIN, GPIO_PIN_RESET); \
}
#define Coil_D1 { \
    HAL_GPIO_WritePin(ST1_GPIO_PORT, ST1_GPIO_PIN, GPIO_PIN_RESET); \
    HAL_GPIO_WritePin(ST2_GPIO_PORT, ST2_GPIO_PIN, GPIO_PIN_RESET); \
    HAL_GPIO_WritePin(ST3_GPIO_PORT, ST3_GPIO_PIN, GPIO_PIN_RESET); \
    HAL_GPIO_WritePin(ST4_GPIO_PORT, ST4_GPIO_PIN, GPIO_PIN_SET); \
}
#define Coil_OFF { \
    HAL_GPIO_WritePin(ST1_GPIO_PORT, ST1_GPIO_PIN, GPIO_PIN_RESET); \
    HAL_GPIO_WritePin(ST2_GPIO_PORT, ST2_GPIO_PIN, GPIO_PIN_RESET); \
    HAL_GPIO_WritePin(ST3_GPIO_PORT, ST3_GPIO_PIN, GPIO_PIN_RESET); \
    HAL_GPIO_WritePin(ST4_GPIO_PORT, ST4_GPIO_PIN, GPIO_PIN_RESET); \
}

#define IN0_GPIO_PORT            	   GPIOA
#define IN0_GPIO_PIN                 GPIO_PIN_11
#define IN0_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)             /* PB口时钟使能 */

#define IN1_GPIO_PORT            	   GPIOB
#define IN1_GPIO_PIN                 GPIO_PIN_13
#define IN1_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)             /* PB口时钟使能 */

#define IN2_GPIO_PORT            	   GPIOB
#define IN2_GPIO_PIN                 GPIO_PIN_13
#define IN2_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)             /* PB口时钟使能 */

#define IN3_GPIO_PORT            	   GPIOB
#define IN3_GPIO_PIN                 GPIO_PIN_13
#define IN3_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)             /* PB口时钟使能 */


#define IN0(x)  	  do{ x ? \
												HAL_GPIO_WritePin(IN0_GPIO_PORT, IN0_GPIO_PIN, GPIO_PIN_SET) : \
												HAL_GPIO_WritePin(IN0_GPIO_PORT, IN0_GPIO_PIN, GPIO_PIN_RESET); \
												}while(0)  

#define IN1(x)  	  do{ x ? \
												HAL_GPIO_WritePin(IN1_GPIO_PORT, IN1_GPIO_PIN, GPIO_PIN_SET) : \
												HAL_GPIO_WritePin(IN1_GPIO_PORT, IN1_GPIO_PIN, GPIO_PIN_RESET); \
												}while(0)  

#define IN2(x)  	  do{ x ? \
												HAL_GPIO_WritePin(IN2_GPIO_PORT, IN2_GPIO_PIN, GPIO_PIN_SET) : \
												HAL_GPIO_WritePin(IN2_GPIO_PORT, IN2_GPIO_PIN, GPIO_PIN_RESET); \
												}while(0)  

#define IN3(x)  	  do{ x ? \
												HAL_GPIO_WritePin(IN3_GPIO_PORT, IN3_GPIO_PIN, GPIO_PIN_SET) : \
												HAL_GPIO_WritePin(IN3_GPIO_PORT, IN3_GPIO_PIN, GPIO_PIN_RESET); \
												}while(0)  

void MOTORS_FOOD_Init(void);
void MOTORS_STEP_Init(void);
void MOTORS_Init(void);
void DJ_Init(void);
void TIM2_harder(void);
void PWM_Config();//PWM调节
void TIM2_harder_1(void);										
												
												
extern uint16_t count;
extern uint16_t PWM_Val;
extern volatile uint16_t TIM2_FLAG; 
extern uint8_t action; 
extern volatile uint8_t state; 
extern uint8_t state_old; 
extern u8 index1;
extern u8 index2;
extern u8 index3;
extern u8 index4;	
extern u8 index5;
extern u8 index6;
extern u16 PWM1_Val;
												

												
#endif