#include "main.h"
#include "HC_SR04.h"


// 初始化函数：配置Trig（输出）和Echo（输入）
void HCSR04_Init(void) {
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  
  // 使能GPIOA时钟
  __HAL_RCC_GPIOA_CLK_ENABLE();
  
  // 配置Trig引脚（推挽输出）
  GPIO_InitStruct.Pin = TRIG_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(TRIG_PORT, &GPIO_InitStruct);
  
  // 配置Echo引脚（输入，无上下拉）
  GPIO_InitStruct.Pin = ECHO_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(ECHO_PORT, &GPIO_InitStruct);
  
  // 初始Trig拉低
  HAL_GPIO_WritePin(TRIG_PORT, TRIG_PIN, GPIO_PIN_RESET);
}

// 测量距离：返回距离（cm），-1表示测量失败
float HCSR04_MeasureDistance(void) {
    uint32_t echo_time = 0;
    uint32_t timeout;
    
    // 1. 发送触发脉冲
    HAL_GPIO_WritePin(TRIG_PORT, TRIG_PIN, GPIO_PIN_SET);
    delay_us(10);
    HAL_GPIO_WritePin(TRIG_PORT, TRIG_PIN, GPIO_PIN_RESET);
    
    // 2. 等待Echo变高（超时5ms）
    timeout = 0;
    while (HAL_GPIO_ReadPin(ECHO_PORT, ECHO_PIN) == GPIO_PIN_RESET) {
        delay_us(1);
        if (++timeout > 5000) return -1.0f;
    }
    
    // 3. 测量高电平宽度（超时30ms）
    timeout = 0;
    while (HAL_GPIO_ReadPin(ECHO_PORT, ECHO_PIN) == GPIO_PIN_SET) {
        delay_us(1);
        echo_time++;
        if (++timeout > 30000) return -1.0f;
    }
    
    // 4. 计算距离（单位cm）
    float distance = (echo_time * 0.0343f) / 2.0f;
    
    // 5. 范围过滤
    if (distance < 2.0f || distance > 400.0f) return -1.0f;

	  distance=distance*2.5;
	  distance = distance > 399 ? 399 : distance;		   
		return distance;
}
