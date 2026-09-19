#include "main.h"
#include "keypad.h"





#if(button_Set)


/**
 * @brief       按键初始化函数
 * @param       无
 * @retval      无
 */
void KEY_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    KEY0_GPIO_CLK_ENABLE();                                     /* KEY0时钟使能 */
    KEY1_GPIO_CLK_ENABLE();                                     /* KEY1时钟使能 */
    KEY2_GPIO_CLK_ENABLE();                                     /* KEY1时钟使能 */
    WOTER_GPIO_CLK_ENABLE();                                     /* KEY1时钟使能 */
//		Judge_GPIO_CLK_ENABLE();                                    /* 时钟使能 */
	
	
    GPIO_InitStruct.Pin = KEY0_GPIO_PIN;                       /* KEY0引脚 */
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;                    /* 输入 */
    GPIO_InitStruct.Pull = GPIO_PULLUP;                        /* 上拉 */
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;              /* 高速 */
    HAL_GPIO_Init(KEY0_GPIO_PORT, &GPIO_InitStruct);           /* KEY0引脚模式设置,上拉输入 */

    GPIO_InitStruct.Pin = KEY1_GPIO_PIN;                       /* KEY1引脚 */
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;                    /* 输入 */
    GPIO_InitStruct.Pull = GPIO_PULLUP;                        /* 上拉 */
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;              /* 高速 */
    HAL_GPIO_Init(KEY1_GPIO_PORT, &GPIO_InitStruct);           /* KEY1引脚模式设置,上拉输入 */

    GPIO_InitStruct.Pin = KEY2_GPIO_PIN;                       /* KEY1引脚 */
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;                    /* 输入 */
    GPIO_InitStruct.Pull = GPIO_PULLUP;                        /* 上拉 */
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;              /* 高速 */
    HAL_GPIO_Init(KEY2_GPIO_PORT, &GPIO_InitStruct);           /* KEY1引脚模式设置,上拉输入 */	

    GPIO_InitStruct.Pin = WOTER_GPIO_PIN;                       /* KEY1引脚 */
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;                    /* 输入 */
    GPIO_InitStruct.Pull = GPIO_PULLUP;                        /* 上拉 */
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;              /* 高速 */
    HAL_GPIO_Init(WOTER_GPIO_PORT, &GPIO_InitStruct);           /* KEY1引脚模式设置,上拉输入 */	
		
		
//    GPIO_InitStruct.Pin = WKUP_GPIO_PIN;                       /* WKUP引脚 */
//    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;                    /* 输入 */
//    GPIO_InitStruct.Pull = GPIO_PULLDOWN;                      /* 下拉 */
//    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;              /* 高速 */
//    HAL_GPIO_Init(WKUP_GPIO_PORT, &GPIO_InitStruct);           /* WKUP引脚模式设置,下拉输入 */

}




uint8_t keyNum[4],setn = 0,mode = 0;
uint16_t distance1,distance2,distance3,distanceMin = 20,dis;

char display[16];//显示存储数组
uint8_t data_index = 0;
char str[50];


void KeyScanHandle(void)  //按键扫描
{

	 if(keyNum[0] == 1) //设置键
	 {
		HAL_Delay(100);
		if(keyNum[0] == 1)
		{
				setn ++;
				if(setn <= 2)
				{
					OLED_CLS();
					DISplaysetvalue();
				}else{
					setn = 1;
					OLED_CLS();
				}
			keyNum[0] = 0;
		}
	 }
	 if(keyNum[1] == 1) 
	 {
		HAL_Delay(100);
		if(keyNum[1] == 1)
		{	
			if(setn == 2 )distanceMin=distanceMin+1;
				DISplaysetvalue();   //显示设置值
				keyNum[1] = 0;
		}
	 }
	 if(keyNum[2] == 1) //减键
	 {
		HAL_Delay(100);
		if(keyNum[2] == 1){
			if(setn == 2 && distanceMin > 0)distanceMin=distanceMin-1;		
				DISplaysetvalue();
				keyNum[2] = 0;
		}
	 }
}

void KeyScan(void)//获取当前按键值
{
	keyNum[0] = 0;	
	keyNum[1] = 0;		
	keyNum[2] = 0;		
	if(KEY0 == 0)keyNum[0] = 1;
	if(KEY1 == 0)keyNum[1] = 1;
	if(KEY2 == 0)keyNum[2] = 1;
}
#endif


char str[50];
_Array ch2onum={{0},0};





void Display(void)
{	
	uint8_t i;
		distance1 = HCSR04_MeasureDistance(&hcsr04_1); //cm
		distance2 = HCSR04_MeasureDistance(&hcsr04_2); //cm
		distance3 = HCSR04_MeasureDistance(&hcsr04_3); //cm
	
		for(i=0;i<4;i++)OLED_ShowCN(i*16+0, 0, i+0, 0);//显示中文：前方距离
		for(i=0;i<4;i++)OLED_ShowCN(i*16+0, 2, i+4, 0);//显示中文：左侧距离
		for(i=0;i<4;i++)OLED_ShowCN(i*16+0, 4, i+8, 0);//显示中文：右侧距离
	
		sprintf(display,":%03d cm",distance1);
		OLED_ShowStr(64, 0, (uint8_t*)display, 2, 0);
		sprintf(display,":%03d cm",distance2);
		OLED_ShowStr(64, 2, (uint8_t*)display, 2, 0);
		sprintf(display,":%03d cm",distance3);
		OLED_ShowStr(64, 4, (uint8_t*)display, 2, 0);
	
				
}

void DISplaysetvalue(void){
	u8 i;
	if(setn == 2) 
	{
		for(i=0;i<6;i++)OLED_ShowCN(i*16+16,0,i+12,0);//显示中文：设置距离下限 
		sprintf(display,"%03d cm", distanceMin);
		OLED_ShowStr(32, 3, (u8 *)display, 2, 0);		
	}		

}

void CotorFun(void)
{	
	if( (distance2<distanceMin) || (distance1<distanceMin) || (distance3<distanceMin) ){
		BEEP_DOING();
	}
	
	if( (distance2<20) || (distance1<20) || (distance3<20) ){
		PWM_Val = 10;
	}
	if( (distance2<15) || (distance1<15) || (distance3<15) ){
		PWM_Val = 20;
	}
	if( (distance2<10) || (distance1<10) || (distance3<10) ){
		PWM_Val = 40;
	}
	if( (distance2<5) || (distance1<5) || (distance3<5) ){
		PWM_Val = 80;
	}
}



