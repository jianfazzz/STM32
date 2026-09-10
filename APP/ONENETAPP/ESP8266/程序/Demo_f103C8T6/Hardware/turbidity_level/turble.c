#include "main.h"
#include "turble.h"

uint16_t  CUR_DNF = 410;         //Digital Noise Floor
Array tur1={{0},0};



float Get_turbidty_level(void)
{
	float adc1;
	float tempV;
	float result;

	adc1 = Get_ADC_B1()*0.281982421875f;
	tempV = adc1 >= 999 ? 0 : 999 - adc1;	
	result = Wavefiltering1(tempV, &tur1, 10); // ÂË²¨º¯Êı
	return result;
}	
