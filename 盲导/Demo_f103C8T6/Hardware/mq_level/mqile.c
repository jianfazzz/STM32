#include "main.h"
#include "mqile.h"

//uint16_t  CUR_DNF = 410;         //Digital Noise Floor
Array MQser={{0},0};


//uint16_t TESTADC;
//float Get_MQseries_level(void)
//{
//	float adc1;
//	float result;
//    adc1 = Get_Adc1()*99/4096;;  
//    result = adc1 >= 99? 99: adc1;
////		result = Wavefiltering1(result, &MQser, 20); // 滤波函数,最大50  

//    return result;
//}	


//float Get_GAS_level(void)
//{
//	float adc2;
//	uint8_t result;
//    adc2 = Get_Adc1_PA6()*99/4096;;  
//    result = adc2 >= 99? 99: adc2;
//	//	result = Wavefiltering1(result, &MQser, 20); // 滤波函数,最大50  

//    return result;
//}	

float Get_LIGHT_level(void)
{
	float adc3;
	uint8_t result;
    adc3 = Get_Adc1_PA7()*99/4096;;  
    result = adc3 >= 99? 99: adc3;
	//	result = Wavefiltering1(result, &MQser, 20); // 滤波函数,最大50  

    return result;
}	
