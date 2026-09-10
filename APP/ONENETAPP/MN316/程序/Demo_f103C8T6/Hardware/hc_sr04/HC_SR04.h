#ifndef __HC_SR04_H__
#define __HC_SR04_H__	 
#include "main.h"


// 引脚定义
#define TRIG_PORT GPIOA
#define TRIG_PIN  GPIO_PIN_3
#define ECHO_PORT GPIOA
#define ECHO_PIN  GPIO_PIN_4

// 函数声明
void HCSR04_Init(void);               // 初始化超声波模块
float HCSR04_MeasureDistance(void);   // 测量距离（单位：cm）

#endif
