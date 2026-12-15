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
 
    GPIO_InitStruct.Pin = INFRA_GPIO_PIN;                       /* KEY0引脚 */
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;                    /* 输入 */
    GPIO_InitStruct.Pull = GPIO_PULLUP;                        /* 上拉 */
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;              /* 高速 */
    HAL_GPIO_Init(INFRA_GPIO_PORT, &GPIO_InitStruct);           /* KEY0引脚模式设置,上拉输入 */

}



uint8_t keyNum[4],setn = 0;
uint16_t cardNum = 0,count = 0;
uint8_t Flag_10s = 0;
uint8_t Register = 0;//注册卡标志
uint8_t Delete = 0;//删除卡标志
uint8_t warningFlag = 0;
uint8_t InitDisplay=1;//返回主页面标志

uint8_t data_index = 0;
uint8_t p_r = 0;					 // 平年/润年  =0表示平年，=1表示润年
uint8_t clockHour1 = 8, clockMinu1 = 30, clockSec1 = 30; // 闹钟;
uint8_t clockHour2 = 12, clockMinu2 = 30, clockSec2 = 30; // 闹钟;
char display[16];//显示存储数组
char str[50];


char MNumber[] = "123456";		//替换成密码
uint8_t MIndex = 0;			//密码第几个
uint8_t RegFingerprint=3,luru=0,shanchu=0,mode,flag=3,num=0;


/**
 * @brief  检查密码是否为 "8888"
 * @retval 1:是, 0:否
 */
uint8_t CheckPasswordIs8888(void)
{
    // MNumber[] = "1234"
    // 判断四个字符是否都是 '8'
    if(MNumber[0] == '8' && MNumber[1] == '8' && MNumber[2] == '8' && MNumber[3] == '8'&& MNumber[4] == '8'&& MNumber[5] == '8')
    {
        return 1;  // 是 8888
    }
    return 0;  // 不是 8888
}



void KeyScanHandle(void)  //按键扫描处理
{
    uint8_t i;
    // ====== 设置键 ======
    if(keyNum[0] == 1)
    {
        HAL_Delay(80);
        
        // ====== 在 setn == 11 时按设置键判断密码 ======
        if(setn == 11)
        {
            if(CheckPasswordIs8888())
            {
                // 密码正确，进入指纹设置
                LCD_ShowChinese(0, 112, "密码正确", LIGHTBLUE, BLACK, 16, 0);
                delay_ms(800);
                setn ++;
                LCD_Fill(0,0,LCD_W,LCD_H,BLACK);//清屏
                DISplaysetvalue();
            }
            else
            {
                // 密码错误，回到主界面
                LCD_ShowChinese(0, 112, "密码错误", LIGHTBLUE, BLACK, 16, 0);
                delay_ms(800);
                setn = 0;
                LCD_Fill(0,0,LCD_W,LCD_H,BLACK);//清屏
            }
            keyNum[0] = 0;
            return;
        }
        
        // ====== 正常切换 setn ======
        setn ++;
        if(setn <= 13)
        {
            LCD_Fill(0,0,LCD_W,LCD_H,BLACK);//清屏
            DISplaysetvalue();
        }
        else
        {
            setn = 0;
            LCD_Fill(0,0,LCD_W,LCD_H,BLACK);//清屏
        }
        keyNum[0] = 0;
    }
    if(keyNum[1] == 1) //加键
    {
        HAL_Delay(80);
        if(keyNum[1] == 1)
        {

            if(setn == 1)//设置星期
            {
                SysDate.week ++;
                if(SysDate.week == 8)SysDate.week=1;
                DS1302_DateSet(&SysDate);//设置时间
            }
            if(setn == 2)//设置时
            {
                SysDate.hour ++;
                if(SysDate.hour == 24)SysDate.hour=0;
                DS1302_DateSet(&SysDate);//设置时间
            }
            if(setn == 3)//设置分
            {
                SysDate.min ++;
                if(SysDate.min == 60)SysDate.min=0;
                DS1302_DateSet(&SysDate);//设置时间
            }
            if(setn == 4)//设置秒
            {
                SysDate.sec ++;
                if(SysDate.sec == 60)SysDate.sec=0;
                DS1302_DateSet(&SysDate);//设置时间
            }
            if(setn == 5 && clockHour1 < 23)
            {
                clockHour1++;
            }
            if(setn == 6 && clockMinu1 < 59)
            {
                clockMinu1++;
            }
            if(setn == 7 && clockSec1 < 59)
            {
                clockSec1++;
            }
            if(setn == 8 && clockHour2 < 23)
            {
                clockHour2++;
            }
            if(setn == 9 && clockMinu2 < 59)
            {
                clockMinu2++;
            }
            if(setn == 10 && clockSec2 < 59)
            {
                clockSec2++;
            }
            if(setn == 11)
            {
                MNumber[MIndex] = MNumber[MIndex] < '9' ? MNumber[MIndex]+1 : '0';
            }
            if(setn ==12)
            {
                luru=1;shanchu=0;
            }	
             if(setn ==13)
            {
                luru=1;shanchu=0;
            }
            DISplaysetvalue();
            keyNum[1] = 0;
        }
    }
    if(keyNum[2] == 1) //减键
    {
        HAL_Delay(30);
        if(keyNum[2] == 1)
        {           

            if(setn == 1)//设置星期
            {
                if(SysDate.week == 1)SysDate.week=8;
                SysDate.week --;
                DS1302_DateSet(&SysDate);
            }
            if(setn == 2)//设置时
            {
                if(SysDate.hour == 0)SysDate.hour=24;
                SysDate.hour --;
                DS1302_DateSet(&SysDate);
            }
            if(setn == 3)//设置分
            {
                if(SysDate.min == 0)SysDate.min=60;
                SysDate.min --;
                DS1302_DateSet(&SysDate);
            }
            if(setn == 4)//设置秒
            {
                if(SysDate.sec == 0)SysDate.sec=60;
                SysDate.sec --;
                DS1302_DateSet(&SysDate);
            }
            if(setn == 5 && clockHour1 > 0)
            {
                clockHour1--;
            }
            if(setn == 6 && clockMinu1 > 0)
            {
                clockMinu1--;
            }
            if(setn == 7 && clockSec1 > 0)
            {
                clockSec1--;
            }
            if(setn == 8 && clockHour2 > 0)
            {
                clockHour2--;
            }
            if(setn == 9 && clockMinu2 > 0)
            {
                clockMinu2--;
            }
            if(setn == 10 && clockSec2 > 0)
            {
                clockSec2--;
            }
            if(setn == 11)
            {
                // 切换选中的位：0->1->2->3->4->5->0
                MIndex++;
                if(MIndex >= 6) {  // 6位密码
                    MIndex = 0;
                }
            }
            
            if(setn == 12)
            {
                luru=0;shanchu=1;
            }
						 if(setn == 13)
            {
                luru=0;shanchu=1;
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
    if(setn == 0)
    {
        LCD_ShowChinese(0,16,"智能考勤系统",LIGHTBLUE,BLACK,16,0);
    }
}

void DISplaysetvalue(void)
{
    if(setn == 1)
    {
        LCD_ShowChinese(16,0,"设置周",LIGHTBLUE,BLACK,16,0);
        DisplayTime();
    }
    if(setn == 2)
    {
        LCD_ShowChinese(16,0,"设置时",LIGHTBLUE,BLACK,16,0);
        DisplayTime();
    }
    if(setn == 3)
    {
        LCD_ShowChinese(16,0,"设置分",LIGHTBLUE,BLACK,16,0);
        DisplayTime();
    }
    if(setn == 4)
    {
        LCD_ShowChinese(16,0,"设置秒",LIGHTBLUE,BLACK,16,0);
        DisplayTime();
    }
    if(setn == 5)
    {
        LCD_ShowChinese(16,0,"设置开始时间",LIGHTBLUE,BLACK,16,0);
        sprintf(str,"%02d",clockHour1); 
        LCD_ShowString(30,16,str,RED,BLACK,16,0);
        sprintf(str,":%02d",clockMinu1); 
        LCD_ShowString(60,16,str,LIGHTBLUE,BLACK,16,0);
        sprintf(str,":%02d",clockSec1); 
        LCD_ShowString(90,16,str,LIGHTBLUE,BLACK,16,0);
    }
    if(setn == 6)
    {
        LCD_ShowChinese(16,0,"设置开始时间",LIGHTBLUE,BLACK,16,0);
        sprintf(str,"%02d",clockHour1); 
        LCD_ShowString(30,16,str, LIGHTBLUE,BLACK,16,0);
        sprintf(str,":%02d",clockMinu1); 
        LCD_ShowString(60,16,str,RED,BLACK,16,0);
        sprintf(str,":%02d",clockSec1); 
        LCD_ShowString(90,16,str,LIGHTBLUE,BLACK,16,0);
    }
    if(setn == 7)
    {
        LCD_ShowChinese(16,0,"设置开始时间",LIGHTBLUE,BLACK,16,0);
        sprintf(str,"%02d",clockHour1); 
        LCD_ShowString(30,16,str,LIGHTBLUE,BLACK,16,0);
        sprintf(str,":%02d",clockMinu1); 
        LCD_ShowString(60,16,str,LIGHTBLUE,BLACK,16,0);
        sprintf(str,":%02d",clockSec1); 
        LCD_ShowString(90,16,str, RED,BLACK,16,0);
    }
    if(setn == 8)
    {
        LCD_ShowChinese(16,0,"设置结束时间",LIGHTBLUE,BLACK,16,0);
        sprintf(str,"%02d",clockHour2); 
        LCD_ShowString(30,16,str,RED,BLACK,16,0);
        sprintf(str,":%02d",clockMinu2); 
        LCD_ShowString(60,16,str,LIGHTBLUE,BLACK,16,0);
        sprintf(str,":%02d",clockSec2); 
        LCD_ShowString(90,16,str,LIGHTBLUE,BLACK,16,0);
    }
    if(setn == 9)
    {
        LCD_ShowChinese(16,0,"设置结束时间",LIGHTBLUE,BLACK,16,0);
        sprintf(str,"%02d",clockHour2); 
        LCD_ShowString(30,16,str, LIGHTBLUE,BLACK,16,0);
        sprintf(str,":%02d",clockMinu2); 
        LCD_ShowString(60,16,str,RED,BLACK,16,0);
        sprintf(str,":%02d",clockSec2); 
        LCD_ShowString(90,16,str,LIGHTBLUE,BLACK,16,0);
    }
    if(setn == 10)
    {
        LCD_ShowChinese(16,0,"设置结束时间",LIGHTBLUE,BLACK,16,0);
        sprintf(str,"%02d",clockHour2);
        LCD_ShowString(30,16,str,LIGHTBLUE,BLACK,16,0);
        sprintf(str,":%02d",clockMinu2);
        LCD_ShowString(60,16,str,LIGHTBLUE,BLACK,16,0);
        sprintf(str,":%02d",clockSec2);
        LCD_ShowString(90,16,str, RED,BLACK,16,0);
    }

    if(setn == 11)
    {
        LCD_ShowChinese(16,0,"设置管理员密码",LIGHTBLUE,BLACK,16,0);
        
        LCD_ShowString(40, 32, (u8 *)MNumber, LIGHTBLUE, BLACK, 16, 0);
        LCD_Fill(0,48,128,82,BLACK);		
        LCD_Fill(40 + MIndex*8, 48, 40 + MIndex*8 + 8, 52, LIGHTBLUE);
    }
    
    
    
    if(setn == 12)
    {
        LCD_ShowChinese(16,0,"设置卡片",LIGHTBLUE,BLACK,16,0);
        
        if(luru==1){
            LCD_ShowChinese(32,16,"录入",GREEN ,BLACK,16,0);
                
        }else{
            LCD_ShowChinese(32,16,"选择",LIGHTBLUE,BLACK,16,0);	
        }
        
        if(shanchu==1){
            LCD_ShowChinese(32,16,"删除",RED ,BLACK,16,0);
            
        }else{
            LCD_ShowChinese(32,16,"选择",LIGHTBLUE,BLACK,16,0);				
        }	
    
    }
		
		
		    if(setn == 13)
    {
        LCD_ShowChinese(16,0,"设置指纹",LIGHTBLUE,BLACK,16,0);
        
        if(luru==1){
            LCD_ShowChinese(32,16,"录入",GREEN ,BLACK,16,0);
                
        }else{
            LCD_ShowChinese(32,16,"选择",LIGHTBLUE,BLACK,16,0);	
        }
        
        if(shanchu==1){
            LCD_ShowChinese(32,16,"删除",RED ,BLACK,16,0);
            
        }else{
            LCD_ShowChinese(32,16,"选择",LIGHTBLUE,BLACK,16,0);				
        }		
    
    }
        
}


void DisplayTime(void)//显示时间函数
{
    unsigned char i=0,x=0;
    u16 year_temp;
    if(setn<5)DS1302_DateRead(&SysDate);//读时间
    if(setn<1)
    {
        switch(SysDate.week)
        {
            case 1:
                LCD_ShowChinese(8,0,"周一",LIGHTBLUE,BLACK,16,0);//测试显示中文：一
                break;

            case 2: 
                LCD_ShowChinese(88,0,"周二",LIGHTBLUE,BLACK,16,0);	//测试显示中文：二
                break;

            case 3: 
                LCD_ShowChinese(88,0,"周三",LIGHTBLUE,BLACK,16,0);	//测试显示中文：三
                break;

            case 4: 
                LCD_ShowChinese(88,0,"周四",LIGHTBLUE,BLACK,16,0);	//测试显示中文：四
                break;

            case 5: 
                LCD_ShowChinese(88,0,"周五",LIGHTBLUE,BLACK,16,0);	//测试显示中文：五
                break;

            case 6: 
                LCD_ShowChinese(88,0,"周六",LIGHTBLUE,BLACK,16,0);	//测试显示中文：六
                break;

            case 7: 
                LCD_ShowChinese(88,0,"周日",LIGHTBLUE,BLACK,16,0);	;//测试显示中文：日
                break;
        }
        x=0;
        LCD_ShowChar((x++)*8,0,SysDate.hour/10+'0',LIGHTBLUE,BLACK,16,0);
        LCD_ShowChar((x++)*8,0,SysDate.hour%10+'0',LIGHTBLUE,BLACK,16,0);
        LCD_ShowChar((x++)*8,0,':',LIGHTBLUE,BLACK,16,0);
        LCD_ShowChar((x++)*8,0,SysDate.min/10+'0',LIGHTBLUE,BLACK,16,0);
        LCD_ShowChar((x++)*8,0,SysDate.min%10+'0',LIGHTBLUE,BLACK,16,0);
        LCD_ShowChar((x++)*8,0,':',LIGHTBLUE,BLACK,16,0);
        LCD_ShowChar((x++)*8,0,SysDate.sec/10+'0',LIGHTBLUE,BLACK,16,0);
        LCD_ShowChar((x++)*8,0,SysDate.sec%10+'0',LIGHTBLUE,BLACK,16,0);
    }
    else{
        switch(SysDate.week)
        {
            case 1: 
                LCD_ShowChinese(88,16,"周一",LIGHTBLUE,BLACK,16,0);//测试显示中文：一
                break;

            case 2: 
                LCD_ShowChinese(88,16,"周二",LIGHTBLUE,BLACK,16,0);//测试显示中文：二
                break;

            case 3: 
                LCD_ShowChinese(88,16,"周三",LIGHTBLUE,BLACK,16,0);//测试显示中文：三
                break;

            case 4: 
                LCD_ShowChinese(88,16,"周四",LIGHTBLUE,BLACK,16,0);//测试显示中文：四
                break;

            case 5: 
                LCD_ShowChinese(88,16,"周五",LIGHTBLUE,BLACK,16,0);//测试显示中文：五
                break;

            case 6: 
                LCD_ShowChinese(88,16,"周六",LIGHTBLUE,BLACK,16,0);//测试显示中文：六
                break;

            case 7: 
                LCD_ShowChinese(88,16,"周日",LIGHTBLUE,BLACK,16,0);	//测试显示中文：日
                break;
        }
        x=2;
        LCD_ShowChar((x++)*8,16,SysDate.hour/10+'0',LIGHTBLUE,BLACK,16,0);
        LCD_ShowChar((x++)*8,16,SysDate.hour%10+'0',LIGHTBLUE,BLACK,16,0);
        LCD_ShowChar((x++)*8,16,':',LIGHTBLUE,BLACK,16,0);
        LCD_ShowChar((x++)*8,16,SysDate.min/10+'0',LIGHTBLUE,BLACK,16,0);
        LCD_ShowChar((x++)*8,16,SysDate.min%10+'0',LIGHTBLUE,BLACK,16,0);
        LCD_ShowChar((x++)*8,16,':',LIGHTBLUE,BLACK,16,0);
        LCD_ShowChar((x++)*8,16,SysDate.sec/10+'0',LIGHTBLUE,BLACK,16,0);
        LCD_ShowChar((x++)*8,16,SysDate.sec%10+'0',LIGHTBLUE,BLACK,16,0);
    }
}


uint32_t lastCardCheckTime = 0;
void ControlFun(void)
{
    if ((SysDate.hour*3600+SysDate.min *60+SysDate.min< clockHour2*3600+clockMinu2*60+ clockSec2)&&(SysDate.hour*3600+SysDate.min *60+SysDate.min> clockHour1*3600+clockMinu1*60+ clockSec1))
    {
        mode = 1;
        
    }else{
        mode = 0;				
    }	
    
    
    uint32_t currentTime = HAL_GetTick();

    if(currentTime - lastCardCheckTime > 100)
    {
        lastCardCheckTime = currentTime;
				finger_ctrl();	
        RC522_Start(0, readID, Write_Card_Data);			
    }

}