#ifndef __SHT20_h__
#define __SHT20_h__

#include "main.h"


#define IICSHT20_GPIO_PORT               GPIOA
#define IICSHT20_GPIO_SCL                GPIO_PIN_6
#define IICSHT20_SCL_ENABLE()       do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)             /* PA口时钟使能 */

#define IICSHT20_GPIO_PORT               GPIOA
#define IICSHT20_GPIO_SDA                GPIO_PIN_5
#define IICSHT20_SDA_ENABLE()       do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)             /* PA口时钟使能 */


/* ===================== SHT20 通信协议 ===================== */

/* IIC 从机地址：7 位地址 0x40，左移 1 位得到写地址，读地址 = 写地址 | 0x01 */
#define SHT20_ADDRESS                       (0x40 << 1)

/* SHT20 命令字 */
#define SHT20_CMD_TRIG_TEMP_HOLD            0xE3    /* 触发温度测量（Hold Master）   */
#define SHT20_CMD_TRIG_HUMI_HOLD            0xE5    /* 触发湿度测量（Hold Master）   */
#define SHT20_CMD_TRIG_TEMP_NOHOLD          0xF3    /* 触发温度测量（No Hold Master）*/
#define SHT20_CMD_TRIG_HUMI_NOHOLD          0xF5    /* 触发湿度测量（No Hold Master）*/
#define SHT20_CMD_WRITE_USER_REG            0xE6    /* 写用户寄存器                  */
#define SHT20_CMD_READ_USER_REG             0xE7    /* 读用户寄存器                  */
#define SHT20_CMD_SOFT_RESET                0xFE    /* 软复位                        */

/* 用户寄存器（User Register）位定义 */
#define SHT20_USER_REG_RES_MASK             0x81    /* 分辨率控制位：bit7 + bit0     */
#define SHT20_USER_REG_RES_T14_H12          0x00    /* RH 12bit / T 14bit（默认）    */
#define SHT20_USER_REG_RES_T12_H8           0x01    /* RH  8bit / T 12bit            */
#define SHT20_USER_REG_RES_T13_H10          0x80    /* RH 10bit / T 13bit            */
#define SHT20_USER_REG_RES_T11_H11          0x81    /* RH 11bit / T 11bit            */
#define SHT20_USER_REG_HEATER_ON            0x04    /* 使能片上加热器                */
#define SHT20_USER_REG_HEATER_OFF           0x00    /* 关闭加热器                    */
#define SHT20_USER_REG_OTP_RELOAD_DIS       0x02    /* 禁止 OTP 重载（推荐置 1）     */

/* 测量最大耗时（14bit 温度 / 12bit 湿度，留足余量） */
#define SHT20_TEMP_MEASURE_TIME             100     /* ms，14bit 温度典型 66ms/最大 85ms */
#define SHT20_HUMI_MEASURE_TIME             50      /* ms，12bit 湿度典型 22ms/最大 29ms */

/* 返回状态 */
#define SHT20_OK                            0
#define SHT20_ERR_ACK                       1       /* 无应答（器件不存在或总线忙）   */
#define SHT20_ERR_CRC                       2       /* CRC 校验失败                  */

/* ===================== 对外接口 ===================== */

void    SHT20_Init(void);                                   /* 初始化：软复位 + 默认配置    */
void    SHT20_SoftReset(void);                              /* 软复位                       */
uint8_t SHT20_ReadUserReg(uint8_t *pReg);                   /* 读用户寄存器                 */
uint8_t SHT20_WriteUserReg(uint8_t reg);                    /* 写用户寄存器                 */
uint8_t SHT20_SetResolution(uint8_t res);                   /* 设置测量分辨率               */

uint8_t SHT20_ReadTemperature(float *pTemp);                /* 读取温度（℃）                */
uint8_t SHT20_ReadHumidity(float *pHumi);                   /* 读取湿度（%RH）              */
uint8_t SHT20_ReadTempHumi(float *pTemp, float *pHumi);     /* 同时读取温度和湿度           */

int16_t SHT20_GetTemperature_x10(void);                     /* 温度×10，整数，便于显示      */
uint16_t SHT20_GetHumidity_x10(void);                       /* 湿度×10，整数，便于显示      */


#endif
