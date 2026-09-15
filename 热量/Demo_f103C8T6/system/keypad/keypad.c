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

extern u8 mode;
uint8_t temp,hum,ligh,lighMax = 70,tempMax = 35,tempMin = 25,humMin = 40,humMax = 60;
uint16_t soil,soilMax = 30;
uint8_t key_num[4];
uint8_t Key_num[4];

uint8_t keyNum[4],setn = 1;
float weightMax = 100;
uint8_t HOUR = 8,MIN = 0,SEC = 0,weight_level = 1;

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
			if(setn == 2 && weightMax < 9999)weightMax+=100;
			
			
				DISplaysetvalue();   //显示设置值
				keyNum[1] = 0;
		}
	 }
	 if(keyNum[2] == 1) //减键
	 {
		HAL_Delay(50);
		if(keyNum[2] == 1)
		{
				
				if(setn == 2 && weightMax > 0)weightMax-=100;
				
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




void Keypad_Handle(void)
{
#if(key_pad_Set)	
	Keypad_HandleKeyPress(Keypad_GetKey());	
#endif	
#if(button_Set)	
	 // Process_Button_Events();
#endif	
}	

u8 mode = 0;
char display[16];//显示存储数组
uint8_t data_index = 0;
uint16_t CO2Max = 90;
char str[50];
void Display(void)
{
		u8 i;
	if(setn == 1)
	{	
		OLED_DrawBMP(127-40 ,4,127,8,3);
		weight = HX711_Get_Weight(5);
		if(weight < 0)weight = 0;
		sprintf(display,":%04.1fg",weight);
		OLED_ShowStr(32,0,(u8 *)display,2,0);	
		for(i=0;i<2;i++)OLED_ShowCN(i*16+0,0,i+50,0);//显示中文：重量

	}		
}
u8 clear = 0,clearflag = 0,CLAER = 0,CLEARflag = 0;

void DISplaysetvalue(void)
{
	u8 i;
	if(setn == 2) 
		{
			for(i=0;i<2;i++)OLED_ShowCN(i*16+0,0,i+21,0);//显示中文：设置
			for(i=0;i<2;i++)OLED_ShowCN(i*16+32,0,i+50,0);//显示中文：重量
				  // 每次刷新前，先清空数字区域（清除残留的0）
    OLED_ShowStr(48, 3, "      ", 2, 0);   // 清空3位位置
    
    // 显示当前真实重量（不做任何限制，900、1000都正常显示）
    sprintf(display,"%.f", weightMax);
    OLED_ShowStr(48, 3, (u8 *)display, 2, 0);
    OLED_ShowStr(96, 3, "g", 2, 0);

			
    }		
		
}

void CotorFun(void)
{	
	u8 i;
		if(weight < weightMax && setn == 1 )
		{
			OLED_ShowStr(32,0,"        ",2,0);	
		}		
		if(setn == 1)
		{
			if(weight < weightMax)
			{
				BEEP_DOING();
	
			}
		}

}

