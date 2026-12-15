#include "main.h"
#include "sht20.h"

/* SHT20 软件 IIC 实例：引脚 GPIO 初始化与函数指针绑定在 iic.c 的 MX_IIC_Init() 中完成 */
IIC_HardWareTypedef iicsht20;

/**
 * @brief  CRC-8 校验
 *         多项式：x^8 + x^5 + x^4 + 1（0x31），初始值 0x00，SHT20 测量数据使用
 * @param  data 待校验数据缓冲区
 * @param  len  数据长度
 * @return 计算得到的 CRC 值
 */
static uint8_t SHT20_CRC8(const uint8_t *data, uint8_t len)
{
    uint8_t crc = 0x00;
    uint8_t i, j;

    for (i = 0; i < len; i++)
    {
        crc ^= data[i];
        for (j = 0; j < 8; j++)
        {
            if (crc & 0x80)
                crc = (uint8_t)((crc << 1) ^ 0x31);
            else
                crc <<= 1;
        }
    }
    return crc;
}

/**
 * @brief  No Hold Master 模式读取测量原始值（MSB + LSB + CRC）
 * @param  cmd        触发命令（温度 0xF3 / 湿度 0xF5）
 * @param  timeout_ms 等待测量完成的超时时间（ms）
 * @param  pRaw       输出：16 位原始测量值（含低 2 位状态位）
 * @return SHT20_OK / SHT20_ERR_ACK / SHT20_ERR_CRC
 */
static uint8_t SHT20_ReadRaw_NoHold(uint8_t cmd, uint16_t timeout_ms, uint16_t *pRaw)
{
    uint8_t buf[3];   /* buf[0]=MSB, buf[1]=LSB, buf[2]=CRC */
    uint16_t wait = 0;

    /* 1. 发送触发测量命令（No Hold：发完命令即 STOP，器件开始测量） */
    I2C_Start(iicsht20);
    I2C_SendByte(iicsht20, SHT20_ADDRESS);          /* 从机地址 + 写 */
    if (!I2C_WaitAck(iicsht20)) { I2C_Stop(iicsht20); return SHT20_ERR_ACK; }
    I2C_SendByte(iicsht20, cmd);                    /* 测量命令 */
    if (!I2C_WaitAck(iicsht20)) { I2C_Stop(iicsht20); return SHT20_ERR_ACK; }
    I2C_Stop(iicsht20);

    /* 2. 轮询等待测量完成：发送读地址，收到 ACK 表示数据已就绪 */
    while (wait <= timeout_ms)
    {
        HAL_Delay(2);
        wait += 2;

        I2C_Start(iicsht20);
        I2C_SendByte(iicsht20, SHT20_ADDRESS | 0x01);  /* 从机地址 + 读 */
        if (I2C_WaitAck(iicsht20))
            break;                                      /* 收到 ACK，测量完成 */
        I2C_Stop(iicsht20);                             /* 未就绪，停止后重试 */
    }
    if (wait > timeout_ms)
    {
        I2C_Stop(iicsht20);
        return SHT20_ERR_ACK;   /* 超时仍无应答 */
    }

    /* 3. 读取 3 字节：MSB(ACK) -> LSB(ACK) -> CRC(NACK) */
    buf[0] = I2C_ReceiveByte(iicsht20);
    I2C_Ack(iicsht20);
    buf[1] = I2C_ReceiveByte(iicsht20);
    I2C_Ack(iicsht20);
    buf[2] = I2C_ReceiveByte(iicsht20);
    I2C_NoAck(iicsht20);
    I2C_Stop(iicsht20);

    /* 4. CRC 校验 */
    if (SHT20_CRC8(buf, 2) != buf[2])
        return SHT20_ERR_CRC;

    *pRaw = ((uint16_t)buf[0] << 8) | buf[1];
    return SHT20_OK;
}

/**
 * @brief  SHT20 软复位（复位后恢复默认配置，最长 15ms）
 */
void SHT20_SoftReset(void)
{
    I2C_Start(iicsht20);
    I2C_SendByte(iicsht20, SHT20_ADDRESS);
    if (I2C_WaitAck(iicsht20))
    {
        I2C_SendByte(iicsht20, SHT20_CMD_SOFT_RESET);
        I2C_WaitAck(iicsht20);
    }
    I2C_Stop(iicsht20);
    HAL_Delay(15);
}

/**
 * @brief  读用户寄存器
 * @param  pReg 输出：寄存器当前值
 * @return SHT20_OK / SHT20_ERR_ACK
 */
uint8_t SHT20_ReadUserReg(uint8_t *pReg)
{
    uint8_t val;

    I2C_Start(iicsht20);
    I2C_SendByte(iicsht20, SHT20_ADDRESS);
    if (!I2C_WaitAck(iicsht20)) { I2C_Stop(iicsht20); return SHT20_ERR_ACK; }
    I2C_SendByte(iicsht20, SHT20_CMD_READ_USER_REG);
    if (!I2C_WaitAck(iicsht20)) { I2C_Stop(iicsht20); return SHT20_ERR_ACK; }

    I2C_Start(iicsht20);
    I2C_SendByte(iicsht20, SHT20_ADDRESS | 0x01);
    if (!I2C_WaitAck(iicsht20)) { I2C_Stop(iicsht20); return SHT20_ERR_ACK; }
    val = I2C_ReceiveByte(iicsht20);
    I2C_NoAck(iicsht20);
    I2C_Stop(iicsht20);

    *pReg = val;
    return SHT20_OK;
}

/**
 * @brief  写用户寄存器
 * @param  reg 要写入的值
 * @return SHT20_OK / SHT20_ERR_ACK
 */
uint8_t SHT20_WriteUserReg(uint8_t reg)
{
    I2C_Start(iicsht20);
    I2C_SendByte(iicsht20, SHT20_ADDRESS);
    if (!I2C_WaitAck(iicsht20)) { I2C_Stop(iicsht20); return SHT20_ERR_ACK; }
    I2C_SendByte(iicsht20, SHT20_CMD_WRITE_USER_REG);
    if (!I2C_WaitAck(iicsht20)) { I2C_Stop(iicsht20); return SHT20_ERR_ACK; }
    I2C_SendByte(iicsht20, reg);
    if (!I2C_WaitAck(iicsht20)) { I2C_Stop(iicsht20); return SHT20_ERR_ACK; }
    I2C_Stop(iicsht20);
    return SHT20_OK;
}

/**
 * @brief  设置测量分辨率（仅修改分辨率相关位，保留其他位）
 * @param  res 分辨率配置：SHT20_USER_REG_RES_T14_H12 / T12_H8 / T13_H10 / T11_H11
 * @return SHT20_OK / SHT20_ERR_ACK
 */
uint8_t SHT20_SetResolution(uint8_t res)
{
    uint8_t reg;

    if (SHT20_ReadUserReg(&reg) != SHT20_OK)
        return SHT20_ERR_ACK;

    reg &= ~SHT20_USER_REG_RES_MASK;
    reg |= (res & SHT20_USER_REG_RES_MASK);
    return SHT20_WriteUserReg(reg);
}

/**
 * @brief  SHT20 初始化：软复位 + 禁止 OTP 重载（推荐配置，分辨率保持默认 T14/H12）
 */
void SHT20_Init(void)
{
    uint8_t reg;

    SHT20_SoftReset();
    HAL_Delay(15);

    /* 读寄存器，置位“禁止 OTP 重载”位，其余保持复位后的默认值 */
    if (SHT20_ReadUserReg(&reg) == SHT20_OK)
    {
        reg |= SHT20_USER_REG_OTP_RELOAD_DIS;
        SHT20_WriteUserReg(reg);
    }
}

/**
 * @brief  读取温度
 * @param  pTemp 输出：温度值，单位 ℃
 * @return SHT20_OK / SHT20_ERR_ACK / SHT20_ERR_CRC
 */
uint8_t SHT20_ReadTemperature(float *pTemp)
{
    uint16_t raw;
    uint8_t ret = SHT20_ReadRaw_NoHold(SHT20_CMD_TRIG_TEMP_NOHOLD, SHT20_TEMP_MEASURE_TIME, &raw);

    if (ret != SHT20_OK)
        return ret;

    /* 清除低 2 位状态位，按数据手册公式换算：T[℃] = -46.85 + 175.72 * St / 2^16 */
    raw &= ~0x0003;
    *pTemp = -46.85f + 175.72f * (float)raw / 65536.0f;
    return SHT20_OK;
}

/**
 * @brief  读取相对湿度
 * @param  pHumi 输出：湿度值，单位 %RH
 * @return SHT20_OK / SHT20_ERR_ACK / SHT20_ERR_CRC
 */
uint8_t SHT20_ReadHumidity(float *pHumi)
{
    uint16_t raw;
    uint8_t ret = SHT20_ReadRaw_NoHold(SHT20_CMD_TRIG_HUMI_NOHOLD, SHT20_HUMI_MEASURE_TIME, &raw);

    if (ret != SHT20_OK)
        return ret;

    /* 清除低 2 位状态位，按数据手册公式换算：RH[%] = -6 + 125 * Srh / 2^16 */
    raw &= ~0x0003;
    *pHumi = -6.0f + 125.0f * (float)raw / 65536.0f;
    return SHT20_OK;
}

/**
 * @brief  同时读取温度和湿度
 * @param  pTemp 输出：温度（℃）
 * @param  pHumi 输出：湿度（%RH）
 * @return SHT20_OK，或最先发生的错误码
 */
uint8_t SHT20_ReadTempHumi(float *pTemp, float *pHumi)
{
    uint8_t ret;

    ret = SHT20_ReadTemperature(pTemp);
    if (ret != SHT20_OK)
        return ret;
    return SHT20_ReadHumidity(pHumi);
}

/**
 * @brief  读取温度×10 的整数值（便于 OLED/串口显示，例如 253 表示 25.3℃）
 * @return 温度×10；读取失败返回 -32768
 */
int16_t SHT20_GetTemperature_x10(void)
{
    float t;

    if (SHT20_ReadTemperature(&t) != SHT20_OK)
        return -32768;
    return (int16_t)(t * 10.0f + (t >= 0 ? 0.5f : -0.5f));
}

/**
 * @brief  读取湿度×10 的整数值（例如 605 表示 60.5 %RH）
 * @return 湿度×10；读取失败返回 0
 */
uint16_t SHT20_GetHumidity_x10(void)
{
    float h;

    if (SHT20_ReadHumidity(&h) != SHT20_OK)
        return 0;
    if (h < 0.0f)
        h = 0.0f;
    return (uint16_t)(h * 10.0f + 0.5f);
}


//		SHT20_Init();	

//		float temp, humi;
//    while (1)
//			{
//				SHT20_ReadTempHumi(&temp, &humi);			
//				sprintf(display,"%.1f  %.1f ",temp,humi);
//				OLED_ShowStr(0,2,(uint8_t *)display,2,0);	
//		}
			
			
			
			
			