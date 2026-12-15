#ifndef __KEYPAD_H__
#define __KEYPAD_H__
#include "main.h"

#define key_pad_Set  ON

// 行线配置（输出）—— 实际硬件接线：PB6, PB7, PB8, PB9 作为行输出
#define ROW1_PIN    GPIO_PIN_6
#define ROW2_PIN    GPIO_PIN_7
#define ROW3_PIN    GPIO_PIN_8
#define ROW4_PIN    GPIO_PIN_9
#define ROW_PORT    GPIOB

// 列线配置（输入）—— 实际硬件接线：PA15, PB3, PB4, PB5 作为列输入
#define COL1_PIN    GPIO_PIN_15
#define COL1_PORT   GPIOA
#define COL2_PIN    GPIO_PIN_3
#define COL3_PIN    GPIO_PIN_4
#define COL4_PIN    GPIO_PIN_5
#define COL_PORT    GPIOB

#define KEYPAD_ROWS 4
#define KEYPAD_COLS 4
//按键响应程序，参数是键值
//返回键值：
//         7       8      9      10(A)//注册IC卡
//         4       5      6      11(B)//删除IC卡
//         1       2      3      12(C)//注册指纹
//        14(返回) 0   15(确定)  13(D)//修改密码
// 按键定义
#define KEY_NONE   0xFF
#define KEY_1      14
#define KEY_2      0
#define KEY_3      15
#define KEY_reg    13
#define KEY_4      1
#define KEY_5      2
#define KEY_6      3
#define KEY_del    12
#define KEY_7      4
#define KEY_8      5
#define KEY_9      6
#define KEY_fin    11
#define KEY_set    7
#define KEY_0      8
#define KEY_ent    9
#define KEY_can    10

// 按键回调函数类型
typedef void (*KeyActionCallback)(void);

// 初始化函数
void Keypad_Init(void);
uint8_t Keypad_GetKey(void);
void KEY_Init(void);
uint8_t Keypad_Scan(void);

// 回调系统
void Keypad_RegisterCallback(uint8_t key, KeyActionCallback callback);
void Keypad_HandleKeyPress(uint8_t key);
uint8_t Keypad_GetLastPressedKey(void);
void Keypad_Handle(void);
//uint8_t KEYSCAN(void);
void KeyPress(uint8_t keycode);
/******************************************************************************************/
/* 独立按键 引脚定义 */
#define KEY0_GPIO_PORT                  GPIOB
#define KEY0_GPIO_PIN                   GPIO_PIN_12
#define KEY0_GPIO_CLK_ENABLE()          do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)

#define KEY1_GPIO_PORT                  GPIOB
#define KEY1_GPIO_PIN                   GPIO_PIN_13
#define KEY1_GPIO_CLK_ENABLE()          do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)

#define KEY2_GPIO_PORT                  GPIOB
#define KEY2_GPIO_PIN                   GPIO_PIN_14
#define KEY2_GPIO_CLK_ENABLE()          do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)

#define KEY3_GPIO_PORT                  GPIOB
#define KEY3_GPIO_PIN                   GPIO_PIN_15
#define KEY3_GPIO_CLK_ENABLE()          do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)

#define KEY0        HAL_GPIO_ReadPin(KEY0_GPIO_PORT, KEY0_GPIO_PIN)
#define KEY1        HAL_GPIO_ReadPin(KEY1_GPIO_PORT, KEY1_GPIO_PIN)
#define KEY2        HAL_GPIO_ReadPin(KEY2_GPIO_PORT, KEY2_GPIO_PIN)
#define KEY3        HAL_GPIO_ReadPin(KEY3_GPIO_PORT, KEY3_GPIO_PIN)

#define KEY0_PRES    1
#define KEY1_PRES    2
#define KEY2_PRES    3
#define KEY3_PRES    4
#define WKUP_PRES    5

void KeyScanHandle(void);
void KeyScan(void);
void Display(void);
void DISplaysetvalue(void);
void CotorFun(void);
void finger_ctrl(void);
void WRITE_DATA_TO_FLASH(u8* ID_Buffer,u8 LEN);//数据写入STM32内部FLASH
void READ_DATA_FOR_FLASH(u8* ID_TEMP_Buffer ,u8 LEN);//从STM32内部FLASH读出数据
void CHECK_NEW_MCU(void);
void DataInit();
void Ensure(void);
void getClockState(void);
extern uint8_t finger_Register ,finger_Delete;//指纹标志
extern uint8_t face_Register ,face_Delete;//人脸识别标志
extern uint8_t user_id ;//用户指纹ID
extern uint8_t Register,ICpass ;//注册卡标志
extern uint8_t Delete ;//删除卡标志
extern uint8_t setn ;
extern char str[50];
extern uint8_t clockState,pass,fingerPass,unlockmethod,flag;			//密码正确标志
extern uint8_t CurrentPassword[6];
extern uint8_t InputData[6];
extern uint8_t PressNum;
extern uint8_t TempPassword[6];		//重置密码缓存区
extern uint8_t InitDisplay;//返回主页面标志
extern uint8_t ucArray1_ID[16] ;//存放IC卡号
extern uint8_t ucArray2_ID[16] ;//存放IC卡号
extern uint8_t ucArray3_ID[16] ;//存放IC卡号
#endif


















