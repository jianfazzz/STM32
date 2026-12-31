#include "main.h"
#include "keypad.h"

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


uint8_t keyNum[4],setn = 0,mode=0;
char display[16];//显示存储数组
u8 i;

float voltage;
float volMax = 2.5;
uint16_t current;
uint16_t currentMax = 180;

void KeyScanHandle(void)  //按键扫描
{
	 if(keyNum[0] == 1) //设置键
	 {
		HAL_Delay(100);
		if(keyNum[0] == 1)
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
			keyNum[0] = 0;
		}
	 }
	 if(keyNum[1] == 1) //加键
	 {
		HAL_Delay(100);
		if(keyNum[1] == 1)
		{
			if(setn == 2 && volMax < 25)volMax+=0.5;
			if(setn == 3 && currentMax< 3200)currentMax+=10;
			DISplaysetvalue();   //显示设置值
			keyNum[1] = 0;
		}
	 }
	 if(keyNum[2] == 1) //减键
	 {
		HAL_Delay(100);
		if(keyNum[2] == 1)
		{
			if(setn == 2 && volMax > 0.5)volMax-=0.5;
			if(setn == 3 && currentMax > 10)currentMax-=10;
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







void Display(void)
{
		uint16_t cur = INA219_ReadCurrent_mA(INA219_ADDRESS);     //获取电流
	  uint16_t vol = INA219_ReadBusVoltage(INA219_ADDRESS); 		 //获取电压
	  uint16_t pow = INA219_Readwatt(INA219_ADDRESS); 		 //获取功率
	
		for(i=0;i<2;i++) OLED_ShowCN(i*16+0,0,i+0,0);//显示中文：电压
		for(i=0;i<2;i++) OLED_ShowCN(i*16+0,2,i+2,0);//显示中文：电流
		for(i=0;i<2;i++) OLED_ShowCN(i*16+0,4,i+4,0);//显示中文：负载
		OLED_ShowStr(32, 4,(uint8_t *)":", 2,0);
	
		sprintf(display,":%dmV  ",vol);
		OLED_ShowStr(32, 0,(uint8_t *)display, 2,0);
	
		sprintf(display,":%dmA  ",cur);
		OLED_ShowStr(32, 2,(uint8_t *)display, 2,0);

//		sprintf(display,"P:%dmW  ",pow);
//		OLED_ShowStr(0, 4,(uint8_t *)display, 2,0);
	
		if(voltage > volMax)
		{
			OLED_ShowStr(40,0,(uint8_t *)"          ",2,0);
		}
		if(current > currentMax)
		{
			OLED_ShowStr(40,2,(uint8_t *)"            ",2,0);	
		}
	
}

void DISplaysetvalue(void)
{
	if(setn == 2) 
	{
		for(i=0;i<2;i++)OLED_ShowCN(i*16+32,0,i+4,0);//设置
		for(i=0;i<2;i++)OLED_ShowCN(i*16+64,0,i+0,0);//电压
		OLED_ShowFormatStr(44, 3, "%.1f", volMax);
	  OLED_ShowChar(74,3,'V', 2,0);
	}		
	if(setn == 3)
	{
		for(i=0;i<2;i++)OLED_ShowCN(i*16+32,0,i+4,0);//设置
		for(i=0;i<2;i++)OLED_ShowCN(i*16+64,0,i+2,0);//电流
		OLED_ShowFormatStr(44, 3, "%.1f mA ", currentMax);
	  OLED_ShowChar(74,3,'V', 2,0);
	}	
}

void CotorFun(void)
{	
	if(voltage > volMax || current > currentMax)
		{
			BEEP_DOING();
			RELAY(ON);			
		}else{
			RELAY(OFF);			
		}
}

