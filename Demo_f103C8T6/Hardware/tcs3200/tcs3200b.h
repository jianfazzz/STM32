#ifndef __TCS3200_H__
#define __TCS3200_H__

#include "main.h"

/* 硬件引脚配置 - 根据实际接线修改 */

#define TCS_PORT               GPIOA

#define TCS3200_OUT_PORT               GPIOA
#define TCS3200_OUT_PIN                GPIO_PIN_0
#define TCS3200_EXTI_CLK_EN()       		do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)             /* PA口时钟使能 */
#define TCS3200_EXTI_IRQn              EXTI0_IRQn



#define TCS3200_S0_PORT               GPIOA
#define TCS3200_S0_PIN                GPIO_PIN_1
#define TCS3200_S0_CLK_EN()       do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)             /* PA口时钟使能 */

#define TCS3200_S1_PORT               GPIOA
#define TCS3200_S1_PIN                GPIO_PIN_2
#define TCS3200_S1_CLK_EN()       do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)             /* PA口时钟使能 */

#define TCS3200_S2_PORT               GPIOB
#define TCS3200_S2_PIN                GPIO_PIN_5
#define TCS3200_S2_CLK_EN()       do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)             /* PA口时钟使能 */

#define TCS3200_S3_PORT               GPIOB
#define TCS3200_S3_PIN                GPIO_PIN_6
#define TCS3200_S3_CLK_EN()       do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)             /* PA口时钟使能 */

typedef enum {
    COLOR_UNKNOWN = 0,
    COLOR_WHITE,
    COLOR_RED,
    COLOR_ORANGE,
    COLOR_YELLOW,
    COLOR_GREEN,
    COLOR_CYAN,
    COLOR_BLUE,
    COLOR_PURPLE,
    COLOR_PINK,
    COLOR_BLACK
} ColorType;

typedef struct {
    uint32_t white_r, white_g, white_b;
    uint8_t is_calibrated;
		uint16_t pulse_count;
} TCS3200_HandleTypeDef;

// 初始化函数
void TCS3200_Init(TCS3200_HandleTypeDef* htcs);

// 校准函数（仅需白色）
uint8_t TCS3200_CalibrateWhite(TCS3200_HandleTypeDef* htcs);

// 颜色检测函数
ColorType TCS3200_DetectColor(TCS3200_HandleTypeDef* htcs);

// 辅助函数
uint8_t TCS3200_IsCalibrated(TCS3200_HandleTypeDef* htcs);
const char* TCS3200_GetColorName(ColorType color);

#endif
void testtc3200(void);
void SetChanneR(void); 
void SetChanneG(void); 
void SetChanneB(void); 


