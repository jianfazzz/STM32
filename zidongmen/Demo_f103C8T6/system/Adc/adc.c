#include "main.h"
#include "adc.h"

ADC_HandleTypeDef hadc1;

// 若用户未在 main.h 中定义需要使用的 ADC 通道宏，则默认全部开启（根据实际硬件取消注释或定义）
#ifndef ADC_A0
#define ADC_A0 0   /* PA0 用作红外人体传感器数字输入，不配置为模拟输入 */
#endif
#ifndef ADC_A1
#define ADC_A1 1
#endif
#ifndef ADC_A2
#define ADC_A2 1
#endif
#ifndef ADC_A3
#define ADC_A3 1
#endif
#ifndef ADC_A4
#define ADC_A4 1
#endif
#ifndef ADC_A5
#define ADC_A5 1
#endif
#ifndef ADC_A6
#define ADC_A6 1
#endif
#ifndef ADC_A7
#define ADC_A7 1
#endif
#ifndef ADC_B0
#define ADC_B0 1
#endif
#ifndef ADC_B1
#define ADC_B1 1
#endif

/* 预定义各通道的采样时间（可根据需要单独修改） */
#define ADC_SAMPLETIME_DEFAULT   ADC_SAMPLETIME_55CYCLES_5

/* 内部函数：配置ADC通道（仅修改通道，不重复配置其他参数） */
static void ADC_ConfigChannel(uint32_t channel)
{
    ADC_ChannelConfTypeDef sConfig = {0};
    sConfig.Channel = channel;
    sConfig.Rank = ADC_REGULAR_RANK_1;
    sConfig.SamplingTime = ADC_SAMPLETIME_DEFAULT;
    HAL_ADC_ConfigChannel(&hadc1, &sConfig);
}

/* ====================== ADC 硬件初始化（MspInit） ====================== */
void HAL_ADC_MspInit(ADC_HandleTypeDef* hadc)
{
    if (hadc->Instance == ADC1)
    {
        /* 使能ADC1时钟 */
        __HAL_RCC_ADC1_CLK_ENABLE();
        /* 使能GPIOA、GPIOB时钟（用于模拟输入引脚） */
        __HAL_RCC_GPIOA_CLK_ENABLE();
        __HAL_RCC_GPIOB_CLK_ENABLE();

        GPIO_InitTypeDef GPIO_InitStruct = {0};
        GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
        GPIO_InitStruct.Pull = GPIO_NOPULL;

        /* 配置ADC输入引脚为模拟模式 */
        #if ADC_A0
        GPIO_InitStruct.Pin = GPIO_PIN_0;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
        #endif
        #if ADC_A1
        GPIO_InitStruct.Pin = GPIO_PIN_1;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
        #endif
        #if ADC_A2
        GPIO_InitStruct.Pin = GPIO_PIN_2;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
        #endif
        #if ADC_A3
        GPIO_InitStruct.Pin = GPIO_PIN_3;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
        #endif
        #if ADC_A4
        GPIO_InitStruct.Pin = GPIO_PIN_4;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
        #endif
        #if ADC_A5
        GPIO_InitStruct.Pin = GPIO_PIN_5;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
        #endif
        #if ADC_A6
        GPIO_InitStruct.Pin = GPIO_PIN_6;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
        #endif
        #if ADC_A7
        GPIO_InitStruct.Pin = GPIO_PIN_7;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
        #endif
        #if ADC_B0
        GPIO_InitStruct.Pin = GPIO_PIN_0;
        HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
        #endif
        #if ADC_B1
        GPIO_InitStruct.Pin = GPIO_PIN_1;
        HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
        #endif
    }
}

/* ====================== ADC 外设初始化 ====================== */
void MX_ADC_Init(void)
{
    // 配置ADC时钟：72MHz / 6 = 12MHz（STM32F103）
    RCC_PeriphCLKInitTypeDef adc_clk_init = {0};
    adc_clk_init.PeriphClockSelection = RCC_PERIPHCLK_ADC;
    adc_clk_init.AdcClockSelection = RCC_ADCPCLK2_DIV6;
    HAL_RCCEx_PeriphCLKConfig(&adc_clk_init);

    hadc1.Instance = ADC1;
    hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
    hadc1.Init.ContinuousConvMode = DISABLE;
    hadc1.Init.DiscontinuousConvMode = DISABLE;
    hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
    hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
    hadc1.Init.NbrOfConversion = 1;
    if (HAL_ADC_Init(&hadc1) != HAL_OK)
    {
        Error_Handler();
    }

    // 执行ADC校准
    if (HAL_ADCEx_Calibration_Start(&hadc1) != HAL_OK)
    {
        Error_Handler();
    }
}

/* ===================== 通用读取函数（带超时和停止） ===================== */
uint16_t ADC_GetValue(uint32_t channel)
{
    uint16_t result = 0;

    /* 配置要读取的通道 */
    ADC_ConfigChannel(channel);

    /* 启动ADC转换 */
    HAL_ADC_Start(&hadc1);

    /* 等待转换完成，超时时间10ms */
    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
    {
        result = (uint16_t)HAL_ADC_GetValue(&hadc1);
    }
    else
    {
        /* 转换超时，返回一个特殊值（如0xFFFF）以便调用者识别错误 */
        result = 0xFFFF;
    }

    /* 停止ADC，降低功耗 */
    HAL_ADC_Stop(&hadc1);

    return result;
}

/* ===================== 快捷调用函数（保持原接口） ===================== */
uint16_t Get_ADC_A0(void) { return ADC_GetValue(ADC_CHANNEL_0); }
uint16_t Get_ADC_A1(void) { return ADC_GetValue(ADC_CHANNEL_1); }
uint16_t Get_ADC_A2(void) { return ADC_GetValue(ADC_CHANNEL_2); }
uint16_t Get_ADC_A3(void) { return ADC_GetValue(ADC_CHANNEL_3); }
uint16_t Get_ADC_A4(void) { return ADC_GetValue(ADC_CHANNEL_4); }
uint16_t Get_ADC_A5(void) { return ADC_GetValue(ADC_CHANNEL_5); }
uint16_t Get_ADC_A6(void) { return ADC_GetValue(ADC_CHANNEL_6); }
uint16_t Get_ADC_A7(void) { return ADC_GetValue(ADC_CHANNEL_7); }
uint16_t Get_ADC_B0(void) { return ADC_GetValue(ADC_CHANNEL_8); }
uint16_t Get_ADC_B1(void) { return ADC_GetValue(ADC_CHANNEL_9); }

///* 若工程中未定义 Error_Handler，请在此提供简易版本（或删除调用） */
//#ifndef Error_Handler
//void Error_Handler(void)
//{
//    while(1);
//}
//#endif