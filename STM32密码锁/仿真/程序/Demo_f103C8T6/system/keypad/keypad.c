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


#endif



uint8_t setn = 0;

char str[50];
//定义标识
uint8_t FlagKeyPress = 0;  //有键按下标志，处理完毕清0
uint8_t keycode;    //按键值获取变量
uint8_t operation=0;		//操作标志位
uint8_t pass=0;			//密码正确标志
uint8_t ICpass=0;			//IC正确标志
uint8_t fingerPass=0,fingerFlag = 0,unlockmethod = 0,flag = 0;			//指纹正确标志

uint8_t clockState = 0;      // 锁状态
uint8_t CurrentPassword[6]={0,0,0,0,0,0}; 														//当前密码值
uint8_t InputData[6]={0,0,0,0,0,0};			 //输入密码暂存区
uint8_t initpassword[6]={0,0,0,0,0,0};
uint8_t TempPassword[6];		//重置密码缓存区
uint8_t PressNum=0;			   //密码输入位数记数
uint8_t ReInputEn=0;		 //重置输入充许标志	
uint8_t ReInputCont; 			//重新输入计数
uint8_t ErrorCont;			//错误次数计数
uint8_t InitDisplay=1;//返回主页面标志


uint8_t finger_Register = 0,finger_Delete=0;//指纹标志
uint8_t face_Register = 0,face_Delete=0,face_flag=0;;//人脸识别标志
uint8_t user_id = 0;//用户指纹ID
uint8_t Register = 0;//注册卡标志
uint8_t Delete = 0;//删除卡标志
uint8_t ucArray1_ID[16] = {0};//存放IC卡号
uint8_t ucArray2_ID[16] = {0};//存放IC卡号
uint8_t ucArray3_ID[16] = {0};//存放IC卡号

void DataInit()
{
	  unsigned char i=0;				//密码输入位数记数
	  PressNum=0;				//密码输入位数记数
		for(i=0;i<6;i++)InputData[i]=0;    //密码暂存区清零
}
void display_user_id()//显示指纹ID
{
    sprintf(str,"Users id%d reg",user_id);
    LCD_ShowString(8, 48, (uint8_t *)str, RED, BLACK, 16, 0);
}
//========================重置密码==================================================
//==================================================================================
void ResetPassword(void)
{
	unsigned char i=0;
    	if(ReInputEn==1)
			{
					if(PressNum==6)// 新密码必须为6
					{
							ReInputCont++;				
							if(ReInputCont==2)
							{
                if((TempPassword[0]==InputData[0])&&(TempPassword[1]==InputData[1])&&(TempPassword[2]==InputData[2])&&  
									 (TempPassword[3]==InputData[3])&&(TempPassword[4]==InputData[4])&&(TempPassword[5]==InputData[5]))  //将两次输入的新密码作对比
										{
												LCD_ShowString(0,16,(uint8_t *)"    Reset OK    ",MAGENTA,BLACK,16,0);
												BuzzerRingsNum(2);
												WRITE_DATA_TO_FLASH(TempPassword,6);  				// 将新密码写入STM32内部FLASH
												delay_ms(100);
												READ_DATA_FOR_FLASH(CurrentPassword,6); 			//从STM32内部FLASH里读出存储密码
												delay_ms(1000);
												LCD_ShowString(0,16,(uint8_t *)"password:       ",MAGENTA,BLACK,16,0);
										}
										else//两次输入的密码不一致
										{
												BuzzerRingsNum(3);//蜂鸣器响3声
												LCD_ShowString(0,16,(uint8_t *)"      error     ",MAGENTA,BLACK,16,0);
												delay_ms(1000);
												LCD_ShowString(0,16,(uint8_t *)"password:       ",MAGENTA,BLACK,16,0);
										}
										ReInputEn=0;			//关闭重置功能
										ReInputCont=0;
	
							}
							else
							{
								BuzzerRingsNum(1);
								LCD_ShowString(0,16,(uint8_t *)"input again     ",MAGENTA,BLACK,16,0);
								for(i=0;i<6;i++)
								{
									TempPassword[i]=InputData[i];		//将第一次输入的数据暂存起来						
								}
							}
							DataInit();  //将输入数据计数器清零
					 }
				}
}
//=======================取消所有操作============================================
void Cancel(void)
{		
	unsigned char i;

	LCD_ShowString(0,16,(uint8_t *)"password:       ",MAGENTA,BLACK,16,0);
	BuzzerRingsNum(2);				//提示音,响两声
	for(i=0;i<6;i++)InputData[i]=0;    //密码暂存区清零
	BEEP(OFF);					//报警关
	pass=0;					//密码正确标志清零
	ReInputEn=0;			//重置输入充许标志清零
	ErrorCont=0;			//密码错误输入次数清零
	ReInputCont=0;			//重置密码输入次数清零 
	PressNum=0;					//输入位数计数器清零
	ICpass = 0;
	fingerPass = 0;
	InitDisplay=1;
}


//==========================确认键，并通过相应标志位执行相应功能===============================
void Ensure(void)
{
	  if(PressNum == 6)//必须输入6位数密码才有效
		{
			  if((InputData[0]==9)&&(InputData[1]==8)&&(InputData[2]==7)&&(InputData[3]==6)&&(InputData[4]==5)&&(InputData[5]==4))//管理员密码987654
				{
						 // ========== 进入重置密码模式 ==========
            ReInputEn = 1;          // 开启重置流程
            ReInputCont = 0;        // 重置输入次数清零（第一次输入）
						LCD_ShowString(0,16,(uint8_t *)"input new pwd   ",MAGENTA,BLACK,16,0);
            BuzzerRingsNum(1);      // 提示音
            DataInit();             // 清空当前输入缓冲区（PressNum清零，InputData清零）
            // 注意：不要在此处调用 Cancel()，否则会清除 ReInputEn
            return;                 // 直接返回，不再执行后续普通密码判断
				}
				else
				{
						if((InputData[0]==CurrentPassword[0])&&(InputData[1]==CurrentPassword[1])&&(InputData[2]==CurrentPassword[2])&&  
							 (InputData[3]==CurrentPassword[3])&&(InputData[4]==CurrentPassword[4])&&(InputData[5]==CurrentPassword[5]))  //密码匹配正确
						{ 
										LCD_ShowString(0,16,(uint8_t *)"      open      ",MAGENTA,BLACK,16,0);
										pass = 1;						//密码正确标志
										BuzzerRingsNum(2);				//提示音,响两声
					
						}
						else
						{
							pass = 0;
							  ErrorCont++;
							  LCD_ShowString(0,16,(uint8_t *)"      error     ",MAGENTA,BLACK,16,0);
							  if(ErrorCont==3)//错误输入计数达三次时，报警
								{
									   do
										{
											LCD_ShowString(0,16,(uint8_t *)"Keyboard Locked!",MAGENTA,BLACK,16,0);
												BEEP_DOING();
												delay_ms(55);
										}while(1);
								}
								else
								{
									  /////////////////////密码输错一次，蜂鸣器长响一声
										BEEP(1);
										delay_ms(1000);
										BEEP(0);
										LCD_ShowString(0,16,(uint8_t *)"password:       ",MAGENTA,BLACK,16,0);
								}
						}
				}
				DataInit();  //将输入数据计数器清零，为下一次输入作准备
		}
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
        if(setn==0){
						if(PressNum < 6)                   					//当输入的密码少于6位时，接受输入并保存，大于6位时则无效。
						{  
							LCD_ShowString(0,16,(uint8_t *)"input:          ",MAGENTA,BLACK,16,0);
							BuzzerRingsNum(1);								//按键提示音						
							for(i=0; i<=PressNum; i++)
							{
								LCD_ShowChar(48+i*8,16,'*',MAGENTA,BLACK,16,0);//显示*号
							}
							InputData[PressNum]=keycode;		//存储密码
							PressNum++;
						}
						else										//输入数据位数大于6后，忽略输入
						{
							PressNum=6;
						}
				}		
					break;
			case 10:   //A键
					setn ++;
				if(setn <= 2)
				{
					LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
					DISplaysetvalue();
				}else{
					setn = 0;
					finger_Register = 0;
					finger_Delete = 0;
					Register = 0;
					Delete = 0;
					LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
					LCD_ShowString(0,16,(uint8_t *)"password:       ",MAGENTA,BLACK,16,0);
				}
					break;
		case 11:	//B键  注册
						if(setn == 1)
						{
							// 如果当前在删除模式，先退出删除模式
							if(finger_Delete == 1)
							{
								finger_Delete = 0;
								LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
								return;
							}
							
							finger_Register = !finger_Register;
							if(finger_Register == 1)
							{
								LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
								display_user_id();
								LCD_ShowString(0,0,(uint8_t *)"Reg Mode",MAGENTA,BLACK,16,0);// 显示注册模式
							}
							else
							{
								LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
							}
						}
						if(setn == 2)
            {
                Register = !Register;
                Delete = 0;
                if(Register == 1)
                {
                    LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
									LCD_ShowString(8,0,(uint8_t *)" Add IC MODE",MAGENTA,BLACK,16,0);
                }
                else 
                {
                    LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
                }
            }
					DISplaysetvalue();   //显示设置值			
					break;
		case 12:	//C键  删除
					if(setn == 1)
            {
               // 如果当前在注册模式，先退出注册模式
							if(finger_Register == 1)
							{
								finger_Register = 0;
								LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
							}
							
							// 切换删除模式
							finger_Delete = !finger_Delete;
							
							if(finger_Delete == 1)
							{
								// 进入删除模式
								LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
								LCD_ShowString(0,0,(uint8_t *)"Delete Mode",MAGENTA,BLACK,16,0);
								LCD_ShowString(0,16,(uint8_t *)"Scan to delete",MAGENTA,BLACK,16,0);
							}
							else
							{
								// 退出删除模式
								LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
							}
            }
						
						if(setn == 2)
            {
                Delete = !Delete;
                Register = 0;
                if(Delete == 1)
                {
                    LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
									LCD_ShowString(8,0,(uint8_t *)"Delete IC MODE",MAGENTA,BLACK,16,0);
                }
                else 
                {
                    LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
                }
            }
					DISplaysetvalue();   //显示设置值			
					break;
    case 13:   //D键
						if(setn==0)
						{
							fingerFlag = 1;
						}
          break;
		case 14:   //*键		
			  if(setn==0){
						Cancel();
				}						
          break;
    case 15:   //#键
			if(setn==0){
					if (ReInputEn == 1) {
							ResetPassword(); // 在重置模式下直接处理
					} else {
							Ensure(); // 正常模式下的确认
					}
			}
          break;

    }
}

void DISplaysetvalue(void)
{
uint8_t i;

	if(setn == 1 && finger_Register == 0 && finger_Delete == 0)
	{
		LCD_ShowString(16,0,(uint8_t *)"FINGER MODE",MAGENTA,BLACK,16,0);
		LCD_ShowString(32,16,(uint8_t *)"  ADD  ",MAGENTA,BLACK,16,0);
		LCD_ShowString(32,32,(uint8_t *)" DELETE",MAGENTA,BLACK,16,0);
	
	}
	if(setn == 2 && Register == 0 && Delete == 0)
	{
		LCD_ShowString(32,0,(uint8_t *)"IC MODE",MAGENTA,BLACK,16,0);
		LCD_ShowString(32,16,(uint8_t *)"  ADD  ",MAGENTA,BLACK,16,0);
		LCD_ShowString(32,32,(uint8_t *)" DELETE",MAGENTA,BLACK,16,0);

	}
}

void Display(void)
{
	LCD_PicShow();
	LCD_ShowString(0, 0, (uint8_t *)"===Coded Lock===", RED, BLACK, 16, 0);

}

void finger_ctrl(void)
{
//    uint8_t ret;
//    if(PS_Sta == 1)//感应到有手指按上去
//		{
//			if(setn == 1)
//			{
//				if (finger_Register == 1)//指纹注册模式
//				{
//						ret = AS608_Add_Fingerprint(user_id);//指纹添加新用户
//						if (ret == 0)
//						{
//								user_id++;
//								if (user_id > 9)//最多录9个指纹
//										user_id = 0;

//								display_user_id();//显示
//								BuzzerRingsNum(1);//蜂鸣器响
//								
//								finger_Register = 0;
//								delay_ms(1000);
//								LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
//								LCD_ShowString(16,0,(uint8_t *)"FINGER MODE",MAGENTA,BLACK,16,0);
//								LCD_ShowString(32,16,(uint8_t *)"  ADD  ",MAGENTA,BLACK,16,0);
//								LCD_ShowString(32,32,(uint8_t *)" DELETE",MAGENTA,BLACK,16,0);
//	
//						}
//						else
//						{
//							LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
//							finger_Register = 0;
//								// 注册失败处理
//								LCD_ShowString(0,48,(uint8_t *)"Reg Failed!",MAGENTA,BLACK,16,0);
//								BuzzerRingsNum(3);
//								delay_ms(1000);
//								LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
//								LCD_ShowString(16,0,(uint8_t *)"FINGER MODE",MAGENTA,BLACK,16,0);
//								LCD_ShowString(32,16,(uint8_t *)"  ADD  ",MAGENTA,BLACK,16,0);
//								LCD_ShowString(32,32,(uint8_t *)" DELETE",MAGENTA,BLACK,16,0);
//								
//						}
//				}
//				else if (finger_Delete == 1)//删除模式
//				{
//						unsigned short ret_userid = AS608_Find_Fingerprint();//扫描指纹
//						
//						if (ret_userid != 0xFFFE)//说明识别到指纹
//						{
//								// 直接删除识别到的指纹
//								FINGERPRINT_Cmd_Delete_Model(ret_userid);
//								
//								// 显示删除成功
//								LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
//							 sprintf(str,"ID:%d deleted",ret_userid);
//								LCD_ShowString(8, 48, (uint8_t *)str, RED, BLACK, 16, 0);
//							
//								BuzzerRingsNum(2);
//								
//								delay_ms(1000);
//								
//								// 返回删除模式主界面
//							finger_Delete = 0;
//								LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
//								LCD_ShowString(16,0,(uint8_t *)"FINGER MODE",MAGENTA,BLACK,16,0);
//								LCD_ShowString(32,16,(uint8_t *)"  ADD  ",MAGENTA,BLACK,16,0);
//								LCD_ShowString(32,32,(uint8_t *)" DELETE",MAGENTA,BLACK,16,0);
//						}
//						else
//						{
//								// 识别失败
//								LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
//								LCD_ShowString(32,16,(uint8_t *)"Scan failed",MAGENTA,BLACK,16,0);
//								LCD_ShowString(32,32,(uint8_t *)"Try again",MAGENTA,BLACK,16,0);
//							
//								BEEP_DOING();
//								delay_ms(500);
//								
//								// 返回删除模式主界面
//							finger_Delete = 0;
//								LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
//								LCD_ShowString(16,0,(uint8_t *)"FINGER MODE",MAGENTA,BLACK,16,0);
//								LCD_ShowString(32,16,(uint8_t *)"  ADD  ",MAGENTA,BLACK,16,0);
//								LCD_ShowString(32,32,(uint8_t *)" DELETE",MAGENTA,BLACK,16,0);
//						}
//				}
//			}else if(setn == 0 && finger_Register == 0 && finger_Delete == 0 && fingerFlag == 1) // 正常识别模式
//				{
//						unsigned short ret_userid = AS608_Find_Fingerprint();//扫描指纹
//						if (ret_userid != 0xFFFE)//说明识别到指纹
//						{
//								LCD_ShowString(0,16,(uint8_t *)"      open      ",MAGENTA,BLACK,16,0);
//							
//								fingerPass = 1;						//密码正确标志
//								BuzzerRingsNum(2);				//提示音,响两声
//						}
//						else
//						{
//							fingerPass = 0;
//								// 识别失败
//							LCD_ShowString(0,16,(uint8_t *)"      error     ",MAGENTA,BLACK,16,0);
//							BEEP(ON);
//							delay_ms(1000);
//							BEEP(OFF);
//							LCD_ShowString(0,16,(uint8_t *)"password:       ",MAGENTA,BLACK,16,0);
//						}
//						fingerFlag = 0;
//				}
//		}
}

uint32_t lastCardCheckTime = 0;
void CotorFun(void)
{			

			static uint8_t last_pass = 0,last_fingerPass = 0;
			static uint8_t last_ICpass = 0;
			static uint8_t last_faceReco = 0;

		uint32_t currentTime = HAL_GetTick();

//	if(setn == 0 || setn == 2)
//	{
//    if(currentTime - lastCardCheckTime > 100)
//    {
//        lastCardCheckTime = currentTime;
//        RC522_Start(0, readID, Write_Card_Data);
//    }
//		
//	}
	if(setn == 0)
	{
			getClockState();
		if(pass==1 || fingerPass == 1 || ICpass == 1){
				RELAY(ON);
		}else{
			flag = 0;
				RELAY(OFF);	
		}	
		if(pass==1)
		{
			unlockmethod = 1;
		}else if(fingerPass == 1)
		{
			unlockmethod = 2;
		}else if(ICpass == 1)
		{
			unlockmethod = 3;
		}else
		{
			unlockmethod = 0;
		}
		// 检测上升沿
				if ((pass == 1 && last_pass == 0) ||(ICpass == 1 && last_ICpass == 0)
						|| (fingerPass == 1 && last_fingerPass == 0)) 
				{
						flag = 1;
					
				}
				else
				{
		
				}

				// 更新上次状态
				last_pass = pass;
				last_fingerPass = fingerPass;
				last_ICpass = ICpass;
			}

}

void getClockState(void)//获取门锁当前状态
{
	clockState = (pass==1 || fingerPass == 1 || ICpass == 1) ? 1 : 0;
}


#define FLASH_SAVE_ADDR   0X0800F000 				//设置FLASH 保存地址(必须为偶数)

#define MAX_PEOPLE   5 //最大存储5张IC卡
#define SIZE 10


void WRITE_DATA_TO_FLASH(uint8_t* ID_Buffer,uint8_t LEN)//密码写入STM32内部FLASH
{
		Flash_WriteData(FLASH_SAVE_ADDR + 0x10*MAX_PEOPLE*2,(uint16_t*)ID_Buffer,LEN); 
    delay_ms(100);                             //内部FLASH寿命不长，防止误操作反复擦写
}

void READ_DATA_FOR_FLASH(uint8_t* ID_TEMP_Buffer ,uint8_t LEN)//从STM32内部FLASH读出密码
{
		Flash_ReadData(FLASH_SAVE_ADDR + 0x10*MAX_PEOPLE*2,(uint16_t*)ID_TEMP_Buffer,LEN);
}

void CHECK_NEW_MCU(void) {
    uint8_t comper_str[6];
    Flash_ReadData(FLASH_SAVE_ADDR, (uint16_t*)comper_str, 5);
    if(strstr((char *)comper_str,"FDYDZ") == NULL) {
        Flash_WriteData(FLASH_SAVE_ADDR, (uint16_t*)"FDYDZ", 5);
        // 新增：写入默认密码 6个0
        uint8_t default_pwd[6] = {0,0,0,0,0,0};
        WRITE_DATA_TO_FLASH(default_pwd, 6); // 写入密码存储区
        delay_ms(10);
    }
    READ_DATA_FOR_FLASH(CurrentPassword, 6);
}
