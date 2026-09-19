#include "HC_SR04.h"

// 定义三个模块的句柄
HCSR04_Handle_t hcsr04_1 = {GPIOA, GPIO_PIN_3, GPIOA, GPIO_PIN_4};
HCSR04_Handle_t hcsr04_2 = {GPIOA, GPIO_PIN_5, GPIOA, GPIO_PIN_6}; 
HCSR04_Handle_t hcsr04_3 = {GPIOB, GPIO_PIN_0, GPIOB, GPIO_PIN_1}; 

// 初始化指定超声波模块
void HCSR04_Init(HCSR04_Handle_t* hcsr04) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // 使能GPIO时钟（这里假设所有引脚都在GPIOA上，如在不同端口需分别使能）
    __HAL_RCC_GPIOA_CLK_ENABLE();  // 根据实际端口修改
		__HAL_RCC_GPIOB_CLK_ENABLE();

    // 配置Trig引脚（推挽输出）
    GPIO_InitStruct.Pin = hcsr04->trig_pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(hcsr04->trig_port, &GPIO_InitStruct);

    // 配置Echo引脚（输入，无上下拉）
    GPIO_InitStruct.Pin = hcsr04->echo_pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(hcsr04->echo_port, &GPIO_InitStruct);

    // 初始Trig拉低
    HAL_GPIO_WritePin(hcsr04->trig_port, hcsr04->trig_pin, GPIO_PIN_RESET);
}

// 测量距离（cm），返回 -1 表示失败
float HCSR04_MeasureDistance(HCSR04_Handle_t* hcsr04) {
    uint32_t echo_time = 0;
    float distance = 0.0f;

    // 1. 发送10us触发信号
    HAL_GPIO_WritePin(hcsr04->trig_port, hcsr04->trig_pin, GPIO_PIN_SET);
    delay_us(10);
    HAL_GPIO_WritePin(hcsr04->trig_port, hcsr04->trig_pin, GPIO_PIN_RESET);

    // 2. 等待Echo变高（超时10ms）
    uint32_t timeout = 0;
    while (HAL_GPIO_ReadPin(hcsr04->echo_port, hcsr04->echo_pin) == GPIO_PIN_RESET) {
        timeout++;
        delay_us(1);
        if (timeout > 10000) return -1.0f;
    }

    // 3. 计时Echo高电平（超时30ms）
    timeout = 0;
    while (HAL_GPIO_ReadPin(hcsr04->echo_port, hcsr04->echo_pin) == GPIO_PIN_SET) {
        echo_time++;
        delay_us(1);
        if (timeout > 30000) return -1.0f;
    }

    // 4. 计算距离
    distance = (echo_time * 0.0343f) / 2.0f;

    // 过滤无效值（您原来的逻辑是返回10，此处改为返回-1以示区别，可根据需求调整）
    if (distance < 2.0f || distance > 400.0f) {
        return -1.0f;
    }

    return distance;
}

