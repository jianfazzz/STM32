
#ifndef __KEYPAD_H__
#define __KEYPAD_H__
#include "main.h"

#define key_pad_Set  OFF
#define button_Set	 ON


/******************************************************************************************/
/* 引脚 定义 */

#define KEY0_GPIO_PORT                  GPIOB
#define KEY0_GPIO_PIN                   GPIO_PIN_12
#define KEY0_GPIO_CLK_ENABLE()          do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)   /* PE口时钟使能 */

#define KEY1_GPIO_PORT                  GPIOB
#define KEY1_GPIO_PIN                   GPIO_PIN_13
#define KEY1_GPIO_CLK_ENABLE()          do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)   /* PE口时钟使能 */

#define KEY2_GPIO_PORT                  GPIOB
#define KEY2_GPIO_PIN                   GPIO_PIN_14
#define KEY2_GPIO_CLK_ENABLE()          do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)   /* PE口时钟使能 */

#define KEY3_GPIO_PORT                  GPIOB
#define KEY3_GPIO_PIN                   GPIO_PIN_15
#define KEY3_GPIO_CLK_ENABLE()          do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)   /* PE口时钟使能 */

//#define WKUP_GPIO_PORT                  GPIOC
//#define WKUP_GPIO_PIN                   GPIO_PIN_0
//#define WKUP_GPIO_CLK_ENABLE()          do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)   /* PA口时钟使能 */

/******************************************************************************************/

#define KEY0        HAL_GPIO_ReadPin(KEY0_GPIO_PORT, KEY0_GPIO_PIN)     /* 读取KEY0引脚 */
#define KEY1        HAL_GPIO_ReadPin(KEY1_GPIO_PORT, KEY1_GPIO_PIN)     /* 读取KEY1引脚 */
#define KEY2        HAL_GPIO_ReadPin(KEY2_GPIO_PORT, KEY2_GPIO_PIN)     /* 读取KEY2引脚 */
#define KEY3        HAL_GPIO_ReadPin(KEY3_GPIO_PORT, KEY3_GPIO_PIN)     /* 读取KEY3引脚 */
//#define WK_UP       HAL_GPIO_ReadPin(WKUP_GPIO_PORT, WKUP_GPIO_PIN)     /* 读取WKUP引脚 */


void KEY_Init(void);                /* 按键初始化函数 */
void KeyScanHandle(void);  //按键扫描
void KeyScan(void);//获取当前按键值
void Display(void);
void DISplaysetvalue(void);
void CotorFun(void);
void DisplayTime(void);//显示时间函数
extern uint8_t keyNum[4],setn;
extern char str[50];
extern uint8_t Flag_3s,Flag_5s,Flag_10s;
extern uint8_t clockHour1, clockMinu1, clockSec1; // 闹钟;
extern uint8_t clockHour2, clockMinu2, clockSec2; // 闹钟;
extern uint8_t clockHour3, clockMinu3, clockSec3; // 闹钟;
extern uint8_t warningFlag;
extern uint8_t temperature,hum;
extern uint16_t weightMin;
extern uint16_t AhumMax,BhumMax,ChumMax ,DhumMax;
extern uint16_t Anum,Bnum,Cnum,Dnum;
#endif







