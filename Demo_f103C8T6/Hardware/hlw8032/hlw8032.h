#ifndef __HLW8032_H
#define __HLW8032_H

#include "main.h"
#include <stdint.h>

/* HLW8032 一帧数据长度 */
#define HLW8032_FRAME_LEN     24

/* 数据更新标志（供外部查询） */
extern uint8_t HLW8032_DataReady;

/* 获取解析后的电参数 */
void HLW8032_GetData(float *voltage, float *current, float *power, uint16_t *pf);

/* 初始化模块（包括 UART 接收启动） */
void HLW8032_Init(UART_HandleTypeDef *huart);

/* 喂入一个接收字节，在 USART3 中断回调中调用 */
void HLW8032_FeedByte(uint8_t byte);

/* 清除接收缓冲区与状态 */
void HLW8032_ClearBuffer(void);

/* 电流零点校准，返回校准后的偏移值 */
float HLW8032_CalibrateOffset(UART_HandleTypeDef *huart, uint16_t samples);

#endif

