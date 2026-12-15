#ifndef __TCS3200_H__
#define __TCS3200_H__

#include "main.h"


#define TCS3200_OUT_PIN       GPIO_PIN_0
#define TCS3200_OUT_PORT      GPIOA
#define TCS3200_EXTI_IRQn     EXTI0_IRQn
#define TCS3200_INT_IRQHandler          EXTI0_IRQHandler

#define TCS3200_S0_PORT               GPIOA
#define TCS3200_S0_PIN                GPIO_PIN_1
#define TCS3200_S0_CLK_EN()       do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)             /* PA口时钟使能 */

#define TCS3200_S1_PORT               GPIOA
#define TCS3200_S1_PIN                GPIO_PIN_2
#define TCS3200_S1_CLK_EN()       do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)             /* PA口时钟使能 */

#define TCS3200_S2_PORT               GPIOA
#define TCS3200_S2_PIN                GPIO_PIN_3
#define TCS3200_S2_CLK_EN()       do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)             /* PA口时钟使能 */

#define TCS3200_S3_PORT               GPIOA
#define TCS3200_S3_PIN                GPIO_PIN_4
#define TCS3200_S3_CLK_EN()       do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)             /* PA口时钟使能 */

typedef struct {
    // 分频控制引脚
    GPIO_TypeDef* s0_port; uint16_t s0_pin;
    GPIO_TypeDef* s1_port; uint16_t s1_pin;
    // 滤波器选择引脚
    GPIO_TypeDef* s2_port; uint16_t s2_pin;
    GPIO_TypeDef* s3_port; uint16_t s3_pin;
    
    // 数据存储
    volatile uint32_t pulse_count;
    uint32_t white_r, white_g, white_b;
    uint8_t is_calibrated;
} TCS3200_HandleTypeDef;

// 初始化函数（必须在main中调用）
void TCS3200_Init(TCS3200_HandleTypeDef* htcs);

// 核心功能
uint32_t TCS3200_MeasureFrequency(TCS3200_HandleTypeDef* htcs, uint32_t timeout_ms);
uint8_t TCS3200_CalibrateWhite(TCS3200_HandleTypeDef* htcs);
void TCS3200_GetRGB(TCS3200_HandleTypeDef* htcs, uint32_t* r, uint32_t* g, uint32_t* b);


void Test_TCS3200(void);

#endif