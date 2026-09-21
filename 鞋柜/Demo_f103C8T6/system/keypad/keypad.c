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
		
		GPIO_InitStruct.Pin = Press_GPIO_PIN;                       /* KEY1引脚 */
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;                    /* 输入 */
    GPIO_InitStruct.Pull = GPIO_PULLUP;                        /* 上拉 */
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;              /* 高速 */
    HAL_GPIO_Init(Press_GPIO_PORT, &GPIO_InitStruct);           /* KEY1引脚模式设置,上拉输入 */	

}


uint8_t temperature,hum;
uint16_t humMax = 60;

uint8_t mode = 0,fengshan=0;
uint8_t keyNum[4],setn = 1;

void KeyScanHandle(void)  //按键扫描
{
	 if(keyNum[0] == 1) //设置键
	 {
		HAL_Delay(50);
		if(keyNum[0] == 1)
		{
			if (mode)
			{
				fengshan=1;
			}else{
				setn ++;
				if(setn <= 2)
				{
					LCD1602_Clear(); 
					DISplaysetvalue();
				}else{
					setn = 1;
					LCD1602_Clear(); 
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
			if(setn == 1 &&mode == 1){
				fengshan=0;
			}
			if(setn == 2 && humMax < 99)humMax++;		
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
			if(setn == 2 && humMax > 0)humMax--;		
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
		uint8_t i;
	if(setn == 1)
	{	
		DHT11_ReadData(&dht11_dev1,&temperature,&hum);
		
		sprintf(display,"T:%2d%%",temperature);
		LCD_Write_String(0,1,(u8 *)display);				
		
		sprintf(display,"H:%2d%%",hum);
		LCD_Write_String(0,2,(u8 *)display);
		
		if(mode == 0){
			LCD_Write_String(15,1,(u8 *)"A");
		}else{
			LCD_Write_String(15,1,(u8 *)"M");
		}
		if(fengshan){
			LCD_Write_String(11,2,(u8 *)"OPEN");
		}else{
			LCD_Write_String(11,2,(u8 *)"STOP");
		}		
	}		
}

void DISplaysetvalue(void)
{
	uint8_t i;		
	if(setn == 2 ){	
		LCD_Write_String(0,1,(u8 *)"SET HUMMAX");
		
		sprintf(display,"humMax:%2d%%",humMax);
		LCD_Write_String(0,1,(u8 *)display);
	}
}

void CotorFun(void)
{
    static uint32_t jqLastTick = 0;
     

    if(hum > humMax){
        if((HAL_GetTick() - jqLastTick) > 2000) {
            jqLastTick = HAL_GetTick();
            JQ8900PlayTrackNum(1);  // 播放：湿度过高，请注意！
        }
    }

    if(mode == 0)
    {
        if(hum > humMax)
            RELAY1(ON);
        else
            RELAY1(OFF);
    }
    else
    {
        if(fengshan)
            RELAY1(ON);
        else
            RELAY1(OFF);
    }
}

