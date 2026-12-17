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



uint8_t temp,waterlevel,tempMin = 15,waterlevelMin = 20;

uint8_t key_num[4];
uint8_t Key_num[4];

uint8_t keyNum[4],setn = 0,mode = 0;
uint8_t HOUR = 8,MIN = 0,SEC = 0;

uint8_t manuShowDevice = 0,buyang = 0,bushui = 0,jiare = 0,weishi = 0;

void KeyScanHandle(void)  //按键扫描
{
	 if(keyNum[0] == 1) //设置键
	 {
		HAL_Delay(50);
		if(keyNum[0] == 1)
		{
			
			if (mode)//模式下切换当前控制的设备，自动模式下设置阈值
			{
				manuShowDevice++;
				if(manuShowDevice > 3)manuShowDevice=0;
			}else{
				setn ++;
				if(setn <= 10)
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
			if(setn == 1 && mode == 1)
			{
				switch (manuShowDevice)
				{
					case 0:
						weishi = !weishi;//喂食
						break;
					case 1:
						buyang = !buyang;//补氧
						break;
					case 2:
						bushui = !bushui;//补水
						break;
					case 3:
						jiare = !jiare;//加热
						break;
					default:
						break;
				}
			}		
			if(setn == 2)//设置星期
			{
					SysDate.week ++;
					if(SysDate.week == 8)SysDate.week=1;
					DS1302_DateSet(&SysDate);//设置时间
			}
			if(setn == 3)//设置时
			{
					SysDate.hour ++;
					if(SysDate.hour == 24)SysDate.hour=0;
					DS1302_DateSet(&SysDate);//设置时间
			}
			if(setn == 4)//设置分
			{
					SysDate.min ++;
					if(SysDate.min == 60)SysDate.min=0;
					DS1302_DateSet(&SysDate);//设置时间
			}
			if(setn == 5)//设置秒
			{
					SysDate.sec ++;
					if(SysDate.sec == 60)SysDate.sec=0;
					DS1302_DateSet(&SysDate);//设置时间
			}
			if(setn == 6 && tempMin < 99)tempMin+=1;
			if(setn == 7 && waterlevelMin < 99)waterlevelMin+=1;
			if(setn == 8 && HOUR < 24)HOUR++;		
			if(setn == 9 && MIN < 60)MIN++;	
			if(setn == 10 && SEC < 60)SEC++;							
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
				if(setn == 2)//设置星期
				{
					if(SysDate.week == 1)SysDate.week=8;
					SysDate.week --;
					DS1302_DateSet(&SysDate);
				}
				if(setn == 3)//设置时
				{
					if(SysDate.hour == 0)SysDate.hour=24;
					SysDate.hour --;
					DS1302_DateSet(&SysDate);
				}
				if(setn == 4)//设置分
				{
					if(SysDate.min == 0)SysDate.min=60;
					SysDate.min --;
					DS1302_DateSet(&SysDate);
				}
				if(setn == 5)//设置秒
				{
					if(SysDate.sec == 0)SysDate.sec=60;
					SysDate.sec --;
					DS1302_DateSet(&SysDate);
				}
				if(setn == 6 && tempMin > 0)tempMin-=1;
				if(setn == 7 && waterlevelMin > 0)waterlevelMin-=1;
				if(setn == 8 && HOUR > 0)HOUR--;	
				if(setn == 9 && MIN > 0)MIN--;	
				if(setn == 10 && SEC > 0)SEC--;					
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
	 // Process_Button_Events();
#endif	
}	



char display[16];//显示存储数组

void Display(void)
{
		u8 i;
		temp = DS18B20_Get_Temp()/10;
		waterlevel = Get_MQseries_level();	
	
		for(i=0;i<2;i++)OLED_ShowCN(i*16+0,0,i+0,0);//显示中文：水温		
		for(i=0;i<2;i++)OLED_ShowCN(i*16+0,2,i+2,0);//显示中文：水位		
		for(i=0;i<2;i++)OLED_ShowCN(i*16+0,6,i+4,0);//显示中文：模式
		OLED_ShowChar(32,6,':',2,0);
	
		sprintf(display,":%2d",temp);
		OLED_ShowStr(32,0,(uint8_t *)display,2,0);
		OLED_ShowCentigrade(56,0);	
		sprintf(display,":%02d%%",waterlevel);
		OLED_ShowStr(32,2,(u8 *)display,2,0);	
	
		if(mode == 0)
		{
			for(i=0;i<2;i++)OLED_ShowCN(i*16+40,6,i+6,0);//显示中文：自动
			OLED_ShowStr(80,6,(uint8_t *)"    ",2,0);
		}else if(mode == 1){
			for(i=0;i<2;i++)OLED_ShowCN(i*16+40,6,i+8,0);//显示中文：手动
			switch (manuShowDevice)
			{
			case 0:
				for(i=0;i<2;i++)OLED_ShowCN(i*16+80,6,i+10,0);//显示中文：喂食
				break;
			case 1:
				for(i=0;i<2;i++)OLED_ShowCN(i*16+80,6,i+12,0);//显示中文：补氧
				break;
			case 2:
				for(i=0;i<2;i++)OLED_ShowCN(i*16+80,6,i+14,0);//显示中文：补水
				break;
			case 3:
				for(i=0;i<2;i++)OLED_ShowCN(i*16+80,6,i+16,0);//显示中文：加热
				break;
			default:
				break;
			}
		}
		
		if(temp < tempMin)
		{
			OLED_ShowStr(40, 0,(uint8_t *)"    ", 2,0);
		}
		if(waterlevel < waterlevelMin)
		{
			OLED_ShowStr(40, 2,(uint8_t *)"    ", 2,0);
		}
}
void DISplaysetvalue(void)
{
	u8 i;
	if(setn == 6) 
		{
			for(i=0;i<2;i++)OLED_ShowCN(i*16+0,0,i+18,0);//显示中文：设置温度下限

			sprintf(display,"%2d",tempMin); 
			OLED_ShowStr(40, 6,(uint8_t *)display, 2,0);
			OLED_ShowCentigrade(56,6);		
    }		
	if(setn == 7) 
		{
			for(i=0;i<2;i++)OLED_ShowCN(i*16+0,0,i+24,0);//显示中文：设置水位下限

			sprintf(display,"%2d %%",waterlevelMin); 
			OLED_ShowStr(40, 6,(uint8_t *)display, 2,0);	
    }		
		
		else if(setn == 8) 
		{
			for(i=0;i<2;i++)OLED_ShowCN(i*16+0,0,i+30,0);//显示中文：设置喂食时间
			
			sprintf(display,"%02d",HOUR); 
			OLED_ShowStr(0, 3,(u8 *)display, 2,1);
		
			OLED_ShowChar(16, 3,':', 2, 0);
		
			sprintf(display,"%02d",MIN); 
			OLED_ShowStr(24, 3,(u8 *)display, 2,0);
		
			OLED_ShowChar(40, 3,':', 2, 0);
		
			sprintf(display,"%02d",SEC); 
			OLED_ShowStr(48, 3,(u8 *)display, 2,0);
    }else if(setn == 9)
		{	
			for(i=0;i<2;i++)OLED_ShowCN(i*16+0,0,i+5,0);//显示中文：设置喂食时间
			sprintf(display,"%02d",HOUR); 
			OLED_ShowStr(0, 3,(u8 *)display, 2,0);
		
			OLED_ShowChar(16, 3,':', 2, 0);
		
			sprintf(display,"%02d",MIN); 
			OLED_ShowStr(24, 3,(u8 *)display, 2,1);
		
			OLED_ShowChar(40, 3,':', 2, 0);
		
			sprintf(display,"%02d",SEC); 
			OLED_ShowStr(48, 3,(u8 *)display, 2,0);
		}	else if(setn == 10)
		{	
			for(i=0;i<2;i++)OLED_ShowCN(i*16+0,0,i+5,0);//显示中文：设置喂食时间
			sprintf(display,"%02d",HOUR); 
			OLED_ShowStr(0, 3,(u8 *)display, 2,0);
		
			OLED_ShowChar(16, 3,':', 2, 0);
		
			sprintf(display,"%02d",MIN); 
			OLED_ShowStr(24, 3,(u8 *)display, 2,0);
		
			OLED_ShowChar(40, 3,':', 2, 0);
		
			sprintf(display,"%02d",SEC); 
			OLED_ShowStr(48, 3,(u8 *)display, 2,1);
		}
}

void CotorFun(void)
{	
	if(mode == 0){
		if(temp < tempMin){
				RELAY4(ON);//加热
			}else{
				RELAY4(OFF);
			}
		if(waterlevel < waterlevelMin){
			RELAY(ON);//补水
		}else{
			RELAY(OFF);
		}
		if((SysDate.hour * 3600 + SysDate.min * 60 + SysDate.sec)>(HOUR * 3600 + MIN * 60 + SEC)
			&&(SysDate.hour * 3600 + SysDate.min * 60 + SysDate.sec)<(HOUR * 3600 + MIN * 60 + SEC+5)){
			PWM_Val = 15;
		}else{
			PWM_Val = 5;
		}
	}else{
		if(jiare){//加热
			RELAY4(ON);
		}else{
			RELAY4(OFF);
		}
		if(bushui){//补水
			RELAY(ON);
		}else{
			RELAY(OFF);
		}
		if(buyang){//补氧
			RELAY1(ON);
		}else{
			RELAY1(OFF);
		}
		if(weishi){//喂食
			PWM_Val = 15;
		}else{
			PWM_Val = 5;
		}
	}

}
void DisplayTime(void)//显示时间函数
{
	  unsigned char i=0,x=0;
	  u16 year_temp;
	
	  if(setn==1)DS1302_DateRead(&SysDate);//读时间
	  year_temp=2000+SysDate.year;
	  if(setn<6)
		{
	  
	  OLED_ShowCN(i*16+88,0,36,setn+1-2);//测试显示中文：周
	  switch(SysDate.week)
    {
    case 1: 
			  OLED_ShowCN(i*16+104,0,37,setn+1-2);//测试显示中文：一
        break;

    case 2: 
			  OLED_ShowCN(i*16+104,0,38,setn+1-2);//测试显示中文：二
        break;

    case 3: 
			  OLED_ShowCN(i*16+104,0,39,setn+1-2);//测试显示中文：三
        break;

    case 4: 
			  OLED_ShowCN(i*16+104,0,40,setn+1-2);//测试显示中文：四
        break;

    case 5: 
			  OLED_ShowCN(i*16+104,0,i+41,setn+1-2);//测试显示中文：五
        break;

    case 6: 
			  OLED_ShowCN(i*16+104,0,42,setn+1-2);//测试显示中文：六
        break;

    case 7: 
			  OLED_ShowCN(i*16+104,0,43,setn+1-2);//测试显示中文：日
        break;
    }
    x=0;
		
	  OLED_ShowChar((x++)*8,0,SysDate.hour/10+'0',2,setn+1-3);
	  OLED_ShowChar((x++)*8,0,SysDate.hour%10+'0',2,setn+1-3);
	  OLED_ShowChar((x++)*8,0,':',2,0);
	  OLED_ShowChar((x++)*8,0,SysDate.min/10+'0',2,setn+1-4);
	  OLED_ShowChar((x++)*8,0,SysDate.min%10+'0',2,setn+1-4);
	  OLED_ShowChar((x++)*8,0,':',2,0);
	  OLED_ShowChar((x++)*8,0,SysDate.sec/10+'0',2,setn+1-5);
	  OLED_ShowChar((x++)*8,0,SysDate.sec%10+'0',2,setn+1-5);
	}
}
