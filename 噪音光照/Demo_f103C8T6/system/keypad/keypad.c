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

uint8_t keyNum[4],setn = 1;

uint8_t score,noise,noiseMax = 35,light,lightMax = 98;

uint8_t state=0;//0:优秀    1:合格     2:不及格
void KeyScanHandle(void)  //按键扫描
{
	 if(keyNum[0] == 1) //设置键
	 {
		HAL_Delay(50);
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
		HAL_Delay(50);
		if(keyNum[1] == 1)
		{			
			if(setn == 2 && lightMax < 99)lightMax+=1;		
			if(setn == 3 && noiseMax < 99)noiseMax+=1;				
			DISplaysetvalue();   //显示设置值
			keyNum[1] = 0;
		}
	 }
	 if(keyNum[2] == 1) //减键
	 {
		HAL_Delay(50);
		if(keyNum[2] == 1)
		{
			if(setn == 2 && lightMax > 0)lightMax-=1;		
			if(setn == 3 && noiseMax > 0)noiseMax-=1;	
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

#endif





char display[16];//显示存储数组
uint8_t data_index = 0;
char str[50];
void Display(void)
{
	uint8_t i;
	if(setn == 1)
	{	
		noise = Get_noise_level();
		light = Get_LIGHT_level();
		
		for(i=0;i<2;i++)OLED_ShowCN(i*16+0,0,i+0,0);//显示中文：光线
		for(i=0;i<2;i++)OLED_ShowCN(i*16+0,2,i+2,0);//显示中文：分贝	
		for(i=0;i<2;i++)OLED_ShowCN(i*16+0,4,i+4,0);//显示中文：评级		
		OLED_ShowStr(32,4,(uint8_t *)":",2,0);
		
		score = noise+100-light;
		if(score<30){
			state=0;
		}else if(score>=30 && score <60){
			state=1;
		}else{
			state=2;
		}
		
		switch(state){
			case 0:
				for(i=0;i<2;i++)OLED_ShowCN(i*16+40,4,i+6,0);//显示中文：优秀	
				OLED_ShowStr(72,4,(uint8_t *)"  ",2,0);
			break;
			case 1:
				for(i=0;i<2;i++)OLED_ShowCN(i*16+40,4,i+8,0);//显示中文：合格	
				OLED_ShowStr(72,4,(uint8_t *)"  ",2,0);
			break;
			case 2:
				for(i=0;i<3;i++)OLED_ShowCN(i*16+40,4,i+10,0);//显示中文：不及格	
			break;
		}
		
		sprintf(display,":%02d%%",light);
		OLED_ShowStr(32,0,(uint8_t *)display,2,0);
		
		sprintf(display,":%02d",noise);
		OLED_ShowStr(32,2,(uint8_t *)display,2,0);
		
		if( light > lightMax ||noise > noiseMax)	
		{
			if(light > lightMax)OLED_ShowStr(40,0,(uint8_t *)"  ",2,0);
			if(noise > noiseMax)OLED_ShowStr(40,2,(uint8_t *)"  ",2,0);
		}		
	}		
}

void DISplaysetvalue(void)
{
	uint8_t i;		
		if(setn == 2) 
		{
			for(i=0;i<2;i++)OLED_ShowCN(i*16+32,0,i+13,0);//显示中文：设置
			for(i=0;i<2;i++)OLED_ShowCN(i*16+64,0,i+0,0);//显示中文：光线
			sprintf(display,"%02d%%",lightMax); 
			OLED_ShowStr(48, 3,(uint8_t *)display, 2,0);	
    } 
		if(setn == 3)
		{	
			for(i=0;i<2;i++)OLED_ShowCN(i*16+32,0,i+13,0);//显示中文：设置
			for(i=0;i<2;i++)OLED_ShowCN(i*16+64,0,i+2,0);//显示中文：分贝
			sprintf(display,"%02d",noiseMax); 
			OLED_ShowStr(48, 3,(uint8_t *)display, 2,0);	
		}
}

void CotorFun(void)
{	
	if(state==2)
	{
		BEEP_DOING();
	}

}

