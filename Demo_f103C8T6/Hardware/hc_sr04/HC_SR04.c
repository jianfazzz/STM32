#include "HC_SR04.h"
#include "timer.h"   // 提供 GetSysTime_us()

HC_SR04_Data_t hc_sr04_data = {0};

// 软件微秒延时（仅用于紧急情况，推荐使用定时器触发代替）
static void delay_us(uint32_t us) {
    uint32_t count = us * 8;   // 粗略，可根据实际调整
    while (count--) __NOP();
}

// 初始化：配置 Trig 输出，Echo 中断
void HCSR04_Init(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();

    // Trig 推挽输出
    GPIO_InitStruct.Pin = TRIG_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(TRIG_PORT, &GPIO_InitStruct);

    // Echo 双边沿中断输入
    GPIO_InitStruct.Pin = ECHO_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
    GPIO_InitStruct.Pull = GPIO_PULLDOWN;
    HAL_GPIO_Init(ECHO_PORT, &GPIO_InitStruct);

    // 设置中断优先级（与红外共用 EXTI9_5，统一为最高优先级0）
    HAL_NVIC_SetPriority(EXTI9_5_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);

    // 确保 Trig 初始为低
    HAL_GPIO_WritePin(TRIG_PORT, TRIG_PIN, GPIO_PIN_RESET);

    hc_sr04_data.busy = 0;
    hc_sr04_data.new_data = 0;
}

// 启动一次测量（带忙保护）
void HCSR04_StartMeasure(void) {
    if (hc_sr04_data.busy) return;   // 正在测量中，跳过本次触发

    hc_sr04_data.busy = 1;
    hc_sr04_data.new_data = 0;       // 清除旧标志

    // 产生 10~20us 高脉冲（若系统有精确延时，可用 HAL_Delay 10us 替代，但需确保微秒级）
    HAL_GPIO_WritePin(TRIG_PORT, TRIG_PIN, GPIO_PIN_SET);
    delay_us(15);
    HAL_GPIO_WritePin(TRIG_PORT, TRIG_PIN, GPIO_PIN_RESET);
}

uint8_t HCSR04_IsDataReady(void) {
    return hc_sr04_data.new_data;
}

float HCSR04_GetDistance(void) {
    hc_sr04_data.new_data = 0;
    return hc_sr04_data.distance_cm;
}

// Echo 中断处理（在 EXTI9_5_IRQHandler 中调用）
void HCSR04_Echo_IRQHandler(void) {
    __HAL_GPIO_EXTI_CLEAR_IT(ECHO_PIN);

    if (HAL_GPIO_ReadPin(ECHO_PORT, ECHO_PIN) == GPIO_PIN_SET) {
        // 上升沿：记录时间戳
        hc_sr04_data.start_tick = GetSysTime_us();
    } else {
        // 下降沿：计算回波宽度
        uint32_t now = GetSysTime_us();
        uint32_t width = now - hc_sr04_data.start_tick;
        float dist = (width * 0.0343f) / 2.0f;

        // 有效性过滤
        if (dist >= 2.0f && dist <= 400.0f) {
            hc_sr04_data.distance_cm = dist;
        } else {
            hc_sr04_data.distance_cm = -1.0f;   // 无效标记
        }
        hc_sr04_data.busy = 0;      // 测量结束
        hc_sr04_data.new_data = 1;
    }
}

