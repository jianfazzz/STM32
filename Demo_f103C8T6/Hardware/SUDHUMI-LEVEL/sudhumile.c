#include "main.h"
#include "sudhumile.h"

//uint16_t  CUR_DNF = 410;         //Digital Noise Floor
Array subhumi={{0},0};



#define DRY_ADC_VALUE     4096.0f  // 完全干燥时的ADC值
#define WET_ADC_VALUE     2300.0f  // 完全湿润时的ADC值


float Get_Sudhumidity_level(void) 
{
    float adc1 = Get_ADC_B0();
    adc1 = (adc1 > DRY_ADC_VALUE) ? DRY_ADC_VALUE : adc1;
    adc1 = (adc1 < WET_ADC_VALUE) ? WET_ADC_VALUE : adc1;
    
    float humidity = 100.0f - ((adc1 - WET_ADC_VALUE) / (DRY_ADC_VALUE - WET_ADC_VALUE)) * 100.0f;
    
    // 3. 限幅确保结果在0~100%范围内（冗余保护）
    humidity = (humidity > 100.0f) ? 100.0f : humidity;
    humidity = (humidity < 0.0f) ? 0.0f : humidity;
    
    // 4. 滤波处理（假设Wavefiltering1是移动平均滤波）
    uint8_t result;
    result = Wavefiltering1(humidity, &subhumi, 20);
    
    return result;
}
