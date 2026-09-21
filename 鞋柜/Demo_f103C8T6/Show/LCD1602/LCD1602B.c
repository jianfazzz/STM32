/**
 * @file    lcd1602b.c
 * @brief   LCD1602 驱动，通过 PCF8574 进行 I2C 扩展 IO，LCD 使用 4 位数据模式
 * @note    PCF8574 与 LCD1602 连接关系：
 *          P0 -> RS
 *          P1 -> RW
 *          P2 -> E
 *          P3 -> 背光
 *          P4 ~ P7 -> DB4 ~ DB7
 */

#include "main.h"
#include "lcd1602b.h"

/* I2C 硬件接口对象，供 I2C_xxx 系列函数使用 */
IIC_HardWareTypedef iicpcf8574;

/**
 * PCF8574 输出缓存
 * bit0: RS
 * bit1: RW
 * bit2: E
 * bit3: 背光，1 表示开启
 * bit4 ~ bit7: 当前要发送给 LCD 的高 4 位数据
 *
 * 初值 0x08：E = 0，背光开启，RS = 0，RW = 0
 */
static uint8_t LCD_data = 0x08;

/********************** 基础 LCD 操作函数 **********************/

/**
 * @brief  产生 LCD 使能脉冲 E
 * @note   先将 E 拉高，保持约 1us，再拉低 E。
 *         LCD1602 在 E 下降沿锁存数据。
 */
static void LCD_Enable(void)
{
    LCD_data |= (1 << LCD_E_PIN);      // E = 1
    PCF8574_WriteOneByte(LCD_data);    // 输出到 PCF8574
    delay_us(1);

    LCD_data &= ~(1 << LCD_E_PIN);     // E = 0
    PCF8574_WriteOneByte(LCD_data);    // 输出到 PCF8574
    delay_us(1);
}

/**
 * @brief  向 LCD1602 写入命令
 * @param  cmd: 命令字节
 * @note   4 位数据模式下，一个字节分两次发送：先高 4 位，再低 4 位。
 */
void LCD_Write_Com(uint8_t cmd)
{
    delay_us(16);

    /* RS = 0：命令；RW = 0：写模式 */
    LCD_data &= ~((1 << LCD_RS_PIN) | (1 << LCD_RW_PIN));
    PCF8574_WriteOneByte(LCD_data);
    delay_us(2);

    /* 发送高 4 位：保留低 4 位控制线状态，把命令高 4 位放到 P4~P7 */
    LCD_data = (LCD_data & 0x0F) | (cmd & 0xF0);
    PCF8574_WriteOneByte(LCD_data);
    LCD_Enable();

    /* 发送低 4 位：原低 4 位移到高 4 位后发送 */
    cmd <<= 4;
    LCD_data = (LCD_data & 0x0F) | (cmd & 0xF0);
    PCF8574_WriteOneByte(LCD_data);
    delay_us(2);
    LCD_Enable();
}

/**
 * @brief  向 LCD1602 写入数据
 * @param  dat: 要显示的数据字节
 * @note   4 位数据模式下，一个字节分两次发送：先高 4 位，再低 4 位。
 */
void LCD_Write_Data(uint8_t dat)
{
    delay_us(16);

    /* RS = 1：数据；RW = 0：写模式 */
    LCD_data = (LCD_data | (1 << LCD_RS_PIN)) & ~(1 << LCD_RW_PIN);
    PCF8574_WriteOneByte(LCD_data);
    delay_us(2);

    /* 发送高 4 位 */
    LCD_data = (LCD_data & 0x0F) | (dat & 0xF0);
    PCF8574_WriteOneByte(LCD_data);
    delay_us(2);
    LCD_Enable();

    /* 发送低 4 位 */
    dat <<= 4;
    LCD_data = (LCD_data & 0x0F) | (dat & 0xF0);
    PCF8574_WriteOneByte(LCD_data);
    delay_us(2);
    LCD_Enable();
}

/********************** LCD 高级功能函数 **********************/

/**
 * @brief  初始化 LCD1602
 * @note   同时初始化 PCF8574，并配置 LCD 为 4 位总线、2 行显示、5x8 点阵。
 */
void LCD1602_Init(void)
{
    PCF8574_Init(PCF8574_ADDR);        // 初始化 PCF8574，返回值未使用

    PCF8574_WriteOneByte(0x08);        // E = 0，背光开，控制线初始状态

    LCD_Write_Com(0x0F);               // 显示开，光标开，闪烁开
    LCD_Write_Com(0x28);               // 4 位总线，2 行显示，5x8 点阵

    PCF8574_WriteOneByte(0x0C);        // E = 1，背光开，用于初始化时序
    PCF8574_WriteOneByte(0x08);        // E = 0，背光开，进入 4 线模式

    LCD_Write_Com(0x28);               // 再次确认 4 位总线，2 行，5x8 点阵
    LCD_Write_Com(0x01);               // 清屏

    LCD_Write_Com(0x0C);               // 显示开，光标关，闪烁关
    LCD_Write_Com(0x06);               // 输入模式：地址自增，显示不移位
}

/**
 * @brief  在指定位置显示字符串
 * @param  x: 列坐标，从 1 开始；传入 0 时按 1 处理
 * @param  y: 行坐标
 *           y = 0 或 1：第一行
 *           y = 2：第二行
 *           y = 3 或 4：兼容 4 行 LCD 的地址
 * @param  str: 待显示字符串
 */
void LCD_Write_String(uint8_t x, uint8_t y, uint8_t *str)
{
    if (x == 0)
    {
        x = 1;                         // 列位置修正，避免出现 x - 1 下溢
    }

    /* 设置显示 RAM 地址，也就是光标位置 */
    if (y == 0 || y == 1)
    {
        LCD_Write_Com(0x80 + x - 1);   // 第一行
    }
    else if (y == 2)
    {
        LCD_Write_Com(0xC0 + x - 1);   // 第二行
    }
    else if (y == 3)
    {
        LCD_Write_Com(0x94 + x - 1);   // 兼容 4 行 LCD 第三行
    }
    else if (y == 4)
    {
        LCD_Write_Com(0xD4 + x - 1);   // 兼容 4 行 LCD 第四行
    }

    /* 逐个写入字符串 */
    while (*str)
    {
        LCD_Write_Data(*str++);
    }
}

/**
 * @brief  移动光标并设置是否闪烁
 * @param  x: 列坐标
 * @param  y: 行坐标
 * @param  blink: 0 表示不闪烁；非 0 表示闪烁
 */
void LCD_Move_Cursor(uint8_t x, uint8_t y, uint8_t blink)
{
    LCD_Write_String(x, y, "");        // 利用写字符串函数设置 DDRAM 地址，从而移动光标

    /* 0x0F：显示开，光标开，闪烁开；0x0C：显示开，光标关，闪烁关 */
    LCD_Write_Com(blink ? 0x0F : 0x0C);
}

/**
 * @brief  LCD1602 清屏
 */
void LCD1602_Clear(void)
{
    LCD_Write_Com(0x01);               // 清屏命令
    delay_ms(2);                       // 等待 LCD 执行清屏
}

/********************** PCF8574 操作函数 **********************/

/**
 * @brief  初始化 PCF8574
 * @param  addr: PCF8574 写地址，已左移一位
 * @return I2C_WaitAck 的返回值，通常 0 表示 ACK 成功，1 表示失败/无应答
 * @note   初始化完成后将 P0~P7 全部置为高电平。
 */
uint8_t PCF8574_Init(uint8_t addr)
{
    uint8_t temp = 1;                  // 默认失败

    I2C_Start(iicpcf8574);
    I2C_SendByte(iicpcf8574, addr);
    temp = I2C_WaitAck(iicpcf8574);
    I2C_Stop(iicpcf8574);

    PCF8574_WriteOneByte(0xFF);        // 初始化所有 IO 为高电平

    return temp;
}

/**
 * @brief  从 PCF8574 读取一个字节
 * @return 读到的 P0~P7 引脚状态
 */
uint8_t PCF8574_ReadOneByte(void)
{
    uint8_t temp = 0;

    I2C_Start(iicpcf8574);
    I2C_SendByte(iicpcf8574, PCF8574_ADDR | 0x01);  // 读模式地址
    I2C_WaitAck(iicpcf8574);
    temp = I2C_ReceiveByte(iicpcf8574);
    I2C_Stop(iicpcf8574);

    return temp;
}

/**
 * @brief  向 PCF8574 写入一个字节
 * @param  DataToWrite: 要写入 P0~P7 的数据
 */
void PCF8574_WriteOneByte(uint8_t DataToWrite)
{
    I2C_Start(iicpcf8574);
    I2C_SendByte(iicpcf8574, PCF8574_ADDR);         // 写模式地址
    I2C_WaitAck(iicpcf8574);
    I2C_SendByte(iicpcf8574, DataToWrite);
    I2C_WaitAck(iicpcf8574);
    I2C_Stop(iicpcf8574);

    HAL_Delay(1);                      // 保持与 PCF8574 的时序间隔
}

/**
 * @brief  写 PCF8574 的某一位
 * @param  bit: 位号，0 ~ 7
 * @param  sta: 0 表示输出低电平；非 0 表示输出高电平
 * @note   先读回当前状态，再修改对应位，最后写回。
 */
void PCF8574_WriteBit(uint8_t bit, uint8_t sta)
{
    uint8_t data = PCF8574_ReadOneByte();

    data = sta ? (data | (1 << bit)) : (data & ~(1 << bit));
    PCF8574_WriteOneByte(data);
}

/**
 * @brief  读取 PCF8574 的某一位
 * @param  bit: 位号，0 ~ 7
 * @return 0 或 1
 */
uint8_t PCF8574_ReadBit(uint8_t bit)
{
    return (PCF8574_ReadOneByte() & (1 << bit)) ? 1 : 0;
}