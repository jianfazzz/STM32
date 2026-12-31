#include "main.h"
#include "keypad.h"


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




uint8_t key_num[4];
uint8_t Key_num[4];

uint8_t keyNum[4],setn = 0,mode = 0;

char display[16];//显示存储数组

void KeyScanHandle(void)  //按键扫描
{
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



void Display(void)
{
    u8 i;

//    for(i=0;i<3;i++)OLED_ShowCN(i*16+48, 0, i+0, 0);   /* 停车场 */
	
    for(i=0;i<2;i++)OLED_ShowCN(i*16+0, 0, i+3, 0);   /* 车位 */
		OLED_ShowStr(32, 0, (uint8_t*)"1:", 2, 0);
	
    for(i=0;i<2;i++)OLED_ShowCN(i*16+0, 2, i+3, 0);   /* 车位 */
		OLED_ShowStr(32, 2, (uint8_t*)"2:", 2, 0);
	
    for(i=0;i<2;i++)OLED_ShowCN(i*16+0, 4, i+3, 0);   /* 车位 */
		OLED_ShowStr(32, 4, (uint8_t*)"3:", 2, 0);
	
    for(i=0;i<2;i++)OLED_ShowCN(i*16+0, 6, i+3, 0);   /* 车位 */
		OLED_ShowStr(32, 6, (uint8_t*)"4:", 2, 0);
	
	
    if(HW1){
      for(i=0;i<2;i++)OLED_ShowCN(i*16+48, 0, i+5, 0); /* 空闲 */
    }else{
      for(i=0;i<2;i++)OLED_ShowCN(i*16+48, 0, i+7, 0); /* 已占 */
    }
    if(HW2){
      for(i=0;i<2;i++)OLED_ShowCN(i*16+48, 2, i+5, 0); /* 空闲 */
    }else{
      for(i=0;i<2;i++)OLED_ShowCN(i*16+48, 2, i+7, 0); /* 已占 */
    }	
    if(HW3){
      for(i=0;i<2;i++)OLED_ShowCN(i*16+48, 4, i+5, 0); /* 空闲 */
    }else{
      for(i=0;i<2;i++)OLED_ShowCN(i*16+48, 4, i+7, 0); /* 已占 */
    }	
    if(HW4){
      for(i=0;i<2;i++)OLED_ShowCN(i*16+48, 6, i+5, 0); /* 空闲 */
    }else{
      for(i=0;i<2;i++)OLED_ShowCN(i*16+48, 6, i+7, 0); /* 已占 */
    }	
}
void DISplaysetvalue(void)
{
	u8 i;

}
void CotorFun(void)
{
	if(HW1){
		RELAY(1) ;RELAY1(0) ;
	}else{
		RELAY(0) ;RELAY1(1) ;
	}
	if(HW2){
		RELAY2(1) ;RELAY3(0) ;
	}else{
		RELAY2(0) ;RELAY3(1) ;
	}
	if(HW3){
		RELAY4(1) ;RELAY5(0) ;
	}else{
		RELAY4(0) ;RELAY5(1) ;
	}
	if(HW4){
		RELAY6(1) ;RELAY7(0) ;
	}else{
		RELAY6(0) ;RELAY7(1) ;
	}	
}
