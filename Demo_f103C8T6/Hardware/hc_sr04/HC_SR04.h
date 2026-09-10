#ifndef __HC_SR04_H__
#define __HC_SR04_H__

#include "main.h"
#include <stdint.h>

// 引脚定义（保持不变）
#define TRIG_PORT GPIOA
#define TRIG_PIN  GPIO_PIN_5
#define ECHO_PORT GPIOA
#define ECHO_PIN  GPIO_PIN_6

// 数据结构
typedef struct {
    volatile uint8_t  busy;          // 测量忙标志
    volatile uint32_t start_tick;    // 32位微秒时间戳（上升沿）
    volatile float    distance_cm;   // 最新有效距离
    volatile uint8_t  new_data;      // 新数据就绪标志
} HC_SR04_Data_t;

extern HC_SR04_Data_t hc_sr04_data;

void HCSR04_Init(void);
void HCSR04_StartMeasure(void);
uint8_t HCSR04_IsDataReady(void);
float HCSR04_GetDistance(void);      // 返回距离，负值表示无效
void HCSR04_Echo_IRQHandler(void);   // 在 EXTI9_5_IRQHandler 中调用

#endif

