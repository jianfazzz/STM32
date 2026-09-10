#include "HC_SR04.h"


static uint32_t hc_sr04_ticks_per_us; 


static void DWT_Delay_us(uint32_t us)
{
    uint32_t start = DWT->CYCCNT;
    uint32_t ticks = us * hc_sr04_ticks_per_us;
    while ((DWT->CYCCNT - start) < ticks);
}


static uint32_t DWT_GetElapsedUs(uint32_t start_tick)
{
    return (DWT->CYCCNT - start_tick) / hc_sr04_ticks_per_us;
}


void HC_SR04_Init(void)
{
		GPIO_InitTypeDef GPIO_InitStruct = {0};

		__HAL_RCC_GPIOA_CLK_ENABLE();


		HAL_GPIO_WritePin(GPIOA, Triq_Pin, GPIO_PIN_RESET);

		GPIO_InitStruct.Pin = Triq_Pin;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
		HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);


		GPIO_InitStruct.Pin = Echo_Pin;
		GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
		GPIO_InitStruct.Pull = GPIO_PULLDOWN;
		HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

		CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
		DWT->CYCCNT   = 0;
		DWT->CTRL    |= DWT_CTRL_CYCCNTENA_Msk;


		hc_sr04_ticks_per_us = SystemCoreClock / 1000000U;
}

void HC_SR04_Trigger(void)
{

    HAL_GPIO_WritePin(Triq_GPIO_Port, Triq_Pin, GPIO_PIN_SET);
    DWT_Delay_us(HC_SR04_TRIGGER_PULSE_US);
    HAL_GPIO_WritePin(Triq_GPIO_Port, Triq_Pin, GPIO_PIN_RESET);
}

HC_SR04_Status_t HC_SR04_ReadPulse(uint32_t *pulse_us)
{
    uint32_t start_tick;
    uint32_t elapsed = 0;

    *pulse_us = 0;

    start_tick = DWT->CYCCNT;
    while (HAL_GPIO_ReadPin(Echo_GPIO_Port, Echo_Pin) == GPIO_PIN_RESET)
    {
        elapsed = DWT_GetElapsedUs(start_tick);
        if (elapsed > HC_SR04_TIMEOUT_US)
        {
            return HC_SR04_NO_ECHO;
        }
    }

    start_tick = DWT->CYCCNT;

    while (HAL_GPIO_ReadPin(Echo_GPIO_Port, Echo_Pin) == GPIO_PIN_SET)
    {
        elapsed = DWT_GetElapsedUs(start_tick);
        if (elapsed > HC_SR04_TIMEOUT_US)
        {
            return HC_SR04_TIMEOUT;
        }
    }

    *pulse_us = DWT_GetElapsedUs(start_tick);

    return HC_SR04_OK;
}

HC_SR04_Status_t HC_SR04_GetDistance(float *distance_cm)
{
    uint32_t pulse_us;
    HC_SR04_Status_t status;

    HC_SR04_Trigger();

    status = HC_SR04_ReadPulse(&pulse_us);
    if (status != HC_SR04_OK)
    {
        *distance_cm = 0.0f;
        return status;
    }

    *distance_cm = (float)pulse_us * HC_SR04_SOUND_SPEED_CM_US / 2.0f;

    return HC_SR04_OK;
}
