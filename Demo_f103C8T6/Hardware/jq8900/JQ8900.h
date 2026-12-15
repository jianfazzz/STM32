#ifndef __JQ8900_H
#define __JQ8900_H 
#include "main.h"

#define JQ8900_RCC_CLK_ENABLE()         __HAL_RCC_GPIOA_CLK_ENABLE()
#define JQ8900_GPIO_PIN                	GPIO_PIN_11
#define JQ8900_GPIO_PORT                GPIOA

#define JQ8900_DQ_OUT(x)    do{ x ? \
															HAL_GPIO_WritePin(JQ8900_GPIO_PORT, JQ8900_GPIO_PIN, GPIO_PIN_SET) : \
															HAL_GPIO_WritePin(JQ8900_GPIO_PORT, JQ8900_GPIO_PIN, GPIO_PIN_RESET); \
															}while(0) 


/* 音频曲目编号（需与模块内文件一致） */
#define TRACK_0        1    // "零"
#define TRACK_1        2    // "一"
#define TRACK_2        3    // "二"
#define TRACK_2x       16   // "两" (新增，用于千位/百位)
#define TRACK_3        4    // "三"
#define TRACK_4        5    // "四"
#define TRACK_5        6    // "五"
#define TRACK_6        7    // "六"
#define TRACK_7        8    // "七"
#define TRACK_8        9    // "八"
#define TRACK_9        10   // "九"
#define TRACK_TEN      11   // "十"
#define TRACK_HUNDRED  12   // "百"
#define TRACK_THOUSAND 13   // "千"
#define TRACK_DOT      15   // "点"

/* 函数声明 */
void JQ8900_Init(void);
void JQ8900PlayTrackNum(uint8_t data);
void JQ8900PlayStop(void);
void JQ8900Play(void);
void JQ8900PlayNumber(float number);
								
#endif


