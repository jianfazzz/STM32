#ifndef __MOTORS_H__
#define __MOTORS_H__
#include "main.h"


typedef enum {
    MOTOR_STOP,
    MOTOR_CW,    // 正转
    MOTOR_CCW    // 反转
} MotorState_t;

#define FOOD_GPIO_PORT            	  GPIOB
#define FOOD_GPIO_PIN                 GPIO_PIN_8
#define FOOD_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)             /* PB口时钟使能 */

#define FOOD_Hi		HAL_GPIO_WritePin(FOOD_GPIO_PORT,FOOD_GPIO_PIN,GPIO_PIN_SET)
#define FOOD_Lo		HAL_GPIO_WritePin(FOOD_GPIO_PORT,FOOD_GPIO_PIN,GPIO_PIN_RESET)


#define ST1_GPIO_PORT            	  	GPIOA
#define ST1_GPIO_PIN                 GPIO_PIN_1
#define ST1_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)             /* PB口时钟使能 */


#define ST2_GPIO_PORT            	  	GPIOA
#define ST2_GPIO_PIN                 GPIO_PIN_2
#define ST2_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)             /* PB口时钟使能 */


#define ST3_GPIO_PORT            	 	 GPIOA
#define ST3_GPIO_PIN                 GPIO_PIN_3
#define ST3_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)             /* PB口时钟使能 */


#define ST4_GPIO_PORT            	  	GPIOA
#define ST4_GPIO_PIN                 GPIO_PIN_4
#define ST4_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)             /* PB口时钟使能 */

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
#endif
extern uint16_t count;
extern uint16_t PWM_Val;
extern uint16_t TIM2_FLAG; 
extern uint8_t action; 
extern uint8_t state; 
extern uint8_t state_old; 
extern u8 index1;
extern u8 index2;
extern u8 index3;
extern u8 index4;	
extern u8 index5;
extern u8 index6;
void MOTORS_FOOD_Init(void);
void MOTORS_STEP_Init(void);
void MOTORS_Init(void);
void TIM2_harder(void);
void PWM_Config();//PWM调节




