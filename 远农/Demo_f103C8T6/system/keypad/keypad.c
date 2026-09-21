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
    KEY3_GPIO_CLK_ENABLE();                                     /* KEY1时钟使能 */
	
	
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

    GPIO_InitStruct.Pin = KEY3_GPIO_PIN;                       /* KEY1引脚 */
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;                    /* 输入 */
    GPIO_InitStruct.Pull = GPIO_PULLUP;                        /* 上拉 */
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;              /* 高速 */
    HAL_GPIO_Init(KEY3_GPIO_PORT, &GPIO_InitStruct);           /* KEY1引脚模式设置,上拉输入 */	
		
//    GPIO_InitStruct.Pin = WKUP_GPIO_PIN;                       /* WKUP引脚 */
//    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;                    /* 输入 */
//    GPIO_InitStruct.Pull = GPIO_PULLDOWN;                      /* 下拉 */
//    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;              /* 高速 */
//    HAL_GPIO_Init(WKUP_GPIO_PORT, &GPIO_InitStruct);           /* WKUP引脚模式设置,下拉输入 */

}


uint8_t temp,hum,tempMax = 35,humMax = 60;
uint16_t soil,soilMin = 30;

uint8_t warningFlag = 0;
uint8_t keyNum[4],setn = 1;
u8 device=0,fan = 0,water = 0;
u8 mode = 0;

void KeyScanHandle(void)  //按键扫描
{
	 if(keyNum[0] == 1) //设置键
	 {
		HAL_Delay(100);
		if(keyNum[0] == 1)
		{
			if(mode == 1)
			{
				device++;
				if(device > 1)device = 0;
			}else{
				setn ++;
				if(setn <= 4)
				{
					OLED_CLS();//清屏
					DISplaysetvalue();
				}else{
					setn = 1;
					OLED_CLS();//清屏
				}
			}
			keyNum[0] = 0;
		}
	
	 }
	 if(keyNum[1] == 1){
		HAL_Delay(100);
		if(keyNum[1] == 1)
		{
			if(setn == 1 && mode == 1){
				if(device){
					water=!water;
				}else{
					fan=!fan;
				}
			}
			if(setn == 2 && tempMax < 99)tempMax++;		
			if(setn == 3 && humMax < 99)humMax++;		
			if(setn == 4 && soilMin < 99)soilMin+=1;
			DISplaysetvalue();   //显示设置值
			keyNum[1] = 0;
		}
	 }
	 if(keyNum[2] == 1){
		HAL_Delay(100);
		if(keyNum[2] == 1)
		{
			if(setn == 1)mode = !mode;
			if(setn == 2 && tempMax > 0)tempMax--;		
			if(setn == 3 && humMax > 0)humMax--;	
			if(setn == 4 && soilMin > 0)soilMin-=1;	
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
	keyNum[3] = 0;
	if(KEY0 == 0)
	{
		keyNum[0] = 1;
	}
	if(KEY1 == 0)
	{
		keyNum[1] = 1;
	}
	if(KEY2 == 0)
	{
		keyNum[2]= 1;
	}
	if(KEY3 == 0)
	{
		keyNum[3]= 1;
	}
}
#endif




void Keypad_Handle(void)
{
#if(key_pad_Set)	
	Keypad_HandleKeyPress(Keypad_GetKey());	
#endif	
#if(button_Set)	
//	  Process_Button_Events();
#endif	
}	





uint8_t data_index = 0;
char display[50];

void Display(void)
{		
	uint8_t i;
	soil = Get_Sudhumidity_level();
	DHT11_ReadData(&dht11_dev1, &temp,&hum);
	
	for(i=0;i<3;i++)OLED_ShowCN(i*16+0,0,i+0,0);//显示中文：温湿度
	for(i=0;i<4;i++)OLED_ShowCN(i*16+0,2,i+3,0);//显示中文：土壤湿度
	for(i=0;i<2;i++)OLED_ShowCN(i*16+0,4,i+7,0);//显示中文：模式

	OLED_ShowChar(32,4,':',2,0);
	OLED_ShowChar(32,6,':',2,0);
	OLED_ShowChar(96,6,':',2,0);
		
	sprintf(display,":%02d",temp);
	OLED_ShowStr(48,0,(uint8_t*)display,2,0);
	OLED_ShowCentigrade(72,0);				
	
	sprintf(display,"%02d%%",hum);
	OLED_ShowStr(80,0,(uint8_t*)display,2,0);
	
	sprintf(display,":%02d%%",soil);
	OLED_ShowStr(64,2,(uint8_t*)display,2,0);
	
	if(mode){
		for(i=0;i<2;i++)OLED_ShowCN(i*16+40,4,i+9,0);//显示中文：手动
		if(device==1){
			for(i=0;i<2;i++)OLED_ShowCN(i*16+0,6,i+13,1);//显示中文：水泵
			for(i=0;i<2;i++)OLED_ShowCN(i*16+64,6,i+15,0);//显示中文：风扇
		}else{
			for(i=0;i<2;i++)OLED_ShowCN(i*16+0,6,i+13,0);//显示中文：水泵
			for(i=0;i<2;i++)OLED_ShowCN(i*16+64,6,i+15,1);//显示中文：风扇
		}	
	}else{
		for(i=0;i<2;i++)OLED_ShowCN(i*16+40,4,i+11,0);//显示中文：自动
		for(i=0;i<2;i++)OLED_ShowCN(i*16+0,6,i+13,0);//显示中文：水泵
		for(i=0;i<2;i++)OLED_ShowCN(i*16+64,6,i+15,0);//显示中文：风扇
	}
	
	if(water){
		for(i=0;i<1;i++)OLED_ShowCN(i*16+40,6,i+17,0);//显示中文：开
	}else{
		for(i=0;i<1;i++)OLED_ShowCN(i*16+40,6,i+18,0);//显示中文：关
	}
	
	if(fan){
		for(i=0;i<1;i++)OLED_ShowCN(i*16+104,6,i+17,0);//显示中文：开
	}else{
		for(i=0;i<1;i++)OLED_ShowCN(i*16+104,6,i+18,0);//显示中文：关
	}
}

void DISplaysetvalue(void)
{
	uint8_t i;
	if(setn == 2 ){	
		for(i=0;i<2;i++)OLED_ShowCN(i*16+32,0,i+19,0);//显示中文：设置
		for(i=0;i<2;i++)OLED_ShowCN(i*16+64,0,i+21,0);//显示中文：温度
							
		sprintf(display,"%02d%%",tempMax);
		OLED_ShowStr(48,4,(uint8_t*)display,2,0);	
		OLED_ShowCentigrade(64,4);
	}
	if(setn == 3 ){	
		for(i=0;i<2;i++)OLED_ShowCN(i*16+32,0,i+19,0);//显示中文：设置
		for(i=0;i<2;i++)OLED_ShowCN(i*16+64,0,i+23,0);//显示中文：湿度
							
		sprintf(display,"%02d%%",humMax);
		OLED_ShowStr(48,4,(uint8_t*)display,2,0);	
	}	
	if(setn == 4 ){	
		for(i=0;i<6;i++)OLED_ShowCN(i*16+16,0,i+25,0);//显示中文：设置土壤湿度						
		sprintf(display,"%02d%%",soilMin);
		OLED_ShowStr(48,4,(uint8_t*)display,2,0);	
	}		
}

void CotorFun(void)
{	
	if(soil < soilMin || temp > tempMax || hum > humMax){
		BEEP_DOING();
	} 
	if(mode){
		if(fan){
			RELAY1(ON);
		}else{
			RELAY1(OFF);
		}
		
		if(water){
			RELAY(ON);
		}else{
			RELAY(OFF);
		}
	}else{
		if(soil < soilMin){
			RELAY(ON);
		}else{
			RELAY(OFF);
		}
		if(temp > tempMax|| hum > humMax){
			RELAY1(ON);
		}else{
			RELAY1(OFF);
		}
	}
}
