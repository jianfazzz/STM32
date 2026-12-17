#include "main.h"
#include "hx711.h"

//int32_t HX711_OFFSET = 


//0x0006C078;
//float HX711_SCALE = 421.179993;
int32_t HX711_OFFSET=399503;
float HX711_SCALE =381.299988;


void HX711_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;

	HX711_SCK_GPIO_CLK_ENABLE();
	GPIO_InitStruct.Pin = HX711_SCK_GPIO_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(HX711_SCK_GPIO_PORT, &GPIO_InitStruct);
	
	HX711_DI_GPIO_CLK_ENABLE();
	GPIO_InitStruct.Pin = HX711_DI_GPIO_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	HAL_GPIO_Init(HX711_DI_GPIO_PORT, &GPIO_InitStruct);
	
	   // 初始状态
    HX711_SCK(Hi);
    delay_us(100);
    HX711_SCK(Lo);
    
    // 等待芯片准备好
    while(HX711_DI);
    
    // 首次读取丢弃(可能不稳定)
    HX711_Read();
}

// 读取HX711数据
int32_t HX711_Read(void)
{
    int32_t data = 0;
    
    // 等待数据准备好
    while(HX711_DI);
        
    // 读取24位数据
    for(uint8_t i = 0; i < 24; i++)
    {
        HX711_SCK(Hi);
        delay_us(Hi);
        data <<= 1;
        if(HX711_DI)
        {
            data++;
        }
        HX711_SCK(Lo);
        delay_us(1);
    }
    
    // 第25个脉冲选择通道和增益
    // 这里选择通道A，增益128
    for(uint8_t i = 0; i < 1; i++)
    {
        HX711_SCK(Hi);
        delay_us(1);
        HX711_SCK(Lo);
        delay_us(1);
    }
       
    // 扩展符号位到32位
    if(data & 0x800000)
    {
        data |= 0xFF000000;
    }
    
    return data;
}


// 多次读取取平均值
int32_t HX711_Read_Average(uint8_t times)
{
    int32_t sum = 0;
    for(uint8_t i = 0; i < times; i++)
    {
        sum += HX711_Read();
    }
    return sum / times;
}

// 获取称重值(需要校准)
float HX711_Get_Weight(uint8_t times)
{
    int32_t adc_value = HX711_Read_Average(times);
    float Weight = (adc_value - HX711_OFFSET) / HX711_SCALE;
    return Weight;
}

// 校准函数(需要已知重量)
void HX711_Calibration(float known_weight)
{
    int32_t offset = HX711_Read_Average(10);  // 空载时的ADC值
    int32_t adc_value = HX711_Read_Average(10); // 加载已知重量后的ADC值
    
    HX711_OFFSET = offset;
			HAL_Delay(5000);
    HX711_SCALE = (adc_value - offset) / known_weight;
}

float weight;
void test_hx711(void)
{
//	   // 初始化HX711
//    HX711_Init();
//    
//    // 校准(需要放置已知重量)
//    HX711_Calibration(100.0); // 例如放置100g砝码
	  weight = HX711_Get_Weight(5);
	
}	