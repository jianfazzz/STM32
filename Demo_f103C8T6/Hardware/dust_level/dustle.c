#include "main.h"
#include "dustle.h"	

float adc,adc1;
float PM_count=0;
float PM25_value;

float Get_dustlevel(void)
{
	PM25_LED_LO ;                 
	delay_us(280);                
	adc = Get_ADC_A1()*3.3/4095.0;
	Serial_Printf("ADC:%.1f\n\r",adc);		
	PM_count++;
	delay_us(40);                  //延时40us
	PM25_LED_Hi ;                   //PM2.5 LED灯拉高关闭
	adc1=adc1+adc;

	if(PM_count >= 5){
		PM_count = 0;                 //计数次数清零	 		 
		adc1 = adc1 / 5+0.8;    //取5次平均值	 
		Serial_Printf("ADCvalue:%.1f\n\r",adc1);		  
		PM25_value = (adc1*0.17-0.1)*1000;     //计算PM2.5值
		adc1 = 0;               
	}
	return PM25_value;              //返回PM2.5值	
}

void PM_init(void){
	
	GPIO_InitTypeDef GPIO_InitStruct;
	PM_GPIO_CLK_ENABLE();
	GPIO_InitStruct.Pin = PM_GPIO_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(PM_GPIO_PORT, &GPIO_InitStruct);
	
}

