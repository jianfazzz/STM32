#ifndef __ADC_h__
#define __ADC_h__

#include "main.h"



uint16_t map(float x,float in_min,float in_max,float out_min,float out_max);
void MX_ADC_Init(void);
void HAL_ADC_MspInit(ADC_HandleTypeDef* hadc);
uint16_t Get_Adc(void);
void Get_power(void);
uint16_t Get_Adc1_PA7(void);
uint16_t Get_Adc1_PA6(void);
uint16_t Get_Adc1_PA5(void);
uint16_t Get_Adc1_PA4(void);
uint16_t Get_Adc1(void);
void adc_channel_set(ADC_HandleTypeDef *adc_handle, uint32_t ch, uint32_t rank, uint32_t stime);
//uint16_t adc11_get_result(void);
//uint16_t adc12_get_result(void);
uint16_t Get_Adc2(void);

#endif





