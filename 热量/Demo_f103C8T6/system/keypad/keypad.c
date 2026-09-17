#include "main.h"
#include "keypad.h"

void KEY_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    KEY0_GPIO_CLK_ENABLE();                                
    KEY1_GPIO_CLK_ENABLE();                                    
    KEY2_GPIO_CLK_ENABLE();                                     
    KEY3_GPIO_CLK_ENABLE();                                     
	
	
    GPIO_InitStruct.Pin = KEY0_GPIO_PIN;                       /* KEY0ï¿½ï¿½ï¿½ï¿½ */
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;                    /* ï¿½ï¿½ï¿½ï¿½ */
    GPIO_InitStruct.Pull = GPIO_PULLUP;                        /* ï¿½ï¿½ï¿½ï¿½ */
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;              /* ï¿½ï¿½ï¿½ï¿½ */
    HAL_GPIO_Init(KEY0_GPIO_PORT, &GPIO_InitStruct);        

    GPIO_InitStruct.Pin = KEY1_GPIO_PIN;                     
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;                  
    GPIO_InitStruct.Pull = GPIO_PULLUP;                       
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;            
    HAL_GPIO_Init(KEY1_GPIO_PORT, &GPIO_InitStruct);          

    GPIO_InitStruct.Pin = KEY2_GPIO_PIN;                       /* KEY1ï¿½ï¿½ï¿½ï¿½ */
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;                    /* ï¿½ï¿½ï¿½ï¿½ */
    GPIO_InitStruct.Pull = GPIO_PULLUP;                        /* ï¿½ï¿½ï¿½ï¿½ */
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;              /* ï¿½ï¿½ï¿½ï¿½ */
    HAL_GPIO_Init(KEY2_GPIO_PORT, &GPIO_InitStruct);           /* KEY1ï¿½ï¿½ï¿½ï¿½Ä£Ê½ï¿½ï¿½ï¿½ï¿½,ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ */	

    GPIO_InitStruct.Pin = KEY3_GPIO_PIN;                       /* KEY1ï¿½ï¿½ï¿½ï¿½ */
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;                    /* ï¿½ï¿½ï¿½ï¿½ */
    GPIO_InitStruct.Pull = GPIO_PULLUP;                        /* ï¿½ï¿½ï¿½ï¿½ */
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;              /* ï¿½ï¿½ï¿½ï¿½ */
    HAL_GPIO_Init(KEY3_GPIO_PORT, &GPIO_InitStruct);           /* KEY1ï¿½ï¿½ï¿½ï¿½Ä£Ê½ï¿½ï¿½ï¿½ï¿½,ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ */	
		
//    GPIO_InitStruct.Pin = WKUP_GPIO_PIN;                       /* WKUPï¿½ï¿½ï¿½ï¿½ */
//    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;                    /* ï¿½ï¿½ï¿½ï¿½ */
//    GPIO_InitStruct.Pull = GPIO_PULLDOWN;                      /* ï¿½ï¿½ï¿½ï¿½ */
//    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;              /* ï¿½ï¿½ï¿½ï¿½ */
//    HAL_GPIO_Init(WKUP_GPIO_PORT, &GPIO_InitStruct);           /* WKUPï¿½ï¿½ï¿½ï¿½Ä£Ê½ï¿½ï¿½ï¿½ï¿½,ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ */

}

extern u8 mode;
uint8_t keyNum[4],setn = 1;

uint16_t kcalMax = 1500;

uint8_t food;
float kcal;

void KeyScanHandle(void)  
{
	 if(keyNum[0] == 1) 
	 {
		HAL_Delay(50);
		if(keyNum[0] == 1)
		{
			setn ++;
			if(setn <= 2)
			{
				OLED_CLS();
				DISplaysetvalue();
			}else{
				setn = 1;
				OLED_CLS();    
			}
			keyNum[0] = 0;
		}
	 }
	 if(keyNum[1] == 1) 
	 {
		HAL_Delay(50);
		if(keyNum[1] == 1)
		{						
			if(setn == 1 && food < 5)food+=1;
			if(setn == 2 && kcalMax < 2000)kcalMax+=100;		
				DISplaysetvalue();  
				keyNum[1] = 0;
		}
	 }
	 if(keyNum[2] == 1) 
	 {
		HAL_Delay(50);
		if(keyNum[2] == 1)
		{
				if(setn == 1 && food > 0)food-=1;		
				if(setn == 2 && kcalMax > 0)kcalMax-=100;	
			DISplaysetvalue();
				keyNum[2] = 0;
		}
	 }
}

void KeyScan(void)
{
	keyNum[0] = 0;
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


u8 mode = 0;
char display[16];
uint8_t data_index = 0;
uint16_t CO2Max = 90;
char str[50];
void Display(void)
{
		u8 i;
		switch(food){
			case 0:
				for(i=0;i<2;i++)OLED_ShowCN(i*16+0,0,i+0,0);//Ïã½¶
				kcal=1.2;
			break;
			case 1:
				for(i=0;i<2;i++)OLED_ShowCN(i*16+0,0,i+2,0);//Ã×·¹
				kcal=1.8;
			break;
			case 2:
				for(i=0;i<2;i++)OLED_ShowCN(i*16+0,0,i+4,0);//Æ»¹û				
				kcal=0.6;
			break;
			case 3:
				for(i=0;i<2;i++)OLED_ShowCN(i*16+0,0,i+6,0);//¼¦Èâ
				kcal=1.7;
			break;
			case 4:
				for(i=0;i<2;i++)OLED_ShowCN(i*16+0,0,i+8,0);//Éú²Ë
				kcal=0.4;
			break;
			case 5:
				for(i=0;i<2;i++)OLED_ShowCN(i*16+0,0,i+10,0);//ÍÁ¶¹
				kcal=0.9;
			break;
		}
		for(i=0;i<2;i++)OLED_ShowCN(i*16+0,2,i+12,0);//ÏÔÊ¾ÖÐÎÄ£ºÖØÁ¿
		
	
		weight = HX711_Get_Weight(5);
		if(weight < 0)weight = 0;
		sprintf(display,":%04.1f g ",weight);
		OLED_ShowStr(32,2,(u8 *)display,2,0);	
		
		for(i=0;i<2;i++)OLED_ShowCN(i*16+0,4,i+16,0);//ÏÔÊ¾ÖÐÎÄ£ºÈÈÁ¿
		sprintf(display,":%04.1f kcal ",weight*kcal);
		OLED_ShowStr(32,4,(u8 *)display,2,0);	

}
void DISplaysetvalue(void)
{
	u8 i;
	if(setn == 2) 
		{
			for(i=0;i<6;i++)OLED_ShowCN(i*16+16,0,i+14,0);//ÏÔÊ¾ÖÐÎÄ£ºÉèÖÃÈÈÁ¿ÉÏÏÞ
   
    sprintf(display,"%04d kcal ", kcalMax);
    OLED_ShowStr(32, 3, (u8 *)display, 2, 0);		
    }			
}

void CotorFun(void)
{	
	u8 i;
		if(weight*kcal > kcalMax)
		{
				BEEP_DOING();
		}		
}

