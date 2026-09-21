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
		


}

uint8_t keyNum[4],setn = 1,mode = 0;
extern char phoneNumber[];
uint8_t phoneNumIndex = 1,sendMessageFlag = 0;
void KeyScanHandle(void)  //按键扫描
{
	 if(keyNum[0] == 1) //设置键
	 {
		HAL_Delay(50);
		if(keyNum[0] == 1)
		{
			setn ++;
			if(setn <= 2)
			{
				OLED_CLS();//清屏
				DISplaysetvalue();
			}else{
				setn = 1;
				OLED_CLS();    //清屏
			}
			keyNum[0] = 0;
		}
	 }
	 if(keyNum[1] == 1) //加键
	 {
		HAL_Delay(50);
		if(keyNum[1] == 1)
		{	
			if(setn == 2)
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
			if(setn==1)mode=!mode;
			if(setn == 2)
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
	keyNum[0] =0;
	keyNum[1] = 0;
	keyNum[2] = 0;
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
uint16_t num1 = 0,num2 = 0,num3 = 0,num4 = 0,num5 = 0,num6 = 0;
extern float longitude,latitude;
void Display(void)
{
		uint8_t i;
	if(setn == 1)
	{	
		if (Save_Data.isParseData)
		{		
			for(i=0;i<2;i++)OLED_ShowCN(i*16+0,0,i+0,0);//显示中文：经度
			for(i=0;i<2;i++)OLED_ShowCN(i*16+0,2,i+2,0);//显示中文：纬度
				
			sprintf(display,":%f",My_Data.longitude);
			OLED_ShowStr(32,0,(uint8_t *)display,2,0);
			longitude = My_Data.longitude;
			num1 = (int)longitude;
			num2 = (int)((longitude - num1) * 1000);
			num3 = (int)((((longitude - num1) * 1000) - num2) * 1000);
			
			sprintf(display,":%f",My_Data.latitude);
			OLED_ShowStr(32,2,(uint8_t *)display,2,0);
			latitude = My_Data.latitude;
			
			num4 = (int)latitude;
			num5 = (int)((latitude - num4) * 1000);
			num6 = (int)((((latitude - num4) * 1000) - num5) * 1000);
		}
			
		for(i=0;i<2;i++)OLED_ShowCN(i*16+0,4,i+4,0);//显示中文：模式
		OLED_ShowStr(32,4,(uint8_t *)":",2,0);
		if(mode){
			for(i=0;i<2;i++)OLED_ShowCN(i*16+40,4,i+6,0);//显示中文：布防
		}else{
			for(i=0;i<2;i++)OLED_ShowCN(i*16+40,4,i+8,0);//显示中文：撤防
		}
	}		
}

void DISplaysetvalue(void)
{
	uint8_t i;		
	if(setn == 2)
	{
		for(i=0;i<2;i++)OLED_ShowCN(i*16+32,0,i+10,0);//显示中文：设置
		for(i=0;i<2;i++)OLED_ShowCN(i*16+64,0,i+12,0);//显示中文：号码
		
		OLED_ShowStr(25, 3,(uint8_t *)phoneNumber, 2,0);

		OLED_ShowStr(25, 5,(uint8_t *)"           ", 2,0);
		OLED_ShowChar(phoneNumIndex*8+25, 5,'*', 2,1);
	}	
}

void CotorFun(void)
{	
	uint8_t i;
	if(mode){
		if(ZD){
			BEEP_DOING();		
			if (sendMessageFlag == 0)
			{
				sendMessageFlag = 1;
				AIR780E_senddata();		//发送短信
			}
		}else{
			sendMessageFlag = 0;
		}		
	}
}

