#include "main.h"
#include "mqile.h"

//uint16_t  CUR_DNF = 410;         //Digital Noise Floor
Array MQser={{0},0};


uint16_t TESTADC;
float Get_MQseries_level(void)
{
	float adc1;
	float result;
    adc1 = Get_ADC_B1()*99/4096;;  
    result = adc1 >= 99? 99: adc1;
//		result = Wavefiltering1(result, &MQser, 20); // ÂË²¨º¯Êı,×î´ó50  

    return result;
}	

