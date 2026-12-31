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

uint8_t MOT_flag=0,motorFlag = 0;


extern volatile uint16_t TIM2_FLAG;
extern volatile uint8_t state;

#define DOOR_TRAVEL_MS    3000U   /* 全关<->全开需 3s，正反转同速同行程 */
#define DOOR_HOLD_MS      10000U  /* 开门到位后固定保持 10s */

typedef enum
{
    DOOR_IDLE = 0,
    DOOR_OPENING,
    DOOR_OPEN_WAIT,
    DOOR_CLOSING
} DoorState_t;

volatile DoorState_t doorState = DOOR_IDLE;
uint32_t openHoldStart = 0;
static int32_t doorPos = 0;        /* 相对位置：0=全关，DOOR_TRAVEL_MS=全开 */
static uint16_t lastTick = 0;

char display[16];//显示存储数组

void HW_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    HW_GPIO_CLK_ENABLE();
    GPIO_InitStruct.Pin = HW_GPIO_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;   /* 红外低电平有效，无人时为高 */
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(HW_GPIO_PORT, &GPIO_InitStruct);
}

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
	if(HW){
			OLED_DrawBMP(112, 0, 120, 2, 1);			
		}else{
			OLED_ShowStr(112,0,(uint8_t*)" ",2,0);
		}
    static int8_t lastShown = -1;
    uint8_t open = motorFlag ? 1U : 0U;

    if(lastShown == (int8_t)open)
        return;
    lastShown = (int8_t)open;

    OLED_CLS();
    OLED_ShowCN(0, 0, 0, 0);    /* 自 */
    OLED_ShowCN(16, 0, 1, 0);   /* 动 */
    OLED_ShowCN(32, 0, 2, 0);   /* 门 */

    if(open){
        OLED_ShowCN(0, 4, 3, 0);   /* 开 */
    }else{
        OLED_ShowCN(0, 4, 4, 0);   /* 关 */
		}
		


}
void DISplaysetvalue(void)
{
	u8 i;

}
/* 自动门控制，主循环调用：有人->正转开门->固定10s->反转关门；关门途中有人则立即重新开门 */
void CotorFun(void)
{
    uint8_t person = (HW == HW_ACTIVE_LEVEL);   /* 低电平表示有人 */
    uint16_t now = TIM2_FLAG;
    uint16_t dt = (uint16_t)(now - lastTick);   /* 距上次调用的毫秒数，16位自然回绕 */
    lastTick = now;

    if(state == 1)
    {
        doorPos += dt;
        if(doorPos > (int32_t)DOOR_TRAVEL_MS) doorPos = DOOR_TRAVEL_MS;
    }
    else if(state == 2)
    {
        doorPos -= dt;
        if(doorPos < 0) doorPos = 0;
    }

    switch(doorState)
    {
        case DOOR_IDLE:
            motorFlag = 0;
            state = 0;
            Coil_OFF;

            if(person)
            {
                state = 1;              /* 正转开门 */
                doorState = DOOR_OPENING;
                motorFlag = 1;
            }
            break;

        case DOOR_OPENING:
            motorFlag = 1;

            if(doorPos >= (int32_t)DOOR_TRAVEL_MS)
            {
                state = 0;              /* 停止 */
                Coil_OFF;
                openHoldStart = HAL_GetTick();
                doorState = DOOR_OPEN_WAIT;
            }
            break;

        case DOOR_OPEN_WAIT:
            /* 固定延时 10s，期间不因红外信号重新计时 */
            if((HAL_GetTick() - openHoldStart) >= DOOR_HOLD_MS)
            {
                state = 2;              /* 反转关门 */
                doorState = DOOR_CLOSING;
                motorFlag = 0;
            }
            break;

        case DOOR_CLOSING:
            if(person)
            {
                state = 1;              /* 立即反转重新开门，回到全开位即停 */
                doorState = DOOR_OPENING;
                motorFlag = 1;
            }
            else if(doorPos <= 0)
            {
                state = 0;              /* 关严停止，位置回到原点 */
                Coil_OFF;
                doorState = DOOR_IDLE;
            }
            break;

        default:
            state = 0;
            Coil_OFF;
            doorState = DOOR_IDLE;
            break;
    }
}
