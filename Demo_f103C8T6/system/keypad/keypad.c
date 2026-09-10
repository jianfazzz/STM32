#include "main.h"
#include "keypad.h"

void Keypad_Handle(void)
{
#if(key_pad_Set)	
	Keypad_HandleKeyPress(Keypad_GetKey());	
#endif	
#if(button_Set)	
//	  Process_Button_Events();
#endif	
}	

static uint8_t last_pressed_key = KEY_NONE;
uint8_t Keypad_GetLastPressedKey(void) {
    return last_pressed_key;
}

#if(key_pad_Set)

// 消抖变量
static uint8_t debounce_counter = 0;
static uint8_t last_key = KEY_NONE;
static uint8_t current_key = KEY_NONE;

// 回调函数数组
static KeyActionCallback keyCallbacks[16] = {NULL};

/*************** HAL库实现的底层硬件操作函数 ***************/
static void PA15_AND_PB3_5OUT_AND_PB6_9IN(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    // PA15 推挽输出
    GPIO_InitStruct.Pin = GPIO_PIN_15;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    // PB3, PB4, PB5 推挽输出
    GPIO_InitStruct.Pin = GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    // PB6, PB7, PB8, PB9 下拉输入
    GPIO_InitStruct.Pin = GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

static void PA15_AND_PB3_5IN_AND_PB6_9OUT(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    // PA15 下拉输入
    GPIO_InitStruct.Pin = GPIO_PIN_15;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    // PB3, PB4, PB5 下拉输入
    GPIO_InitStruct.Pin = GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    // PB6, PB7, PB8, PB9 推挽输出
    GPIO_InitStruct.Pin = GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

static uint8_t KEYSCAN(void)
{
    uint8_t row, col;

    // 先确保所有行输出高电平（空闲状态）
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5, GPIO_PIN_SET);

    for (row = 0; row < 4; row++) {
        // 将当前行置低
        if (row == 0) HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_RESET);
        else if (row == 1) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, GPIO_PIN_RESET);
        else if (row == 2) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_RESET);
        else if (row == 3) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_RESET);

        // 短暂延时等待电平稳定
        for (volatile int i = 0; i < 100; i++);

        // 读取列线（检测低电平）
        if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_6) == GPIO_PIN_RESET) col = 0;
        else if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_7) == GPIO_PIN_RESET) col = 1;
        else if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_8) == GPIO_PIN_RESET) col = 2;
        else if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_9) == GPIO_PIN_RESET) col = 3;
        else {
            // 当前行无按键，恢复该行为高电平，继续扫描下一行
            if (row == 0) HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_SET);
            else if (row == 1) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, GPIO_PIN_SET);
            else if (row == 2) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_SET);
            else if (row == 3) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_SET);
            continue;
        }

        // 检测到按键，立刻恢复该行为高电平，并返回键值
        if (row == 0) HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_SET);
        else if (row == 1) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, GPIO_PIN_SET);
        else if (row == 2) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_SET);
        else if (row == 3) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_SET);

        return row * 4 + col;   // 返回键值 (0~15)
    }
    return 99;   // 无键按下
}

// 对外接口：扫描返回原始编号
uint8_t Keypad_Scan(void) {
    return KEYSCAN();
}

// 将原始编号映射到按键宏（根据硬件实际修改）
static uint8_t MapRawToKeypad(uint8_t raw) {
    // 假设 raw 0~15 对应按键布局，请根据实际调整
    const uint8_t mapping[16] = {
        KEY_1,   // raw 0
        KEY_2,   // raw 1
        KEY_3,   // raw 2
        KEY_reg, // raw 3
        KEY_4,   // raw 4
        KEY_5,   // raw 5
        KEY_6,   // raw 6
        KEY_del, // raw 7
        KEY_7,   // raw 8
        KEY_8,   // raw 9
        KEY_9,   // raw 10
        KEY_fin, // raw 11
        KEY_set, // raw 12
        KEY_0,   // raw 13
        KEY_ent, // raw 14
        KEY_can  // raw 15
    };
    if (raw < 16) return mapping[raw];
    return KEY_NONE;
}
static uint8_t key_debounce_state = 0; // 0:空闲, 1:确认按下, 2:等待释放
static uint8_t debounce_cnt = 0;
static uint8_t stable_key = KEY_NONE;
static uint8_t key_event = 0;     // 是否有新按键事件
static uint8_t event_key = KEY_NONE; // 事件对应的按键值

uint8_t Keypad_GetKey(void) {
    uint8_t raw = KEYSCAN();
    uint8_t key = (raw < 16) ? MapRawToKeypad(raw) : KEY_NONE;

    switch (key_debounce_state) {
        case 0: // 空闲
            if (key != KEY_NONE) {
                stable_key = key;          // 保存当前采样
                debounce_cnt = 1;
                key_debounce_state = 1;
            }
            break;
        case 1: // 消抖确认
            if (key == stable_key) {
                if (++debounce_cnt >= 3) {
                    key_debounce_state = 2;
                    event_key = stable_key;   // 产生事件
                    key_event = 1;
                }
            } else {
                // 抖动，重新开始
                stable_key = key;
                debounce_cnt = 1;
            }
            break;
        case 2: // 等待释放
            if (key == KEY_NONE) {
                key_debounce_state = 0;
                stable_key = KEY_NONE;
                debounce_cnt = 0;
            }
            break;
    }
    return KEY_NONE;  // 返回不再使用，改用事件读取
}

uint8_t Keypad_ReadEvent(void) {
    if (key_event) {
        key_event = 0;
        return event_key;
    }
    return KEY_NONE;
}

// 回调注册
void Keypad_RegisterCallback(uint8_t key, KeyActionCallback callback) {
    if (key < 16) keyCallbacks[key] = callback;
}

// 处理按键
void Keypad_HandleKeyPress(uint8_t key) {
    if (key != KEY_NONE) {
        if (keyCallbacks[key] != NULL) {
            keyCallbacks[key]();
        }
    }
}


void KEY_Init(void) {
    // 关闭JTAG以释放PA15, PB3, PB4
    __HAL_RCC_AFIO_CLK_ENABLE();
    __HAL_AFIO_REMAP_SWJ_NOJTAG();  // 禁用JTAG，保留SWD

    // 初始化引脚为行输出列输入状态
    PA15_AND_PB3_5OUT_AND_PB6_9IN();
    // 所有行输出低电平
		// Keypad_Init() 结尾改为：
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5, GPIO_PIN_SET);
}
void KeyPress(uint8_t keycode)
{		
	  uint8_t i;
		keycode = MapRawToKeypad( KEYSCAN());
    switch (keycode)
    {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
		case 9:
					break;
			case 10:   //A键

					break;
		case 11:	//B键
		
					break;
		case 12:	//C键

					break;
    case 13:   //D键

          break;
		case 14:   //*键		
					
          break;
    case 15:   //#键

          break;

    }
}

#endif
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


uint8_t keyNum[4],setn = 0;

void KeyScanHandle(void)  //按键扫描
{
	 if(keyNum[0] == 1) //设置键
	 {
		HAL_Delay(50);
		if(keyNum[0] == 1)
		{
			setn ++;
			if(setn <= 5)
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
			if(setn == 2 && tempMax < 99)tempMax++;			
			DISplaysetvalue();   //显示设置值
			keyNum[1] = 0;
		}
	 }
	 if(keyNum[2] == 1) //减键
	 {
		HAL_Delay(50);
		if(keyNum[2] == 1)
		{
//			if(setn == 1 )fuz=!fuz;		
			if(setn == 2 && tempMax > 0)tempMax--;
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

uint16_t distanceMin = 20,dis;
float distance_filtered = 0.0f;

u8 mode = 0,warningFlag = 0;
uint8_t temperature=50,hum=60;
float tempMax = 35.5;
uint8_t humMax = 60;
uint16_t turll,fuz=0;
char display[16];//显示存储数组

u8 i;
_Array ch2onum={{0},0};
_Array ch2onum1={{0},0};
_Array ch2onum2={{0},0};
void Display(void)
{

	
	
//	  /*PM2.5，替换dustle.c*/
//		float pm25 = Get_dustlevel();
//		sprintf(display,"%.0f ug/m3 ",pm25);
//		OLED_ShowStr(0,4,(uint8_t *)display,2,0);
	
	
	
	
	
//		/*AIR780EX，收固定短信，发短信，替换.c  .h文件，串口缓冲增大*/
//		AIR780_Receivedata();//接收	
//		i++;
//		if(i>255){
//			i=0;
//		}
//		sprintf(display,"%d  ",i);
//		OLED_ShowStr(0,4,(uint8_t *)display,2,0);

	
	
	

	
//		/*JW01，检测CO2，更改usart.c，上电需要预热2到5分钟*/
//		uint16_t co2 = _Wavefiltering(CO2, &ch2onum, 20);				
//		if(UART3_Rx_cnt>255)UART3_Rx_cnt=0;	
//		sprintf(display,"co2:%03dppm ",co2);
//		OLED_ShowStr(0,0,(uint8_t *)display,2,0);
		
	
	
	
	
//		/*TVOC三合一，更改usart.c*/
//		uint16_t co2 = _Wavefiltering(CO2, &ch2onum, 20)* 0.1 ;		
//		float hcho = _Wavefiltering(HCHO, &ch2onum1, 20) * 0.001;		
//		uint16_t voc = _Wavefiltering(VOC, &ch2onum2, 20)* 0.01 ;			
//		if(UART3_Rx_cnt>255)UART3_Rx_cnt=0;	
//		sprintf(display,"co2:%03dppm ",co2);
//		OLED_ShowStr(0,0,(uint8_t *)display,2,0);
//		
//		sprintf(display,"hcho:%.2f mg/m3 ",hcho);
//		OLED_ShowStr(0,2,(uint8_t *)display,2,0);	
//		
//		sprintf(display,"voc:%2dg/mol ",voc);
//		OLED_ShowStr(0,4,(uint8_t *)display,2,0);
	
	
	
	
	
//		/*220V电压电流，更改usart.c,hlw8032.c*/
//		float voltage, current_A, power_W;	
//		if (HLW8032_DataReady) {
//				HLW8032_DataReady = 0;               // 清除标志	
//				uint16_t pf;		
//				HLW8032_GetData(&voltage, &current_A, &power_W, &pf);
//		}
//		
//		sprintf(display,"V:%.2fV  ",voltage);
//		OLED_ShowStr(0, 0,(uint8_t *)display, 2,0);		
//		sprintf(display,"C:%.3fA  ",current_A);
//		OLED_ShowStr(0, 2,(uint8_t *)display, 2,0);	
//		sprintf(display,"P:%.2fW ",power_W);
//		OLED_ShowStr(0, 4,(uint8_t *)display, 2,0);	




	
//		/*矩阵键盘，显示键值*/
//		uint8_t raw = Keypad_Scan();              // 原始物理编号
//		uint8_t mapped = MapRawToKeypad(raw);     // 映射后的逻辑键
//		sprintf(display, "raw:%2d map:%2d ", raw, mapped);
//		OLED_ShowStr(0, 4, (uint8_t*)display, 2, 0);
		
	
	
	
	
//		/*电压电流，替换ina219.c*/
//		uint16_t cur = INA219_ReadCurrent_mA(INA219_ADDRESS);     //获取电流
//	  uint16_t vol = INA219_ReadBusVoltage(INA219_ADDRESS); 		 //获取电压
//	  uint16_t pow = INA219_Readwatt(INA219_ADDRESS); 		 //获取功率
//		sprintf(display,"V:%dmV  ",vol);
//		OLED_ShowStr(0, 0,(uint8_t *)display, 2,0);
	
//		sprintf(display,"C:%dmA  ",cur);
//		OLED_ShowStr(0, 2,(uint8_t *)display, 2,0);

//		sprintf(display,"P:%dmW  ",pow);
//		OLED_ShowStr(0, 4,(uint8_t *)display, 2,0);
	
	
	
	
	
//		/*温度上电85，替换ds18b20.c*/
//	  uint8_t	temperature = DS18B20_Get_Temp()/10;
//	  sprintf(display,"T:%02d",temperature);
//		OLED_ShowStr(0, 0,(uint8_t *)display, 2,0);
//		OLED_ShowCentigrade(32,0);	`
//	

		/*超声波，main.c中断,HC_SR04.c，time.c,ECHO引脚固定为A6*/
    u8 i; 	
    static uint32_t last_tick = 0;
    static uint32_t measure_timeout = 0;
		static uint32_t timeout_tick = 0;  
		
    if (HAL_GetTick() - last_tick >= 100) {
        last_tick = HAL_GetTick();
        HCSR04_StartMeasure();
    }
		
    if (hc_sr04_data.busy) {
        if (timeout_tick == 0) timeout_tick = HAL_GetTick();
        else if (HAL_GetTick() - timeout_tick > 40) {
            hc_sr04_data.busy = 0;        // 强制清零
            timeout_tick = 0;
        }
    } else {
        timeout_tick = 0;
    }
		
    if (HCSR04_IsDataReady()) {
        float new_dist = HCSR04_GetDistance();
        if (new_dist >= 0) {
						distance_filtered = 0.3f * new_dist + 0.7f * distance_filtered;
						dis = (uint16_t)distance_filtered;
        }
    }
    sprintf(display, "G:%02dcm ", dis);
    OLED_ShowStr(0, 2, (u8 *)display, 2, 0);
	


		
		

//		/*浑浊度，不能用uint8_t,改为uint16_t或float*/
//		uint16_t tur = Get_turbidty_level();
//		sprintf(display,"tur:%03d  ",tur);
//		OLED_ShowStr(0, 2,(uint8_t *)display, 2,0);			


		
		

//		/*分贝，替换noile.c*/
//		uint8_t noile = Get_noise_level();
//		sprintf(display,"noile:%03d%%",noile);
//		OLED_ShowStr(0, 2,(uint8_t *)display, 2,0);	
		
	
	
	
	
	
//		if(num1 == 0)
//		{
//			OLED_ShowStr(95,6,(u8 *)"wait",2,0);
//		}else{
//			OLED_ShowStr(95,6,(u8 *)" OK ",2,0);
//		}			
}

void DISplaysetvalue(void)
{

}

void CotorFun(void)
{	

}

