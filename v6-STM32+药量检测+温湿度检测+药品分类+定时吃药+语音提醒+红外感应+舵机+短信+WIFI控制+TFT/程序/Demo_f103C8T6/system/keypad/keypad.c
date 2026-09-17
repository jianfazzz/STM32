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
	

uint8_t p_r = 0;			// 平年/润年  =0表示平年，=1表示润年

uint8_t clockHour1 = 8, clockMinu1 = 30, clockSec1 = 30; // 闹钟;
uint8_t clockHour2 = 12, clockMinu2 = 30, clockSec2 = 30; // 闹钟;
uint8_t clockHour3 = 18, clockMinu3 = 30, clockSec3 = 30; // 闹钟;
uint8_t keyNum[4],setn = 1;
uint8_t Flag_3s = 0,Flag_5s = 0,Flag_10s = 0;
uint8_t warningFlag = 0;
uint8_t temperature,hum;
uint16_t weightMin = 10;
uint16_t AhumMax = 60,BhumMax = 65,ChumMax = 70,DhumMax = 75;
uint16_t Anum = 4,Bnum = 3,Cnum = 2,Dnum = 1;
extern char phoneNumber[];
uint8_t phoneNumIndex = 1,sendMessageFlag = 0;
uint16_t data_index = 0;
char str[50];
void KeyScanHandle(void)  //按键扫描
{
	 if(keyNum[0] == 1) //设置键
	 {
		HAL_Delay(50);
		if(keyNum[0] == 1)
		{
			setn ++;
			if(setn <= 27)
			{
				if(setn == 9 || setn == 12 || setn == 15 || setn == 18 || setn == 22 || setn == 26 || setn == 27)	
					LCD_Fill(0,0,LCD_W,LCD_H,BLACK);//清屏
				DISplaysetvalue();
			}else{
				setn = 1;
				LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
			}
			keyNum[0] = 0;
		}
	 }
	 if(keyNum[1] == 1) //加键
	 {
		HAL_Delay(50);
		if(keyNum[1] == 1)
		{
			if(setn == 2)//设置年
				{
						SysDate.year ++;
						if(SysDate.year == 100)SysDate.year=0;
						DS1302_DateSet(&SysDate);//设置时间
				}
			if(setn == 3)//设置月
			{
					SysDate.mon ++;
					if(SysDate.mon == 13)SysDate.mon = 1;
					if((SysDate.mon==4)||(SysDate.mon==6)||(SysDate.mon==9)||(SysDate.mon==11))
					{
							if(SysDate.day>30)SysDate.day=1;
					}
					else
					{
							if(SysDate.mon==2)
							{
									if(p_r==1)
									{
											if(SysDate.day>29)
													SysDate.day=1;
									}
									else
									{
											if(SysDate.day>28)
													SysDate.day=1;
									}
							}
					}
					DS1302_DateSet(&SysDate);//设置时间
			}
			if(setn == 4)//设置日
			{
					SysDate.day ++;
					if((SysDate.mon==1)||(SysDate.mon==3)||(SysDate.mon==5)||(SysDate.mon==7)||(SysDate.mon==8)||(SysDate.mon==10)||(SysDate.mon==12))//大月
					{
							if(SysDate.day==32)//最大31天
									SysDate.day=1;//从1开始
					}
					else
					{
							if(SysDate.mon==2)//二月份
							{
									if(p_r==1)//闰年
									{
											if(SysDate.day==30)//最大29天
													SysDate.day=1;
									}
									else
									{
											if(SysDate.day==29)//最大28天
													SysDate.day=1;
									}
							}
							else
							{
									if(SysDate.day==31)//最大30天
											SysDate.day=1;
							}
					}
					DS1302_DateSet(&SysDate);//设置时间
			}
			if(setn == 5)//设置星期
			{
					SysDate.week ++;
					if(SysDate.week == 8)SysDate.week=1;
					DS1302_DateSet(&SysDate);//设置时间
			}
			if(setn == 6)//设置时
			{
					SysDate.hour ++;
					if(SysDate.hour == 24)SysDate.hour=0;
					DS1302_DateSet(&SysDate);//设置时间
			}
			if(setn == 7)//设置分
			{
					SysDate.min ++;
					if(SysDate.min == 60)SysDate.min=0;
					DS1302_DateSet(&SysDate);//设置时间
			}
			if(setn == 8)//设置秒
			{
					SysDate.sec ++;
					if(SysDate.sec == 60)SysDate.sec=0;
					DS1302_DateSet(&SysDate);//设置时间
			}
			if(setn == 9 && clockHour1 < 23)
			{
				clockHour1++;
			}
			if(setn == 10 && clockMinu1 < 59)
			{
				clockMinu1++;
			}
			if(setn == 11 && clockSec1 < 59)
			{
				clockSec1++;
			}
			if(setn == 12 && clockHour2 < 23)
			{
				clockHour2++;
			}
			if(setn == 13 && clockMinu2 < 59)
			{
				clockMinu2++;
			}
			if(setn == 14 && clockSec2 < 59)
			{
				clockSec2++;
			}
			if(setn == 15 && clockHour3 < 23)
			{
				clockHour3++;
			}
			if(setn == 16 && clockMinu3 < 59)
			{
				clockMinu3++;
			}
			if(setn == 17 && clockSec3 < 59)
			{
				clockSec3++;
			}
			if(setn == 18 && AhumMax < 99)AhumMax++;
			if(setn == 19 && BhumMax < 99)BhumMax++;
			if(setn == 20 && ChumMax < 99)ChumMax++;
			if(setn == 21 && DhumMax < 99)DhumMax++;
			if(setn == 22 && Anum < 99)Anum++;
			if(setn == 23 && Bnum < 99)Bnum++;
			if(setn == 24 && Cnum < 99)Cnum++;
			if(setn == 25 && Dnum < 99)Dnum++;
			if(setn == 26 && weightMin < 9999)weightMin++;
			if(setn == 27)
			{
				phoneNumber[phoneNumIndex] = phoneNumber[phoneNumIndex] < '9' ? phoneNumber[phoneNumIndex]+1 : '0';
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
			if(setn == 2)//设置年
			{
					if(SysDate.year == 0)SysDate.year=100;
					SysDate.year --;
					DS1302_DateSet(&SysDate);
			}
			if(setn == 3)//设置月
			{
					if(SysDate.mon == 1)SysDate.mon=13;
					SysDate.mon --;
					if((SysDate.mon==4)||(SysDate.mon==6)||(SysDate.mon==9)||(SysDate.mon==11))
					{
							if(SysDate.day>30)
									SysDate.day=1;
					}
					else
					{
							if(SysDate.mon==2)
							{
									if(p_r==1)
									{
											if(SysDate.day>29)
													SysDate.day=1;
									}
									else
									{
											if(SysDate.day>28)
													SysDate.day=1;
									}
							}
					}
					DS1302_DateSet(&SysDate);
			}
			if(setn == 4)//设置日
			{
					SysDate.day --;
					if((SysDate.mon==1)||(SysDate.mon==3)||(SysDate.mon==5)||(SysDate.mon==7)||(SysDate.mon==8)||(SysDate.mon==10)||(SysDate.mon==12))
					{
							if(SysDate.day==0)
									SysDate.day=31;
					}
					else
					{
							if(SysDate.mon==2)
							{
									if(p_r==1)
									{
											if(SysDate.day==0)
													SysDate.day=29;
									}
									else
									{
											if(SysDate.day==0)
													SysDate.day=28;
									}
							}
							else
							{
									if(SysDate.day==0)
											SysDate.day=30;
							}
					}
					DS1302_DateSet(&SysDate);
			}
			if(setn == 5)//设置星期
			{
					if(SysDate.week == 1)SysDate.week=8;
					SysDate.week --;
					DS1302_DateSet(&SysDate);
			}
			if(setn == 6)//设置时
			{
					if(SysDate.hour == 0)SysDate.hour=24;
					SysDate.hour --;
					DS1302_DateSet(&SysDate);
			}
			if(setn == 7)//设置分
			{
					if(SysDate.min == 0)SysDate.min=60;
					SysDate.min --;
					DS1302_DateSet(&SysDate);
			}
			if(setn == 8)//设置秒
			{
					if(SysDate.sec == 0)SysDate.sec=60;
					SysDate.sec --;
					DS1302_DateSet(&SysDate);
			}
			if(setn == 9 && clockHour1 > 0)
			{
				clockHour1--;
			}
			if(setn == 10 && clockMinu1 > 0)
			{
				clockMinu1--;
			}
			if(setn == 11 && clockSec1 > 0)
			{
				clockSec1--;
			}
			if(setn == 12 && clockHour2 > 0)
			{
				clockHour2--;
			}
			if(setn == 13 && clockMinu2 > 0)
			{
				clockMinu2--;
			}
			if(setn == 14 && clockSec2 > 0)
			{
				clockSec2--;
			}
			if(setn == 15 && clockHour3 > 0)
			{
				clockHour3--;
			}
			if(setn == 16 && clockMinu3 > 0)
			{
				clockMinu3--;
			}
			if(setn == 17 && clockSec3 > 0)
			{
				clockSec3--;
			}
			if(setn == 18 && AhumMax > 0)AhumMax--;
			if(setn == 19 && BhumMax > 0)BhumMax--;
			if(setn == 20 && ChumMax > 0)ChumMax--;
			if(setn == 21 && DhumMax > 0)DhumMax--;
			if(setn == 22 && Anum > 0)Anum--;
			if(setn == 23 && Bnum > 0)Bnum--;
			if(setn == 24 && Cnum > 0)Cnum--;
			if(setn == 25 && Dnum > 0)Dnum--;
			if(setn == 26 && weightMin > 0)weightMin--;
			if(setn == 27)
			{
				phoneNumIndex = phoneNumIndex < 10 ? phoneNumIndex+1 : 1;
			}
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



void Display(void)
{
		uint8_t i;
	if(setn == 1)
	{
		DHT11_ReadData(&dht11_dev1, &temperature,&hum);
		LCD_ShowChinese(32,32,"智能药盒",MAGENTA,BLACK,16,0);
		LCD_PicShow();
		
		weight = HX711_Get_Weight(5);
		if(weight < 0)weight = 0;
		
		LCD_Fill(0, 48, 64, 64, BLACK);
		sprintf(str, "%.1f", weight);
		LCD_ShowString(0, 48, (uint8_t *)str, YELLOW, BLACK, 16, 0);
		LCD_ShowChar(strlen(str) * 8, 48, 'g', YELLOW, BLACK, 16, 0);
	
		sprintf(str,"%dC",temperature);
		LCD_ShowString(64,48,(uint8_t *)str,YELLOW,BLACK,16,0);
		
		sprintf(str,"%02d%%", hum);
		LCD_ShowString(96,48,(uint8_t *)str,YELLOW,BLACK,16,0);
		
		sprintf(str,"A:%02d  B:%02d  C:%02d", Anum,Bnum,Cnum);
		LCD_ShowString(0,64,(uint8_t *)str,GREEN,BLACK,16,0);
		
		sprintf(str,"D:%02d",Dnum);
		LCD_ShowString(96,80,(uint8_t *)str,GREEN,BLACK,16,0);
	}

}
void DISplaysetvalue(void)
{
	uint8_t i;
	if(setn == 9 || setn == 10 || setn == 11)//设置闹钟
	{
		LCD_ShowChinese(8,0,"设置吃药时间早",BLUE,BLACK,16,0);

		sprintf(str,"%02d", clockHour1); 
		LCD_ShowString(32, 32, (uint8_t *)str, (setn == 9) ? GREEN : BLUE, BLACK, 16, 0);
	
		LCD_ShowChar(48,32,':',RED,BLACK,16,0);	
		
		sprintf(str,"%02d", clockMinu1); 
		LCD_ShowString(56, 32, (uint8_t *)str, (setn == 10) ? GREEN : BLUE, BLACK, 16, 0);

		LCD_ShowChar(72,32,':',RED,BLACK,16,0);

		sprintf(str,"%02d", clockSec1); 
		LCD_ShowString(80, 32, (uint8_t *)str, (setn == 11) ? GREEN : BLUE, BLACK, 16, 0);
	}
	if(setn == 12 || setn == 13 || setn == 14)//设置闹钟
	{
		LCD_ShowChinese(8,0,"设置吃药时间中",BLUE,BLACK,16,0);

		sprintf(str,"%02d", clockHour2); 
		LCD_ShowString(32, 32, (uint8_t *)str, (setn == 12) ? GREEN : BLUE, BLACK, 16, 0);
	
		LCD_ShowChar(48,32,':',RED,BLACK,16,0);	
		
		sprintf(str,"%02d", clockMinu2); 
		LCD_ShowString(56, 32, (uint8_t *)str, (setn == 13) ? GREEN : BLUE, BLACK, 16, 0);

		LCD_ShowChar(72,32,':',RED,BLACK,16,0);

		sprintf(str,"%02d", clockSec2); 
		LCD_ShowString(80, 32, (uint8_t *)str, (setn == 14) ? GREEN : BLUE, BLACK, 16, 0);
	}
	if(setn == 15 || setn == 16 || setn == 17)//设置闹钟
	{
		LCD_ShowChinese(8,0,"设置吃药时间晚",BLUE,BLACK,16,0);

		sprintf(str,"%02d", clockHour3); 
		LCD_ShowString(32, 32, (uint8_t *)str, (setn == 15) ? GREEN : BLUE, BLACK, 16, 0);
	
		LCD_ShowChar(48,32,':',RED,BLACK,16,0);	
		
		sprintf(str,"%02d", clockMinu3); 
		LCD_ShowString(56, 32, (uint8_t *)str, (setn == 16) ? GREEN : BLUE, BLACK, 16, 0);

		LCD_ShowChar(72,32,':',RED,BLACK,16,0);

		sprintf(str,"%02d", clockSec3); 
		LCD_ShowString(80, 32, (uint8_t *)str, (setn == 17) ? GREEN : BLUE, BLACK, 16, 0);
	}
	if(setn == 18 || setn == 19 || setn == 20  || setn == 21)
	{
		LCD_ShowChinese(16,0,"设置药品湿度",BLUE,BLACK,16,0);

		sprintf(str,"A:%02d%%", AhumMax); 
		LCD_ShowString(32, 32, (uint8_t *)str, (setn == 18) ? GREEN : BLUE, BLACK, 16, 0);
		
		sprintf(str,"B:%02d%%", BhumMax); 
		LCD_ShowString(32, 48, (uint8_t *)str, (setn == 19) ? GREEN : BLUE, BLACK, 16, 0);
		
		sprintf(str,"C:%02d%%", ChumMax); 
		LCD_ShowString(32, 64, (uint8_t *)str, (setn == 20) ? GREEN : BLUE, BLACK, 16, 0);
		
		sprintf(str,"D:%02d%%", DhumMax); 
		LCD_ShowString(32, 80, (uint8_t *)str, (setn == 21) ? GREEN : BLUE, BLACK, 16, 0);

	}
	if(setn == 22 || setn == 23 || setn == 24  || setn == 25)
	{
		LCD_ShowChinese(0,0,"设置药品服用数量",BLUE,BLACK,16,0);

		sprintf(str,"A:%02d", Anum); 
		LCD_ShowString(48, 32, (uint8_t *)str, (setn == 22) ? GREEN : BLUE, BLACK, 16, 0);
		
		sprintf(str,"B:%02d", Bnum); 
		LCD_ShowString(48, 48, (uint8_t *)str, (setn == 23) ? GREEN : BLUE, BLACK, 16, 0);
		
		sprintf(str,"C:%02d", Cnum); 
		LCD_ShowString(48, 64, (uint8_t *)str, (setn == 24) ? GREEN : BLUE, BLACK, 16, 0);
		
		sprintf(str,"D:%02d", Dnum); 
		LCD_ShowString(48, 80, (uint8_t *)str, (setn == 25) ? GREEN : BLUE, BLACK, 16, 0);

	}
	if(setn == 26)
	{
			LCD_ShowChinese(16, 0, "设置药品重量", BLUE, BLACK, 16, 0);
			sprintf(str,"%4dg", weightMin); 
			LCD_ShowString(32, 32, (uint8_t *)str, BLUE, BLACK, 16, 0);

	}
	if(setn == 27)
	{
			LCD_ShowChinese(32, 0, "设置号码", BLUE, BLACK, 16, 0);

			for(int i = 0; i < strlen(phoneNumber); i++) 
			{
					if(i == phoneNumIndex) 
					{
							LCD_ShowChar(24 + i * 8, 32, phoneNumber[i], GREEN, BLACK, 16, 0);
					}
					else 
					{
							LCD_ShowChar(24 + i * 8, 32, phoneNumber[i], BLUE, BLACK, 16, 0);
					}
			}
	}
}


void DisplayTime(void)//显示时间函数
{
	  unsigned char i=0,x=0;
	  uint16_t year_temp;
	
	  if(setn == 0 || setn==1)DS1302_DateRead(&SysDate);//读时间
	  year_temp=2000+SysDate.year;
		if((year_temp%400==0)||((year_temp%100!=0)&&(year_temp%4==0)))  //判断是否为闰年
				p_r=1;
		else
				p_r=0;
	  if(setn<9)
		{
			if(setn == 2)
			{
				LCD_ShowChar((x++)*8,0,'2',BLUE,BLACK,16,0);
				LCD_ShowChar((x++)*8,0,'0',BLUE,BLACK,16,0);
				LCD_ShowChar((x++)*8,0,SysDate.year/10+'0',BLUE,BLACK,16,0);
				LCD_ShowChar((x++)*8,0,SysDate.year%10+'0',BLUE,BLACK,16,0);
			}else{
				LCD_ShowChar((x++)*8,0,'2',RED,BLACK,16,0);
				LCD_ShowChar((x++)*8,0,'0',RED,BLACK,16,0);
				LCD_ShowChar((x++)*8,0,SysDate.year/10+'0',RED,BLACK,16,0);
				LCD_ShowChar((x++)*8,0,SysDate.year%10+'0',RED,BLACK,16,0);
			}
			LCD_ShowChar((x++)*8,0,'-',RED,BLACK,16,0);
			if(setn == 3)
			{
				LCD_ShowChar((x++)*8,0,SysDate.mon/10+'0',BLUE,BLACK,16,0);
				LCD_ShowChar((x++)*8,0,SysDate.mon%10+'0',BLUE,BLACK,16,0);
			}else{
				LCD_ShowChar((x++)*8,0,SysDate.mon/10+'0',RED,BLACK,16,0);
				LCD_ShowChar((x++)*8,0,SysDate.mon%10+'0',RED,BLACK,16,0);
			}
			LCD_ShowChar((x++)*8,0,'-',RED,BLACK,16,0);
			if(setn == 4)
			{
				LCD_ShowChar((x++)*8,0,SysDate.day/10+'0',BLUE,BLACK,16,0);
				LCD_ShowChar((x++)*8,0,SysDate.day%10+'0',BLUE,BLACK,16,0);
			}else{
				LCD_ShowChar((x++)*8,0,SysDate.day/10+'0',RED,BLACK,16,0);
				LCD_ShowChar((x++)*8,0,SysDate.day%10+'0',RED,BLACK,16,0);
			}
			switch(SysDate.week)
			{
				case 1: 
						if(setn == 5)
						{
							LCD_ShowChinese(88,0,"周一",BLUE,BLACK,16,0);
						}else{
							LCD_ShowChinese(88,0,"周一",RED,BLACK,16,0);
						}
						break;

				case 2: 
						if(setn == 5)
						{
							LCD_ShowChinese(88,0,"周二",BLUE,BLACK,16,0);
						}else{
							LCD_ShowChinese(88,0,"周二",RED,BLACK,16,0);
						}
						break;

				case 3: 
						if(setn == 5)
						{
							LCD_ShowChinese(88,0,"周三",BLUE,BLACK,16,0);
						}else{
							LCD_ShowChinese(88,0,"周三",RED,BLACK,16,0);
						}
						break;

				case 4: 
						if(setn == 5)
						{
							LCD_ShowChinese(88,0,"周四",BLUE,BLACK,16,0);
						}else{
							LCD_ShowChinese(88,0,"周四",RED,BLACK,16,0);
						}
						break;

				case 5: 
						if(setn == 5)
						{
							LCD_ShowChinese(88,0,"周五",BLUE,BLACK,16,0);
						}else{
							LCD_ShowChinese(88,0,"周五",RED,BLACK,16,0);
						}
						break;

				case 6: 
						if(setn == 5)
						{
							LCD_ShowChinese(88,0,"周六",BLUE,BLACK,16,0);
						}else{
							LCD_ShowChinese(88,0,"周六",RED,BLACK,16,0);
						}
						break;

				case 7: 
						if(setn == 5)
						{
							LCD_ShowChinese(88,0,"周日",BLUE,BLACK,16,0);
						}else{
							LCD_ShowChinese(88,0,"周日",RED,BLACK,16,0);
						}
						break;
			}
			x=0;
		
				if(setn == 6)
				{
					LCD_ShowChar((x++)*8,16,SysDate.hour/10+'0',BLUE,BLACK,16,0);
					LCD_ShowChar((x++)*8,16,SysDate.hour%10+'0',BLUE,BLACK,16,0);
				}else{
					LCD_ShowChar((x++)*8,16,SysDate.hour/10+'0',RED,BLACK,16,0);
					LCD_ShowChar((x++)*8,16,SysDate.hour%10+'0',RED,BLACK,16,0);
				}
				LCD_ShowChar((x++)*8,16,':',RED,BLACK,16,0);
				if(setn == 7)
				{
					LCD_ShowChar((x++)*8,16,SysDate.min/10+'0',BLUE,BLACK,16,0);
					LCD_ShowChar((x++)*8,16,SysDate.min%10+'0',BLUE,BLACK,16,0);
				}else{
					LCD_ShowChar((x++)*8,16,SysDate.min/10+'0',RED,BLACK,16,0);
					LCD_ShowChar((x++)*8,16,SysDate.min%10+'0',RED,BLACK,16,0);
				}
				LCD_ShowChar((x++)*8,16,':',RED,BLACK,16,0);
				if(setn == 8)
				{
					LCD_ShowChar((x++)*8,16,SysDate.sec/10+'0',BLUE,BLACK,16,0);
					LCD_ShowChar((x++)*8,16,SysDate.sec%10+'0',BLUE,BLACK,16,0);
				}else{
					LCD_ShowChar((x++)*8,16,SysDate.sec/10+'0',RED,BLACK,16,0);
					LCD_ShowChar((x++)*8,16,SysDate.sec%10+'0',RED,BLACK,16,0);
				}
	}
}




// 时间计算辅助函数（处理跨小时）
uint8_t shouldSendReminder(uint8_t alarmHour, uint8_t alarmMin, uint8_t alarmSec)
{
    uint8_t reminderHour = alarmHour;
    uint8_t reminderMin = alarmMin - 10;
    
    // 处理跨小时情况（如8:05 → 7:55）
    if (alarmMin < 10) {
        reminderHour = (alarmHour == 0) ? 23 : alarmHour - 1;
        reminderMin = 60 + (alarmMin - 10);
    }
    
    return (SysDate.hour == reminderHour && 
            SysDate.min == reminderMin && 
            SysDate.sec == alarmSec);
}

uint8_t medicineReminderActive = 0;  // 提醒状态标志：0-未激活，1-激活中
uint8_t smsSent1 = 0, smsSent2 = 0, smsSent3 = 0;
uint8_t medicineShortageFlag = 0;  // 缺药标志
uint32_t shortageAlertTime = 0;    // 缺药提醒时间戳
uint8_t shortageAlertActive = 0;   // 缺药提醒激活标志
uint8_t humidityAlertFlag = 0;      // 湿度警报标志
uint32_t humidityAlertTime = 0;     // 湿度警报时间戳
uint8_t humidityAlertActive = 0;    // 湿度警报激活标志


void CotorFun(void)
{	
	if(weight < weightMin || hum > AhumMax || hum > BhumMax || hum > ChumMax || hum > DhumMax)
		{
			warningFlag = weight < weightMin      ? warningFlag | (1 << 0) : warningFlag & ~(1 << 0);
			warningFlag = (hum > AhumMax || hum > BhumMax || hum > ChumMax || hum > DhumMax)                ? warningFlag | (1 << 1) : warningFlag & ~(1 << 1);
		}else{
			warningFlag = 0;
		}
		
	// ===== 1. 提前10分钟发送短信提醒 =====
    // 闹钟1提醒
    if (shouldSendReminder(clockHour1, clockMinu1, clockSec1) && !smsSent1) {
        AIR780E_senddata();		//发送短信
        smsSent1 = 1;
    }
    // 闹钟2提醒
    else if (shouldSendReminder(clockHour2, clockMinu2, clockSec2) && !smsSent2) {
        AIR780E_senddata();		//发送短信
        smsSent2 = 1;
    }
    // 闹钟3提醒
    else if (shouldSendReminder(clockHour3, clockMinu3, clockSec3) && !smsSent3) {
        AIR780E_senddata();		//发送短信
        smsSent3 = 1;
    }
		    // ===== 1. 药品重量不足检测 =====
		if (weight < weightMin && !shortageAlertActive) 
		{
				medicineShortageFlag = 1;
				shortageAlertActive = 1;
				shortageAlertTime = HAL_GetTick();
		}
		
		// 缺药语音提醒（每10秒提醒一次）
		if (medicineShortageFlag && shortageAlertActive) 
		{
				if (HAL_GetTick() - shortageAlertTime >= 10000) // 每10秒提醒一次
				{
						JQ8900PlayTrackNum(18);  // 播放"缺药请注意"语音
						shortageAlertTime = HAL_GetTick();
				}
		}
		
		// 药品补充后重置标志
		if (weight >= weightMin && medicineShortageFlag) 
		{
				medicineShortageFlag = 0;
				shortageAlertActive = 0;
				JQ8900PlayStop();  // 停止缺药提醒
		}
		
		 // 检查湿度是否超过任何阈值
    if ((hum > AhumMax || hum > BhumMax || hum > ChumMax || hum > DhumMax) && !humidityAlertActive) 
    {
        humidityAlertFlag = 1;
        humidityAlertActive = 1;
        humidityAlertTime = HAL_GetTick();
    }
    
    // 湿度超标语音提醒（每15秒提醒一次）
    if (humidityAlertFlag && humidityAlertActive) 
    {
        if (HAL_GetTick() - humidityAlertTime >= 15000) // 每15秒提醒一次
        {
            JQ8900PlayTrackNum(19);  // 播放"药品受潮请注意"语音
            humidityAlertTime = HAL_GetTick();
        }
    }
    
    // 湿度恢复正常后重置标志
    if ((hum <= AhumMax && hum <= BhumMax && hum <= ChumMax && hum <= DhumMax) && humidityAlertFlag) 
    {
        humidityAlertFlag = 0;
        humidityAlertActive = 0;
        JQ8900PlayStop();  // 停止湿度提醒
    }
		
		
	if ((SysDate.hour == clockHour1 && SysDate.min == clockMinu1 && SysDate.sec == clockSec1)
			|| (SysDate.hour == clockHour2 && SysDate.min == clockMinu2 && SysDate.sec == clockSec2)
		||(SysDate.hour == clockHour3 && SysDate.min == clockMinu3 && SysDate.sec == clockSec3))//定时时间到
		{
			smsSent1 = smsSent2 = smsSent3 = 0;  // 复位短信发送标志
			JQ8900PlayTrackNum(17);  // 播放语音:吃药时间到了
			HAL_Delay(1500);
			
			// 播放A药品数量

            JQ8900PlayTrackNum(20);  // "A药品"
            HAL_Delay(1200);
						JQ8900PlayNumber(Anum);  // 
						HAL_Delay(800);

        
        // 播放B药品数量
            JQ8900PlayTrackNum(21);  // "B药品"
            HAL_Delay(1200);
						JQ8900PlayNumber(Bnum);  // 
						HAL_Delay(800);
        
        // 播放C药品数量
            JQ8900PlayTrackNum(22);  // "C药品"
            HAL_Delay(1200);
						JQ8900PlayNumber(Cnum);  // 
						HAL_Delay(800);
						
        // 播放D药品数量
            JQ8900PlayTrackNum(23);  // "D药品"
            HAL_Delay(1200);
						JQ8900PlayNumber(Dnum);  //
						HAL_Delay(800);           
		}
		if (INFRA)  // 未检测到人
		{
				PWM_Val = 5;               // 舵机待机位置
		} 
		else  // 检测到人
		{
				PWM_Val = 15;                // 舵机转到出药位置
		}
}