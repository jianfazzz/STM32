/**
 * @file    lcd1602b.h
 * @brief   LCD1602 + PCF8574 I2C 驱动头文件
 */

#ifndef __LCD1602B_H__
#define __LCD1602B_H__

/* 包含头文件 ----------------------------------------------------------------*/
#include "main.h"

/* 类型定义 ------------------------------------------------------------------*/

/* 宏定义 --------------------------------------------------------------------*/

/* I2C SCL 引脚配置：PC13 */
#define SIIC_SCL_RCC_CLK_ENABLE()         __HAL_RCC_GPIOC_CLK_ENABLE()
#define IICPCF8574_GPIO_SCL               GPIO_PIN_13
#define IICPCF8574_GPIO_PORT              GPIOC

/* I2C SDA 引脚配置：PC14 */
#define SIIC_SDA_RCC_CLK_ENABLE()         __HAL_RCC_GPIOC_CLK_ENABLE()
#define IICPCF8574_GPIO_SDA               GPIO_PIN_14
#define IICPCF8574_GPIO_PORT              GPIOC

/*
 * PCF8574 地址，已左移一位
 * 0x7E：PCF8574AT
 * 0x4E：PCF8574T
 * 常见其他地址：0x40、0x27
 */
#define PCF8574_ADDR    0X4e

/* PCF8574 各个 IO 的功能定义 */
#define RS_IO           0       // P0：LCD RS
#define RW_IO           1       // P1：LCD RW
#define CS_IO           2       // P2：历史命名 CS，实际接 LCD E 使能
#define BL_IO           3       // P3：背光 BackLight
#define P4_IO           4       // P4：LCD DB4
#define P5_IO           5       // P5：LCD DB5
#define P6_IO           6       // P6：LCD DB6
#define P7_IO           7       // P7：LCD DB7

/* LCD 引脚定义，根据实际硬件连接对应 PCF8574 的 IO */
#define LCD_RS_PIN      0       // P0：RS
#define LCD_RW_PIN      1       // P1：RW
#define LCD_E_PIN       2       // P2：E
/* P4 ~ P7：DB4 ~ DB7 */

/* 函数声明 ------------------------------------------------------------------*/

void LCD1602_Init(void);                                         // 初始化 LCD1602
void LCD_Write_Com(uint8_t cmd);                                 // 写命令
void LCD_Write_Data(uint8_t dat);                                // 写数据
void LCD_Write_String(uint8_t x, uint8_t y, uint8_t *str);       // 指定位置写字符串
void LCD1602_Clear(void);                                        // 清屏
void LCD_Move_Cursor(uint8_t x, uint8_t y, uint8_t blink);       // 移动光标并设置闪烁

uint8_t PCF8574_Init(uint8_t addr);                              // 初始化 PCF8574
uint8_t PCF8574_ReadOneByte(void);                               // 读 PCF8574 一个字节
void PCF8574_WriteOneByte(uint8_t DataToWrite);                  // 写 PCF8574 一个字节
void PCF8574_WriteBit(uint8_t bit, uint8_t sta);                 // 写 PCF8574 某一位
uint8_t PCF8574_ReadBit(uint8_t bit);                            // 读 PCF8574 某一位

#endif /* __LCD1602B_H__ */