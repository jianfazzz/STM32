#include "main.h"
#include "adc.h"
ADC_HandleTypeDef hadc1,hadc2;

/* ADC Initialization Function */
void MX_ADC_Init(void)
{
    ADC_ChannelConfTypeDef sConfig = {0};

    /* USER CODE END ADC_Init 2 */
    hadc1.Instance = ADC1;
    hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;                //非扫描模式    
    hadc1.Init.ContinuousConvMode = DISABLE;                   //关闭连续转换
    hadc1.Init.DiscontinuousConvMode = DISABLE;                //禁止不连续采样模式
    hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;          //软件触发
    hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;                //右对齐
    hadc1.Init.NbrOfDiscConversion = 0;                        //配置间断模式的规则通道个数，禁止规则通道组间断模式后，此参数忽略
    hadc1.Init.NbrOfConversion = 1;                            //赋值范围是1~16
    HAL_ADC_Init(&hadc1);

    HAL_ADCEx_Calibration_Start(&hadc1);                       //校准ADC 
    
    // 配置PB0 (ADC1_IN8) 通道
    sConfig.Channel = ADC_CHANNEL_8;                           //通道
    sConfig.Rank = ADC_REGULAR_RANK_1;                         //第1个序列，序列1
    sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;           //采样时间
    HAL_ADC_ConfigChannel(&hadc1, &sConfig);     

    // 配置PB0 (ADC1_IN8) 通道
    sConfig.Channel = ADC_CHANNEL_8;                           //通道
    sConfig.Rank = ADC_REGULAR_RANK_1;                         //第1个序列，序列1
    sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;           //采样时间
    HAL_ADC_ConfigChannel(&hadc1, &sConfig); 		//通道配置

    /* USER CODE END ADC_Init 2 */
    hadc2.Instance = ADC2;
    hadc2.Init.ScanConvMode = ADC_SCAN_DISABLE;                //非扫描模式    
    hadc2.Init.ContinuousConvMode = DISABLE;                   //关闭连续转换
    hadc2.Init.DiscontinuousConvMode = DISABLE;                //禁止不连续采样模式
    hadc2.Init.ExternalTrigConv = ADC_SOFTWARE_START;          //软件触发
    hadc2.Init.DataAlign = ADC_DATAALIGN_RIGHT;                //右对齐
    hadc2.Init.NbrOfDiscConversion = 0;                        //配置间断模式的规则通道个数，禁止规则通道组间断模式后，此参数忽略
    hadc2.Init.NbrOfConversion = 1;                            //赋值范围是1~16
    HAL_ADC_Init(&hadc2);

    HAL_ADCEx_Calibration_Start(&hadc2);                       //校准ADC 
    
    // 配置PB1 (ADC2_IN9) 通道
    sConfig.Channel = ADC_CHANNEL_9;                           //通道
    sConfig.Rank = ADC_REGULAR_RANK_1;                         //第1个序列，序列1
    sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;           //采样时间
    HAL_ADC_ConfigChannel(&hadc2, &sConfig);                   //通道配置
}

void HAL_ADC_MspInit(ADC_HandleTypeDef* hadc)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    if(hadc->Instance==ADC1)
    {
        /* Peripheral clock enable */
        __HAL_RCC_ADC1_CLK_ENABLE();
        __HAL_RCC_GPIOB_CLK_ENABLE();
        __HAL_RCC_GPIOA_CLK_ENABLE();  // 添加PA6需要启用GPIOA时钟

        /**ADC1 GPIO Configuration
        PB0     ------> ADC1_IN8
        PA6     ------> ADC1_IN6 (新增)
				PA3     ------> ADC1_IN3 (新增)
        */
        // 配置PB0 (ADC1_IN8)
        GPIO_InitStruct.Pin = GPIO_PIN_0;
        GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
        HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
        
        // 配置PA7 (ADC1_IN7)
        GPIO_InitStruct.Pin = GPIO_PIN_7;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
			
			// 配置PA6 (ADC1_IN6)
        GPIO_InitStruct.Pin = GPIO_PIN_6;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
				
				// 配置PA5 (ADC1_IN5)
        GPIO_InitStruct.Pin = GPIO_PIN_5;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
			
			// 配置PA4 (ADC1_IN4)
        GPIO_InitStruct.Pin = GPIO_PIN_4;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    }
    else if(hadc->Instance==ADC2)
    {
        /* Peripheral clock enable */
        __HAL_RCC_ADC2_CLK_ENABLE();
        __HAL_RCC_GPIOB_CLK_ENABLE();
        
        /**ADC2 GPIO Configuration
        PB1     ------> ADC2_IN9
        */
        GPIO_InitStruct.Pin = GPIO_PIN_1;
        GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
        HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    }
}

/* 新增：读取PA7(ADC1_IN6) 的ADC值 */
uint16_t Get_Adc1_PA7(void)
{
    adc_channel_set(&hadc1, ADC_CHANNEL_7, ADC_REGULAR_RANK_1, ADC_SAMPLETIME_1CYCLE_5);
    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
    return (uint16_t)HAL_ADC_GetValue(&hadc1);
}

/* 新增：读取PA6 (ADC1_IN3) 的ADC值 */
uint16_t Get_Adc1_PA6(void)
{
    adc_channel_set(&hadc1, ADC_CHANNEL_6, ADC_REGULAR_RANK_1, ADC_SAMPLETIME_1CYCLE_5);
    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
    return (uint16_t)HAL_ADC_GetValue(&hadc1);
}

/* 新增：读取PA5 (ADC1_IN5) 的ADC值 */
uint16_t Get_Adc1_PA5(void)
{
    adc_channel_set(&hadc1, ADC_CHANNEL_5, ADC_REGULAR_RANK_1, ADC_SAMPLETIME_1CYCLE_5);
    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
    return (uint16_t)HAL_ADC_GetValue(&hadc1);
}

/* 新增：读取PA5 (ADC1_IN4) 的ADC值 */
uint16_t Get_Adc1_PA4(void)
{
    adc_channel_set(&hadc1, ADC_CHANNEL_4, ADC_REGULAR_RANK_1, ADC_SAMPLETIME_1CYCLE_5);
    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
    return (uint16_t)HAL_ADC_GetValue(&hadc1);
}

/* 原有PB0 (ADC1_IN8) 读取函数保持不变 */
uint16_t Get_Adc1(void)
{
    adc_channel_set(&hadc1, ADC_CHANNEL_8, ADC_REGULAR_RANK_1, ADC_SAMPLETIME_1CYCLE_5);
    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
    return (uint16_t)HAL_ADC_GetValue(&hadc1);
}

/* ADC2读取函数保持不变 */
uint16_t Get_Adc2(void)
{
    HAL_ADC_Start(&hadc2);
    HAL_ADC_PollForConversion(&hadc2, HAL_MAX_DELAY);
    return (uint16_t)HAL_ADC_GetValue(&hadc2);
}

/* 通道配置函数保持不变 */
void adc_channel_set(ADC_HandleTypeDef *adc_handle, uint32_t ch, uint32_t rank, uint32_t stime)
{
    ADC_ChannelConfTypeDef adc_ch_conf;
    
    adc_ch_conf.Channel = ch;                            /* 通道 */
    adc_ch_conf.Rank = rank;                             /* 序列 */
    adc_ch_conf.SamplingTime = stime;                    /* 采样时间 */
    HAL_ADC_ConfigChannel(adc_handle, &adc_ch_conf);     /* 通道配置 */
}

/* MSP反初始化函数保持不变 */
void HAL_ADC_MspDeInit(ADC_HandleTypeDef* hadc)
{
    if(hadc->Instance==ADC1)
    {
        /* Peripheral clock disable */
        __HAL_RCC_ADC1_CLK_DISABLE();

        /**ADC1 GPIO Configuration
        PB0     ------> ADC1_IN8
        PA6     ------> ADC1_IN6 (新增)
				PA3     ------> ADC1_IN3 (新增)
        */
        HAL_GPIO_DeInit(GPIOB, GPIO_PIN_0);
        HAL_GPIO_DeInit(GPIOA, GPIO_PIN_7);  // 新增PA7的反初始化
				HAL_GPIO_DeInit(GPIOA, GPIO_PIN_6);  // 新增PA6的反初始化
				HAL_GPIO_DeInit(GPIOA, GPIO_PIN_5);  // 新增PA7的反初始化
				HAL_GPIO_DeInit(GPIOA, GPIO_PIN_4);  // 新增PA6的反初始化
    }
    else if(hadc->Instance==ADC2)
    {
        /* Peripheral clock disable */
        __HAL_RCC_ADC2_CLK_DISABLE();

        /**ADC2 GPIO Configuration
        PB1     ------> ADC2_IN9
        */
        HAL_GPIO_DeInit(GPIOB, GPIO_PIN_1);
    }
}


