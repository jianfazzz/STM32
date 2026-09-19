#ifndef __HC_SR04_H__
#define __HC_SR04_H__

#include "main.h"

// 超声波模块句柄结构体
typedef struct {
    GPIO_TypeDef* trig_port;
    uint16_t      trig_pin;
    GPIO_TypeDef* echo_port;
    uint16_t      echo_pin;
} HCSR04_Handle_t;

// 函数声明
void HCSR04_Init(HCSR04_Handle_t* hcsr04);          // 初始化指定模块
float HCSR04_MeasureDistance(HCSR04_Handle_t* hcsr04); // 测量指定模块距离(cm)

// 定义三个模块的句柄
extern HCSR04_Handle_t hcsr04_1;
extern HCSR04_Handle_t hcsr04_2; 
extern HCSR04_Handle_t hcsr04_3;  


#endif