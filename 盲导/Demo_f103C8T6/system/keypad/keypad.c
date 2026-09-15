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


// ===================== 移植语音环形排队队列 开始 =====================



extern int Flag_5s;//5秒定时标志（定时器1s累加，到4触发播报）
// ===================== 移植语音环形排队队列 结束 =====================

uint8_t keyNum[4],setn = 0,adxFlag = 0;
uint8_t warningFlag = 0,wifiFlag = 0;
uint16_t distance1,distance2,distance3,distanceMin = 7,dis;
uint16_t light,lightMax = 80;
uint16_t rain,rainMax = 30;
uint8_t MOT_flag=0,motorFlag = 0,mode = 0;
uint8_t Adxl345Flag = 0;

extern char phoneNumber[];
uint8_t phoneNumIndex = 1,sendMessageFlag = 0;
uint8_t smsSent = 0 ;  // 添加静态变量标记短信是否已发送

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
				if(setn <= 4)
				{
					LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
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
		HAL_Delay(100);
		if(keyNum[1] == 1)
		{		
			if(setn == 2 )distanceMin=distanceMin+1;
			if(setn == 3 && lightMax < 100)lightMax++;
			if(setn == 4){
				phoneNumber[phoneNumIndex] = phoneNumber[phoneNumIndex] < '9' ? phoneNumber[phoneNumIndex]+1 : '0';
			}			
				DISplaysetvalue();   //显示设置值
				keyNum[1] = 0;
		}
	 }
	 if(keyNum[2] == 1) //减键
	 {
		HAL_Delay(100);
		if(keyNum[2] == 1){
			if(setn == 1)
				{
			
				
					JQ8900PlayTrackNum(5);
				
				// 短信只发一次
					if (!smsSent) 
					{
					 AIR780E_senddata(); // 发短信
						smsSent = 1;
					}
				
			// 恢复正常
					
			smsSent = 0;
					
			}
			
		
		
		
			if(setn == 2 && distanceMin > 0)distanceMin=distanceMin-1;
			if(setn == 3 &&lightMax>0)lightMax--;
			if(setn == 4){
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
	
}
#endif


char str[50];
_Array ch2onum={{0},0};





void Display(void)
{	
	LCD_PicShow();
		if(setn == 1)
		{


		light = Get_LIGHT_level();	
//			dis = HCSR04_MeasureDistance();
//			distance=dis*2.5;
//			distance = distance > 150 ? 150 : distance;		
//	sprintf(str,"%02d%%", mpuFlag);
//	LCD_ShowString(40,32,(uint8_t *)str,GREEN,BLACK,16,0);
			
		distance1 = HCSR04_MeasureDistance(&hcsr04_1); //cm
		 distance2 = HCSR04_MeasureDistance(&hcsr04_2); //cm
		 distance3 = HCSR04_MeasureDistance(&hcsr04_3); //cm
		sprintf(str,"%02d:%02d:%02d",(My_Data.hour+8)%24,My_Data.minu,My_Data.sec);
		LCD_ShowString(32,0,(uint8_t *)str,YELLOW,BLACK,16,0);
		if (Save_Data.isParseData)
		{		
			LCD_ShowChinese(0,16,"经度",RED,BLACK,16,0);	
			sprintf(str,"%.6f",My_Data.longitude);
			LCD_ShowString(40,16,(uint8_t *)str,YELLOW,BLACK,16,0);
			
			LCD_ShowChinese(0,32,"纬度",RED,BLACK,16,0);	
			sprintf(str,"%.6f",My_Data.latitude);
			LCD_ShowString(40,32,(uint8_t *)str,YELLOW,BLACK,16,0);
		}	
			
		
		LCD_ShowChinese(0,48,"光线",RED,BLACK,16,0);	
		sprintf(str,":%02d%%",light);
		LCD_ShowString(32,48,(uint8_t *)str,MAGENTA,BLACK,16,0);
	
		LCD_ShowChinese(0,64,"右距",RED,BLACK,16,0);	
		sprintf(str,":%03dcm",distance1);
		LCD_ShowString(32,64,(uint8_t *)str,MAGENTA,BLACK,16,0);
		
		LCD_ShowChinese(0,80,"前距",RED,BLACK,16,0);	
		sprintf(str,":%03dcm",distance2);
		LCD_ShowString(32,80,(uint8_t *)str,MAGENTA,BLACK,16,0);
	
		LCD_ShowChinese(0,96,"左距",RED,BLACK,16,0);	
		sprintf(str,":%03dcm", distance3);
		LCD_ShowString(32,96,(uint8_t *)str,MAGENTA,BLACK,16,0);
	


		
		}
		

		
}

void DISplaysetvalue(void){
	if(setn == 2){			
		LCD_ShowChinese(16,16,"设置距离",LIGHTBLUE,BLACK,16,0);
		sprintf(display, "%dCM", distanceMin);   // 直接用co2，整数显示
        LCD_ShowString(22,32,(u8*)display,LIGHTBLUE,BLACK,16,0);
   }
	if(setn == 3){			
		LCD_ShowChinese(16,16,"设置光线",LIGHTBLUE,BLACK,16,0);
		sprintf(display, "%d%%", lightMax);
        LCD_ShowString(22, 32, (u8*)display, LIGHTBLUE, BLACK, 16, 0);
   }
	if(setn == 4){
			LCD_ShowChinese(32,16,"设置号码",LIGHTBLUE,BLACK,16,0);	
			LCD_ShowString(20, 64, (u8 *)phoneNumber, LIGHTBLUE, BLACK, 16, 0);
			LCD_Fill(0,80,128,82,BLACK);		
			LCD_Fill(20 + phoneNumIndex*8, 80, 20 + phoneNumIndex*8 + 8, 82, LIGHTBLUE);

		}

}


// 报警单次触发锁，防止一直循环重复播报



// ===================== 核心：报警逻辑+三路测距语音排队函数 =====================
void CotorFun(void)
{	
	int num;
	if(setn == 1)
	{
		// 自然光不足 开启照明继电器
		if(light < lightMax)
		{
			RELAY(1);
		}
		else{
			RELAY(0);
		}
		
		// 任意一项触发危险：积水 / 倾倒 / 前/左/右障碍物
		uint8_t isDanger = (WOTER==1) || (mpuFlag==1) || (distance2<distanceMin) || (distance1<distanceMin) || (distance3<distanceMin);

		if(isDanger)
		{
			// 震动马达常开
			RELAY1(1);
//			// 倾倒触发一次短信报警
			if(mpuFlag==1)
			{
				if (!smsSent)
				{
					AIR780E_senddata();
					smsSent = 1;
				}
			}
		}
		else
		{
			// 无危险：关闭震动、清空语音队列、解锁短信标记
			RELAY1(0);
			smsSent = 0;
		}

		// 5s定时：从队列取出语音依次播放
		if(Flag_5s == 3)
		{
			Flag_5s = 0;
			if(mpuFlag==1)JQ8900PlayTrackNum(0x05);   // 倾倒
			else if(WOTER==1)JQ8900PlayTrackNum(0x01);   // 积水提示音
			else if(distance2<distanceMin)JQ8900PlayTrackNum(0x03);   // 前方障碍物
			else if(distance1<distanceMin)JQ8900PlayTrackNum(0x02);   // 右侧障碍物
			else if(distance3<distanceMin)JQ8900PlayTrackNum(0x04);   // 左侧障碍物
				
			
		}
	}
}



