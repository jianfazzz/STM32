/**
 * @file    HC_SR04.c
 * @brief   HC-SR04 超声波测距模块驱动程序（基于 STM32 HAL 库和 DWT 计时器）
 * @note    使用 DWT 数据观察点跟踪单元实现微秒级延时和脉冲宽度测量，
 *          无需占用硬件定时器，精度高。
 */

#include "HC_SR04.h"

/* 静态全局变量：保存系统时钟每微秒对应的 DWT 计数周期数 */
static uint32_t hc_sr04_ticks_per_us;

/**
 * @brief   使用 DWT 实现微秒级阻塞延时
 * @param   us : 要延时的微秒数
 * @note    依赖 hc_sr04_ticks_per_us 和 DWT_CYCCNT 寄存器
 */
static void DWT_Delay_us(uint32_t us)
{
    uint32_t start = DWT->CYCCNT;                       /* 获取当前计数 */
    uint32_t ticks = us * hc_sr04_ticks_per_us;         /* 计算需要的周期数 */
    while ((DWT->CYCCNT - start) < ticks);              /* 忙等待直到延时结束 */
}

/**
 * @brief   计算从起始时刻到当前时刻经过的微秒数
 * @param   start_tick : 起始时刻的 DWT 计数值
 * @return  经过的微秒数
 */
static uint32_t DWT_GetElapsedUs(uint32_t start_tick)
{
    return (DWT->CYCCNT - start_tick) / hc_sr04_ticks_per_us;
}

/**
 * @brief   初始化 HC-SR04 模块的 GPIO 引脚，并使能 DWT 计数单元
 * @note    需要提前定义 Triq_Pin, Echo_Pin 以及对应的 GPIO 端口（本文件使用 GPIOA）
 *          同时假设系统时钟已配置完成，SystemCoreClock 有效。
 */
void HC_SR04_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* 使能 GPIOA 时钟（可根据实际引脚修改） */
    __HAL_RCC_GPIOA_CLK_ENABLE();

    /* 初始化前先将 Trig 引脚拉低，确保无意外触发 */
    HAL_GPIO_WritePin(GPIOA, Triq_Pin, GPIO_PIN_RESET);

    /* 配置 Trig 引脚为推挽输出，低速，无上下拉 */
    GPIO_InitStruct.Pin = Triq_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* 配置 Echo 引脚为输入，下拉电阻（防止悬空干扰） */
    GPIO_InitStruct.Pin = Echo_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLDOWN;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* 使能 DWT 调试跟踪单元（CoreDebug）和 CYCCNT 计数器 */
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;    /* 使能 DWT 跟踪 */
    DWT->CYCCNT   = 0;                                 /* 清空计数器 */
    DWT->CTRL    |= DWT_CTRL_CYCCNTENA_Msk;            /* 使能 CYCCNT */

    /* 计算每微秒对应的 CPU 周期数，用于后续延时和测量 */
    hc_sr04_ticks_per_us = SystemCoreClock / 1000000U;
}

/**
 * @brief   发送触发脉冲，启动一次测距
 * @note    输出一个至少 10us 的高电平脉冲（由 HC_SR04_TRIGGER_PULSE_US 定义）
 */
void HC_SR04_Trigger(void)
{
    HAL_GPIO_WritePin(Triq_GPIO_Port, Triq_Pin, GPIO_PIN_SET);   /* 拉高 Trig */
    DWT_Delay_us(HC_SR04_TRIGGER_PULSE_US);                      /* 延时脉冲宽度 */
    HAL_GPIO_WritePin(Triq_GPIO_Port, Triq_Pin, GPIO_PIN_RESET); /* 拉低 Trig */
}

/**
 * @brief   读取 Echo 引脚的高电平脉冲宽度（即超声波往返时间）
 * @param   pulse_us : 输出参数，用于存放测得的脉冲宽度（微秒）
 * @return  状态码：HC_SR04_OK（成功）、HC_SR04_NO_ECHO（无回波）、HC_SR04_TIMEOUT（超时）
 * @note    内部具有超时保护，防止程序卡死。
 *          超时时间由 HC_SR04_TIMEOUT_US 定义（通常为 38ms，对应最大测量距离约 6.5 米）。
 */
HC_SR04_Status_t HC_SR04_ReadPulse(uint32_t *pulse_us)
{
    uint32_t start_tick;
    uint32_t elapsed = 0;

    *pulse_us = 0;                                  /* 初始化输出 */

    /* ---- 等待 Echo 变为高电平（即开始回波） ---- */
    start_tick = DWT->CYCCNT;                       /* 记录起始时刻 */
    while (HAL_GPIO_ReadPin(Echo_GPIO_Port, Echo_Pin) == GPIO_PIN_RESET)
    {
        elapsed = DWT_GetElapsedUs(start_tick);
        if (elapsed > HC_SR04_TIMEOUT_US)           /* 等待超时，说明没有收到回波 */
        {
            return HC_SR04_NO_ECHO;
        }
    }

    /* ---- 此时 Echo 已变为高电平，开始测量高电平持续时间 ---- */
    start_tick = DWT->CYCCNT;                       /* 记录高电平起始时刻 */

    /* ---- 等待 Echo 变为低电平（即回波结束） ---- */
    while (HAL_GPIO_ReadPin(Echo_GPIO_Port, Echo_Pin) == GPIO_PIN_SET)
    {
        elapsed = DWT_GetElapsedUs(start_tick);
        if (elapsed > HC_SR04_TIMEOUT_US)           /* 高电平持续时间超时，测量异常 */
        {
            return HC_SR04_TIMEOUT;
        }
    }

    /* ---- 计算高电平持续时间（微秒） ---- */
    *pulse_us = DWT_GetElapsedUs(start_tick);

    return HC_SR04_OK;
}

/**
 * @brief   获取一次测距结果（距离，单位厘米）
 * @param   distance_cm : 输出参数，存放计算得到的距离值（厘米）
 * @return  状态码：HC_SR04_OK（成功），其他表示错误（距离输出置 0）
 * @note    内部调用 HC_SR04_Trigger() 和 HC_SR04_ReadPulse()，
 *          使用声速（HC_SR04_SOUND_SPEED_CM_US）换算，因往返时间需除以 2。
 */
HC_SR04_Status_t HC_SR04_GetDistance(float *distance_cm)
{
    uint32_t pulse_us;
    HC_SR04_Status_t status;

    /* 1. 发送触发脉冲 */
    HC_SR04_Trigger();

    /* 2. 读取回波脉冲宽度 */
    status = HC_SR04_ReadPulse(&pulse_us);
    if (status != HC_SR04_OK)
    {
        *distance_cm = 0.0f;                        /* 出错时返回 0 */
        return status;
    }

    /* 3. 根据声速计算距离：距离 = 声速 * 时间 / 2 （往返） */
    *distance_cm = (float)pulse_us * HC_SR04_SOUND_SPEED_CM_US / 2.0f;

    return HC_SR04_OK;
}

