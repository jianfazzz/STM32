#ifndef __HC_SR04_H__
#define __HC_SR04_H__

#include "main.h"
#include <stdint.h>

#define Triq_Pin GPIO_PIN_5
#define Triq_GPIO_Port GPIOA
#define Echo_Pin GPIO_PIN_6
#define Echo_GPIO_Port GPIOA


/* ============================================================
 *  HC-SR04 参数宏定义
 * ============================================================ */
#define HC_SR04_SOUND_SPEED_CM_US   0.034f   /* 声速：340 m/s = 0.034 cm/us */
#define HC_SR04_TRIGGER_PULSE_US    12      /* 触发脉冲宽度（us），需 >10us */
#define HC_SR04_MIN_INTERVAL_MS     100     /* 两次测量最小间隔（ms），模块要求 >= 100ms */
#define HC_SR04_TIMEOUT_US          25000   /* Echo 超时时间（us），约对应 400cm 量程 */

/* ============================================================
 *  返回值状态
 * ============================================================ */
typedef enum {
    HC_SR04_OK       = 0,
    HC_SR04_TIMEOUT  = 1,
    HC_SR04_NO_ECHO  = 2
} HC_SR04_Status_t;

/* ============================================================
 *  函数接口
 * ============================================================ */

/**
 * @brief  初始化 HC-SR04 驱动（启用 DWT 周期计数器）
 * @retval None
 */
void HC_SR04_Init(void);

/**
 * @brief  发送触发脉冲
 * @note   发送 12us 的高电平脉冲到 Triq 引脚，模块将自动发出 8 个 40kHz 超声波脉冲
 * @retval None
 */
void HC_SR04_Trigger(void);

/**
 * @brief  读取 Echo 引脚的高电平脉宽（阻塞式）
 * @param  pulse_us  输出参数：高电平持续时间（单位：us）
 * @retval HC_SR04_OK       成功读取
 *         HC_SR04_TIMEOUT  超时（超出 HC_SR04_TIMEOUT_US）
 *         HC_SR04_NO_ECHO  未检测到回波
 */
HC_SR04_Status_t HC_SR04_ReadPulse(uint32_t *pulse_us);

/**
 * @brief  测量距离
 * @param  distance_cm  输出参数：距离（单位：cm，保留 2 位小数）
 * @retval HC_SR04_OK       成功
 *         HC_SR04_TIMEOUT  超时/超出量程
 *         HC_SR04_NO_ECHO  无回波
 */
HC_SR04_Status_t HC_SR04_GetDistance(float *distance_cm);

#ifdef __cplusplus
}
#endif

#endif /* __HC_SR04_H */

