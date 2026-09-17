#include "main.h"
#include "hx711.h"

//int32_t HX711_OFFSET = 0x0006C078;
//float HX711_SCALE = 435.179993;

int32_t HX711_OFFSET = -93077;
float HX711_SCALE = 412.170013;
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
	// 步骤1: 清空秤台
    LCD_ShowString(0, 0, "clear", WHITE, BLACK, 16, 0);
    HAL_Delay(3000);
    
    // 步骤2: 读取空载值
    LCD_ShowString(0, 16, "measure...", WHITE, BLACK, 16, 0);
    HX711_OFFSET = HX711_Read_Average(10);
    
    // 步骤3: 放置已知重量
    LCD_ShowString(0, 32, "weight", WHITE, BLACK, 16, 0);
    HAL_Delay(5000); // 等待5秒
    
    // 步骤4: 读取加载值并计算
    int32_t adc_value = HX711_Read_Average(10);
    HX711_SCALE = (adc_value - HX711_OFFSET) / known_weight;
    
    // 步骤5: 显示校准结果
    char str[30];
    sprintf(str, "offset: %ld", HX711_OFFSET);
    LCD_ShowString(0, 48, (uint8_t *)str, WHITE, BLACK, 16, 0);
    
    HAL_Delay(2000);
    sprintf(str, "scsle:%.6f", HX711_SCALE);
    LCD_ShowString(0, 64, (uint8_t *)str, WHITE, BLACK, 16, 0);
    
    HAL_Delay(2000);
    LCD_ShowString(0, 80, "ok!", WHITE, BLACK, 16, 0);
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