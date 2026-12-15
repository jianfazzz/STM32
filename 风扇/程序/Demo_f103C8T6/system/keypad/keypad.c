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

    GPIO_InitStruct.Pin = HW1_GPIO_PIN;                       /* 红外1引脚 */
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;                    /* 输入 */
    GPIO_InitStruct.Pull = GPIO_PULLUP;                        /* 上拉 */
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;              /* 高速 */
    HAL_GPIO_Init(HW1_GPIO_PORT, &GPIO_InitStruct);           /* 红外1引脚模式设置,上拉输入 */
		
    GPIO_InitStruct.Pin = HW2_GPIO_PIN;                       /* 红外2引脚 */
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;                    /* 输入 */
    GPIO_InitStruct.Pull = GPIO_PULLUP;                        /* 上拉 */
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;              /* 高速 */
    HAL_GPIO_Init(HW2_GPIO_PORT, &GPIO_InitStruct);           /* 红外2引脚模式设置,上拉输入 */	
		
    GPIO_InitStruct.Pin = HW3_GPIO_PIN;                       /* 红外3引脚 */
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;                    /* 输入 */
    GPIO_InitStruct.Pull = GPIO_PULLUP;                        /* 上拉 */
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;              /* 高速 */
    HAL_GPIO_Init(HW3_GPIO_PORT, &GPIO_InitStruct);           /*红外3引脚模式设置,上拉输入 */			
}


uint8_t mode=0,mode1;
uint8_t temperature,tempMax=35 ,tempMin=25;

uint8_t keyNum[4],setn = 1;
uint16_t sensorFlag = 0,Sensor = 0;


void KeyScanHandle(void)  //按键扫描
{
	 if(keyNum[0] == 1) //设置键
	 {
		HAL_Delay(50);
		if(keyNum[0] == 1)
		{
			if(mode == 0)
			{				
				setn ++;
				if(setn <= 3)
				{
					OLED_CLS();//清屏
					DISplaysetvalue();
				}else{
					setn = 1;
					OLED_CLS();    //清屏
				}
			}
			keyNum[0] = 0;
		}
	 }
	 if(keyNum[1] == 1) //加键
	 {
		HAL_Delay(50);
		if(keyNum[1] == 1)
		{			
			if(setn == 2 && tempMax < 99)tempMax++;		
			if(setn == 3 && tempMin < tempMax-1)tempMin++;	
			if(mode == 1 ){
				if(mode1<3){
					mode1++;
				}else
				mode1=0;
			}	
				DISplaysetvalue();   //显示设置值
				keyNum[1] = 0;
		}
	 }
	 if(keyNum[2] == 1) //减键
	 {
		HAL_Delay(50);
		if(keyNum[2] == 1)
		{
				if(setn == 1)mode = !mode;
				if(setn == 2 && tempMax > tempMin+1)tempMax--;		
				if(setn == 3 && tempMin > 0)tempMin--;		
				
			DISplaysetvalue();
				keyNum[2] = 0;
		}
	 }
}

void KeyScan(void)//获取当前按键值
{
	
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


char display[16];//显示存储数组
uint8_t data_index = 0;
char str[50];
void Display(void)
{
	temperature=DS18B20_Get_Temp()/10;	
	uint8_t i;
	if(setn == 1)
	{	
		for(i=0;i<6;i++)OLED_ShowCN(i*16+0,0,i+76,0);//显示中文：
		for(i=0;i<2;i++)OLED_ShowCN(i*16+0,2,i+0,0);//显示中文：温度
		for(i=0;i<2;i++)OLED_ShowCN(i*16+0,4,i+15,0);//显示中文：模式
		for(i=0;i<2;i++)OLED_ShowCN(i*16+0,6,i+82,0);//显示中文：转速
		OLED_ShowChar(32,4,':',2,0);
		OLED_ShowChar(32,6,':',2,0);
		
		sprintf(display,":%02d",temperature);
		OLED_ShowStr(32,2,(uint8_t *)display,2,0);
		OLED_ShowCentigrade(56,2);
			
		if(mode == 0){
			if(HW1==0){
				OLED_DrawBMP(80, 4, 96, 8, 9);//人
			}else{
				mode1=0;
				OLED_ShowStr(80,4,(uint8_t *)"  ",2,0);
				OLED_ShowStr(80,6,(uint8_t *)"  ",2,0);
			}
			for(i=0;i<2;i++)OLED_ShowCN(i*16+40,4,i+17,0);//显示中文：自动
			switch(mode1){
			  case(0):OLED_ShowCN(40,6,32,0);OLED_ShowStr(96,6,(uint8_t *)"  ",2,0);break;//显示中文：关
				case(1):OLED_ShowCN(40,6,84,0);OLED_DrawBMP(96,6,112,8,2);break;//显示中文：低
				case(2):OLED_ShowCN(40,6,85,0);OLED_DrawBMP(96,6,112,8,2);break;//显示中文：中
				case(3):OLED_ShowCN(40,6,86,0);OLED_DrawBMP(96,6,112,8,2);break;//显示中文：高
			}
		}else{
			for(i=0;i<2;i++)OLED_ShowCN(i*16+40,4,i+19,0);//显示中文：手动
			switch(mode1){
			  case(0):OLED_ShowCN(40,6,32,0);OLED_ShowStr(96,6,(uint8_t *)"  ",2,0);break;//显示中文：关
				case(1):OLED_ShowCN(40,6,84,0);OLED_DrawBMP(96,6,112,8,2);break;//显示中文：低
				case(2):OLED_ShowCN(40,6,85,0);OLED_DrawBMP(96,6,112,8,2);break;//显示中文：中
				case(3):OLED_ShowCN(40,6,86,0);OLED_DrawBMP(96,6,112,8,2);break;//显示中文：高
			}			
		}



		
	}		
}


void DISplaysetvalue(void)
{
	uint8_t i;		
		if(setn == 2) 
		{
			for(i=0;i<2;i++)OLED_ShowCN(i*16+16,0,i+21,0);//显示中文：设置
			for(i=0;i<2;i++)OLED_ShowCN(i*16+48,0,i+0,0);//显示中文：温度
			for(i=0;i<2;i++)OLED_ShowCN(i*16+80,0,i+7,0);//显示中文：上限
			sprintf(display,"%02d",tempMax); 
			OLED_ShowStr(56, 3,(uint8_t *)display, 2,0);	
			OLED_ShowCentigrade(72,3);
    } 
		if(setn == 3)
		{	
			for(i=0;i<2;i++)OLED_ShowCN(i*16+16,0,i+21,0);//显示中文：设置
			for(i=0;i<2;i++)OLED_ShowCN(i*16+48,0,i+0,0);//显示中文：温度
			for(i=0;i<2;i++)OLED_ShowCN(i*16+80,0,i+9,0);//显示中文：下限
			sprintf(display,"%02d%%",tempMin); 
			OLED_ShowStr(56, 3,(uint8_t *)display, 2,0);	
		}
}

void CotorFun(void)
{	
	if(mode == 0){
		if(HW1==0){
			if(temperature<tempMin){
				PWM_Val = 0;
				mode1=0;
			}else if(temperature>tempMax){
				PWM_Val = 100;
				mode1=3;
			}else{
				PWM_Val = 75;
				mode1=2;
			}
		}	else{
				PWM_Val = 0;
		}
	}else{
		switch(mode1){
			case(0):PWM_Val = 0;break;
			case(1):PWM_Val = 60;break;
			case(2):PWM_Val = 80;break;
			case(3):PWM_Val = 100;break;
		}					
	}
}