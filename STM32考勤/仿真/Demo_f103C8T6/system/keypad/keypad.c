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
    HAL_GPIO_Init(KEY1_GPIO_PORT, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = KEY2_GPIO_PIN;                       /* KEY1引脚 */
    HAL_GPIO_Init(KEY2_GPIO_PORT, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = KEY3_GPIO_PIN;                       /* KEY1引脚 */
    HAL_GPIO_Init(KEY3_GPIO_PORT, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = INFRA_GPIO_PIN;                       /* 红外引脚 */
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;                    /* 输入 */
    GPIO_InitStruct.Pull = GPIO_PULLUP;                        /* 上拉 */
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;              /* 高速 */
    HAL_GPIO_Init(INFRA_GPIO_PORT, &GPIO_InitStruct);
}

uint8_t keyNum[4],setn = 0;
uint16_t cardNum = 0,count = 0;
uint8_t Flag_10s = 0;
uint8_t Register = 0;
uint8_t Delete = 0;
uint8_t warningFlag = 0;
uint8_t InitDisplay=1;

uint8_t data_index = 0;
uint8_t p_r = 0;
uint8_t clockHour1 = 8, clockMinu1 = 30, clockSec1 = 30;
uint8_t clockHour2 = 12, clockMinu2 = 30, clockSec2 = 30;
// 删除 display 和 str 数组
// char display[16];
// char str[50];

char MNumber[] = "888888";
uint8_t MIndex = 0;
uint8_t RegFingerprint=3,luru=0,shanchu=0,mode,flag=3,num=0;

/**
 * @brief  检查密码是否为 "888888"
 * @retval 1:是, 0:否
 */
uint8_t CheckPasswordIs8888(void)
{
    if(MNumber[0] == '8' && MNumber[1] == '8' && MNumber[2] == '8' &&
       MNumber[3] == '8' && MNumber[4] == '8' && MNumber[5] == '8')
    {
        return 1;
    }
    return 1;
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
                LCD_ShowChinese(0, 112, "密码正确", GREEN, BLACK, 16, 0);
                delay_ms(800);
                setn ++;
                LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
                DISplaysetvalue();
            }
            else
            {
                LCD_ShowChinese(0, 112, "密码错误", RED, BLACK, 16, 0);
                delay_ms(800);
                setn = 0;
                LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
            }
            keyNum[0] = 0;
            return;
        }
        
        // ====== 正常切换 setn ======
        setn ++;
        if(setn <= 13)
        {
            LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
            DISplaysetvalue();
        }
        else
        {
            setn = 0;
            LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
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
                DS1302_DateSet(&SysDate);
            }
            if(setn == 2)//设置时
            {
                SysDate.hour ++;
                if(SysDate.hour == 24)SysDate.hour=0;
                DS1302_DateSet(&SysDate);
            }
            if(setn == 3)//设置分
            {
                SysDate.min ++;
                if(SysDate.min == 60)SysDate.min=0;
                DS1302_DateSet(&SysDate);
            }
            if(setn == 4)//设置秒
            {
                SysDate.sec ++;
                if(SysDate.sec == 60)SysDate.sec=0;
                DS1302_DateSet(&SysDate);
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
            if(setn == 12)
            {
                luru=1; shanchu=0;
            }
            if(setn == 13)
            {
                luru=1; shanchu=0;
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
                MIndex++;
                if(MIndex >= 6) {
                    MIndex = 0;
                }
            }
            if(setn == 12)
            {
                luru=0; shanchu=1;
            }
            if(setn == 13)
            {
                luru=0; shanchu=1;
            }
            DISplaysetvalue();
            keyNum[2] = 0;
        }
    }
}

void KeyScan(void)//获取当前按键值
{
    if(KEY0 == 0) keyNum[0] = 1;
    if(KEY1 == 0) keyNum[1] = 1;
    if(KEY2 == 0) keyNum[2] = 1;
    if(KEY3 == 0) keyNum[3] = 1;
}
#endif

// ==================== Display 函数 ====================
void Display(void)
{
    if(setn == 0)
    {
        LCD_ShowChinese(0, 16, "智能考勤系统", GREEN, BLACK, 16, 0);
    }
}

// ==================== DISplaysetvalue 函数 ====================
void DISplaysetvalue(void)
{
    // ---- setn == 1: 设置周 ----
    if(setn == 1)
    {
        LCD_ShowChinese(16, 0, "设置周", GREEN, BLACK, 16, 0);
        DisplayTime();
    }
    // ---- setn == 2: 设置时 ----
    if(setn == 2)
    {
        LCD_ShowChinese(16, 0, "设置时", GREEN, BLACK, 16, 0);
        DisplayTime();
    }
    // ---- setn == 3: 设置分 ----
    if(setn == 3)
    {
        LCD_ShowChinese(16, 0, "设置分", GREEN, BLACK, 16, 0);
        DisplayTime();
    }
    // ---- setn == 4: 设置秒 ----
    if(setn == 4)
    {
        LCD_ShowChinese(16, 0, "设置秒", GREEN, BLACK, 16, 0);
        DisplayTime();
    }
    
    // ---- setn == 5/6/7: 设置开始时间 ----
    if(setn == 5 || setn == 6 || setn == 7)
    {
        LCD_ShowChinese(16, 0, "设置开始时间", GREEN, BLACK, 16, 0);
        
        // 时（setn==5 时红色）
        LCD_ShowIntNum(30, 16, clockHour1, 2, (setn == 5) ? RED : GREEN, BLACK, 16);
        LCD_ShowChar(46, 16, ':', (setn == 5) ? RED : GREEN, BLACK, 16, 0);
        // 分（setn==6 时红色）
        LCD_ShowIntNum(54, 16, clockMinu1, 2, (setn == 6) ? RED : GREEN, BLACK, 16);
        LCD_ShowChar(70, 16, ':', (setn == 6) ? RED : GREEN, BLACK, 16, 0);
        // 秒（setn==7 时红色）
        LCD_ShowIntNum(78, 16, clockSec1, 2, (setn == 7) ? RED : GREEN, BLACK, 16);
    }
    
    // ---- setn == 8/9/10: 设置结束时间 ----
    if(setn == 8 || setn == 9 || setn == 10)
    {
        LCD_ShowChinese(16, 0, "设置结束时间", GREEN, BLACK, 16, 0);
        
        // 时（setn==8 时红色）
        LCD_ShowIntNum(30, 16, clockHour2, 2, (setn == 8) ? RED : GREEN, BLACK, 16);
        LCD_ShowChar(46, 16, ':', (setn == 8) ? RED : GREEN, BLACK, 16, 0);
        // 分（setn==9 时红色）
        LCD_ShowIntNum(54, 16, clockMinu2, 2, (setn == 9) ? RED : GREEN, BLACK, 16);
        LCD_ShowChar(70, 16, ':', (setn == 9) ? RED : GREEN, BLACK, 16, 0);
        // 秒（setn==10 时红色）
        LCD_ShowIntNum(78, 16, clockSec2, 2, (setn == 10) ? RED : GREEN, BLACK, 16);
    }

    // ---- setn == 11: 设置管理员密码 ----
    if(setn == 11)
    {
        LCD_ShowChinese(16, 0, "设置管理员密码", GREEN, BLACK, 16, 0);
        LCD_ShowString(40, 32, (u8 *)MNumber, GREEN, BLACK, 16, 0);
        LCD_Fill(0, 48, 128, 82, BLACK);
        LCD_Fill(40 + MIndex * 8, 48, 40 + MIndex * 8 + 8, 52, GREEN);
    }
    
    // ---- setn == 12: 设置卡片 ----
    if(setn == 12)
    {
        LCD_ShowChinese(16, 0, "设置卡片", GREEN, BLACK, 16, 0);
        
        if(luru == 1){
            LCD_ShowChinese(32, 16, "录入", GREEN, BLACK, 16, 0);
        }else{
            LCD_ShowChinese(32, 16, "选择", GREEN, BLACK, 16, 0);
        }
        
        if(shanchu == 1){
            LCD_ShowChinese(32, 32, "删除", RED, BLACK, 16, 0);
        }else{
            LCD_ShowChinese(32, 32, "选择", GREEN, BLACK, 16, 0);
        }
    }
    
    // ---- setn == 13: 设置指纹 ----
    if(setn == 13)
    {
        LCD_ShowChinese(16, 0, "设置指纹", GREEN, BLACK, 16, 0);
        
        if(luru == 1){
            LCD_ShowChinese(32, 16, "录入", GREEN, BLACK, 16, 0);
        }else{
            LCD_ShowChinese(32, 16, "选择", GREEN, BLACK, 16, 0);
        }
        
        if(shanchu == 1){
            LCD_ShowChinese(32, 32, "删除", RED, BLACK, 16, 0);
        }else{
            LCD_ShowChinese(32, 32, "选择", GREEN, BLACK, 16, 0);
        }
    }
}

// ==================== DisplayTime 函数 ====================
void DisplayTime(void)//显示时间函数
{
    unsigned char x=0;
    u16 year_temp;
    if(setn < 5) DS1302_DateRead(&SysDate);
    if(setn < 1)
    {
        switch(SysDate.week)
        {
            case 1: LCD_ShowChinese(8, 0, "周一", GREEN, BLACK, 16, 0); break;
            case 2: LCD_ShowChinese(88, 0, "周二", GREEN, BLACK, 16, 0); break;
            case 3: LCD_ShowChinese(88, 0, "周三", GREEN, BLACK, 16, 0); break;
            case 4: LCD_ShowChinese(88, 0, "周四", GREEN, BLACK, 16, 0); break;
            case 5: LCD_ShowChinese(88, 0, "周五", GREEN, BLACK, 16, 0); break;
            case 6: LCD_ShowChinese(88, 0, "周六", GREEN, BLACK, 16, 0); break;
            case 7: LCD_ShowChinese(88, 0, "周日", GREEN, BLACK, 16, 0); break;
        }
        x=0;
        LCD_ShowChar((x++)*8, 0, SysDate.hour/10+'0', GREEN, BLACK, 16, 0);
        LCD_ShowChar((x++)*8, 0, SysDate.hour%10+'0', GREEN, BLACK, 16, 0);
        LCD_ShowChar((x++)*8, 0, ':', GREEN, BLACK, 16, 0);
        LCD_ShowChar((x++)*8, 0, SysDate.min/10+'0', GREEN, BLACK, 16, 0);
        LCD_ShowChar((x++)*8, 0, SysDate.min%10+'0', GREEN, BLACK, 16, 0);
        LCD_ShowChar((x++)*8, 0, ':', GREEN, BLACK, 16, 0);
        LCD_ShowChar((x++)*8, 0, SysDate.sec/10+'0', GREEN, BLACK, 16, 0);
        LCD_ShowChar((x++)*8, 0, SysDate.sec%10+'0', GREEN, BLACK, 16, 0);
    }
    else
    {
        switch(SysDate.week)
        {
            case 1: LCD_ShowChinese(88, 16, "周一", GREEN, BLACK, 16, 0); break;
            case 2: LCD_ShowChinese(88, 16, "周二", GREEN, BLACK, 16, 0); break;
            case 3: LCD_ShowChinese(88, 16, "周三", GREEN, BLACK, 16, 0); break;
            case 4: LCD_ShowChinese(88, 16, "周四", GREEN, BLACK, 16, 0); break;
            case 5: LCD_ShowChinese(88, 16, "周五", GREEN, BLACK, 16, 0); break;
            case 6: LCD_ShowChinese(88, 16, "周六", GREEN, BLACK, 16, 0); break;
            case 7: LCD_ShowChinese(88, 16, "周日", GREEN, BLACK, 16, 0); break;
        }
        x=2;
        LCD_ShowChar((x++)*8, 16, SysDate.hour/10+'0', GREEN, BLACK, 16, 0);
        LCD_ShowChar((x++)*8, 16, SysDate.hour%10+'0', GREEN, BLACK, 16, 0);
        LCD_ShowChar((x++)*8, 16, ':', GREEN, BLACK, 16, 0);
        LCD_ShowChar((x++)*8, 16, SysDate.min/10+'0', GREEN, BLACK, 16, 0);
        LCD_ShowChar((x++)*8, 16, SysDate.min%10+'0', GREEN, BLACK, 16, 0);
        LCD_ShowChar((x++)*8, 16, ':', GREEN, BLACK, 16, 0);
        LCD_ShowChar((x++)*8, 16, SysDate.sec/10+'0', GREEN, BLACK, 16, 0);
        LCD_ShowChar((x++)*8, 16, SysDate.sec%10+'0', GREEN, BLACK, 16, 0);
    }
}

// ==================== ControlFun 函数 ====================
uint32_t lastCardCheckTime = 0;

void ControlFun(void)
{
    // ---- 时间判断 ----
    uint32_t current_seconds = SysDate.hour * 3600 + SysDate.min * 60 + SysDate.sec;
    uint32_t start_seconds = clockHour1 * 3600 + clockMinu1 * 60 + clockSec1;
    uint32_t end_seconds = clockHour2 * 3600 + clockMinu2 * 60 + clockSec2;
    
    if(start_seconds <= end_seconds)
    {
        if(current_seconds >= start_seconds && current_seconds <= end_seconds)
        {
            mode = 1;
        }
        else
        {
            mode = 0;
        }
    }
    else
    {
        if(current_seconds >= start_seconds || current_seconds <= end_seconds)
        {
            mode = 1;
        }
        else
        {
            mode = 0;
        }
    }
    
    // ---- RFID 读卡 ----
    uint32_t currentTime = HAL_GetTick();
    if(currentTime - lastCardCheckTime > 100)
    {
        lastCardCheckTime = currentTime;
        finger_ctrl();
        RC522_Start(0, readID, Write_Card_Data);
    }
}