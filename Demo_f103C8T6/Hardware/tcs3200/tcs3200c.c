#include "main.h"

// 全局传感器实例（根据实际需求可改为多实例）
TCS3200_HandleTypeDef tcs;

// 设置颜色通道
static void SetChannel(uint8_t channel) {
    switch(channel) {
        case 0: // Red
            HAL_GPIO_WritePin(tcs.s2_port, tcs.s2_pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(tcs.s3_port, tcs.s3_pin, GPIO_PIN_RESET);
            break;
        case 1: // Green
            HAL_GPIO_WritePin(tcs.s2_port, tcs.s2_pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(tcs.s3_port, tcs.s3_pin, GPIO_PIN_SET);
            break;
        case 2: // Blue
            HAL_GPIO_WritePin(tcs.s2_port, tcs.s2_pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(tcs.s3_port, tcs.s3_pin, GPIO_PIN_SET);
            break;
        default: // Clear (no filter)
            HAL_GPIO_WritePin(tcs.s2_port, tcs.s2_pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(tcs.s3_port, tcs.s3_pin, GPIO_PIN_RESET);
    }
}

// 初始化传感器和GPIO
void TCS3200_Init(TCS3200_HandleTypeDef* htcs) {
    // 保存实例指针
    tcs = *htcs;
		__HAL_RCC_GPIOA_CLK_ENABLE();
		GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Pin = TCS3200_S0_PIN|TCS3200_S1_PIN|TCS3200_S2_PIN|TCS3200_S0_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
		
    // 1. 配置分频为100%（S0=1, S1=1）
    HAL_GPIO_WritePin(tcs.s0_port, tcs.s0_pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(tcs.s1_port, tcs.s1_pin, GPIO_PIN_SET);

    // 4. 初始化计数器
    tcs.pulse_count = 0;
    tcs.is_calibrated = 0;
}

uint32_t TCS3200_MeasureFrequency(TCS3200_HandleTypeDef* htcs, uint32_t timeout_ms) {
    uint32_t start_count, end_count;
    uint32_t start_time, elapsed_time;

    // 禁用中断并原子化读取
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    start_count = tcs.pulse_count;
    start_time = HAL_GetTick();
    __set_PRIMASK(primask); // 恢复原中断状态

    // 非阻塞延时（防止HAL_Delay中断冲突）
    while ((HAL_GetTick() - start_time) < timeout_ms) {
        __NOP(); // 空操作避免编译器优化
    }

    // 再次原子化读取
    primask = __get_PRIMASK();
    __disable_irq();
    end_count = tcs.pulse_count;
    elapsed_time = HAL_GetTick() - start_time;
    __set_PRIMASK(primask);

    // 防止除零错误
    if (elapsed_time == 0) return 0;
    return ((end_count - start_count) * 1000) / elapsed_time;
}

// 校准白色
uint8_t TCS3200_CalibrateWhite(TCS3200_HandleTypeDef* htcs) {
    SetChannel(0); // Red
//    htcs->white_r = TCS3200_MeasureFrequency(htcs, 100);
    
    SetChannel(1); // Green
//    htcs->white_g = TCS3200_MeasureFrequency(htcs, 100);
    
    SetChannel(2); // Blue
//    htcs->white_b = TCS3200_MeasureFrequency(htcs, 100);
    
    htcs->is_calibrated = (htcs->white_r > 1000 && htcs->white_g > 1000 && htcs->white_b > 1000);
    return htcs->is_calibrated;
}

// 获取RGB值
void TCS3200_GetRGB(TCS3200_HandleTypeDef* htcs, uint32_t* r, uint32_t* g, uint32_t* b) {
    if (!htcs->is_calibrated) *r = *g = *b = 0;
    
    SetChannel(0); // Red
    *r = (TCS3200_MeasureFrequency(htcs, 50)) * 255 / htcs->white_r;
    
    SetChannel(1); // Green
    *g = (TCS3200_MeasureFrequency(htcs, 50)) * 255 / htcs->white_g;
    
    SetChannel(2); // Blue
    *b = (TCS3200_MeasureFrequency(htcs, 50)) * 255 / htcs->white_b;
    
    *r = (*r > 255) ? 255 : *r;
    *g = (*g > 255) ? 255 : *g;
    *b = (*b > 255) ? 255 : *b;
}

void Test_TCS3200(void) {
    // 初始化传感器配置
    TCS3200_HandleTypeDef htc = {
        .s0_port = GPIOA, .s0_pin = GPIO_PIN_1,
        .s1_port = GPIOA, .s1_pin = GPIO_PIN_2,
        .s2_port = GPIOA, .s2_pin = GPIO_PIN_3,
        .s3_port = GPIOA, .s3_pin = GPIO_PIN_4,
    };
    
    TCS3200_Init(&htc);
    
    // 校准
    if (TCS3200_CalibrateWhite(&htc)) {
        printf("Calibration OK\n");
    }
    
    // 持续读取RGB
    while (1) {
        uint32_t r, g, b;
        TCS3200_GetRGB(&htc, &r, &g, &b);
        printf("RGB: %lu, %lu, %lu\n", r, g, b);
        HAL_Delay(500);
    }
}
