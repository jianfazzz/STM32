#include "main.h"	
#include "hlw8032.h"
#include <string.h>

/* ---------- 内部静态变量 ---------- */
static UART_HandleTypeDef *hlw_huart;          // 绑定的串口句柄
static uint8_t  rx_buf[HLW8032_FRAME_LEN];    // 接收缓冲区
static uint16_t rx_index = 0;                 // 当前接收计数

/* 解析后的寄存器值（HLW8032 原始数据） */
static uint32_t voltage_param_reg;
static uint32_t voltage_reg;
static uint32_t current_param_reg;
static uint32_t current_reg;
static uint32_t power_param_reg;
static uint32_t power_reg;
static uint8_t  data_update_reg;
static uint16_t pf_reg;

/* 数据就绪标志，外部可读 */
uint8_t HLW8032_DataReady = 0;

/* 电流零点偏移（由校准函数设置） */
static float current_offset = 0.0f;

/* ---------- 内部函数声明 ---------- */
static void HLW8032_ParseFrame(const uint8_t *frame);
static uint8_t HLW8032_CheckSum(const uint8_t *frame);

/* ---------- 函数实现 ---------- */

/**
 * @brief  模块初始化，绑定串口并启动中断接收
 * @param  huart : 指向 USART3 的句柄
 */
void HLW8032_Init(UART_HandleTypeDef *huart)
{
    hlw_huart = huart;
    rx_index = 0;
    memset(rx_buf, 0, HLW8032_FRAME_LEN);
    HLW8032_DataReady = 0;
    /* 开启第一次中断接收 */
    HAL_UART_Receive_IT(hlw_huart, &rx_buf[rx_index], 1);
	delay_ms(500);
    OLED_ShowStr(80,0,(uint8_t *)"wait",2,0);
    HLW8032_ClearBuffer();
    float offset = HLW8032_CalibrateOffset(&UART3_Handler, 100);
    OLED_ShowStr(80,0,(uint8_t *)"    ",2,0);	
		
}

/**
 * @brief  喂入一个字节（由中断回调调用）
 * @param  byte : 收到的字节
 */
void HLW8032_FeedByte(uint8_t byte)
{
    if (rx_index >= HLW8032_FRAME_LEN) {
        rx_index = 0;   // 异常保护
        memset(rx_buf, 0, HLW8032_FRAME_LEN);
    }

    rx_buf[rx_index++] = byte;

    if (rx_index >= HLW8032_FRAME_LEN) {
        /* 校验和正确才解析 */
        if (HLW8032_CheckSum(rx_buf)) {
            HLW8032_ParseFrame(rx_buf);
            HLW8032_DataReady = 1;
        }
        /* 无论是否正确，清空缓冲区准备下一帧 */
        rx_index = 0;
        memset(rx_buf, 0, HLW8032_FRAME_LEN);
    }
}

/**
 * @brief  清除接收缓冲区和状态（用于校准前复位）
 */
void HLW8032_ClearBuffer(void)
{
    rx_index = 0;
    memset(rx_buf, 0, HLW8032_FRAME_LEN);
    HLW8032_DataReady = 0;
}

/**
 * @brief  获取解析后的电压、电流、功率、功率因数
 * @param  voltage : 输出电压值 (V)
 * @param  current : 输出电流值 (A) （已扣除零点偏移）
 * @param  power   : 输出功率值 (W)
 * @param  pf      : 输出功率因数（无符号16位，原始寄存器值）
 */
void HLW8032_GetData(float *voltage, float *current, float *power, uint16_t *pf)
{
    /* 电压计算 */
    if (voltage_reg != 0)
        *voltage = (voltage_param_reg * 1.88f) / voltage_reg;
    else
        *voltage = 0.0f;
    if (*voltage <= 10.0f) *voltage = 0.0f;

    /* 电流计算（扣除偏移） */
    float raw_current = 0.0f;
    if (current_reg != 0)
        raw_current = (float)current_param_reg / (float)current_reg;
    *current = raw_current - current_offset;

    /* 死区过滤：绝对值小于 0.03A 时强制归零，消除噪声 */
    if (*current < 0.02f && *current > -0.02f) {
        *current = 0.0f;
    }
    /* 负值保护（若仍有负值） */
    if (*current < 0.0f) {
        *current = 0.0f;
    }

    /* 功率计算 */
    *power = (*voltage) * (*current);

    /* 功率因数寄存器 */
    *pf = pf_reg;
}

/**
 * @brief  电流零点校准（需在负载断开时调用）
 * @param  huart   : 串口句柄
 * @param  samples : 采样次数（建议100次以上）
 * @return 计算得到的偏移值
 */
float HLW8032_CalibrateOffset(UART_HandleTypeDef *huart, uint16_t samples)
{
    float sum = 0.0f;
    int valid_cnt = 0;
    uint32_t start_tick;

    for (int i = 0; i < samples; i++) {
        start_tick = HAL_GetTick();
        /* 等待新数据就绪，超时200ms */
        while (HLW8032_DataReady == 0) {
            if ((HAL_GetTick() - start_tick) > 200) {
                break;
            }
        }
        if (HLW8032_DataReady == 0) {
            continue;   // 超时跳过本次
        }
        HLW8032_DataReady = 0;

        /* 计算本次原始电流值 */
        if (current_reg != 0) {
            sum += (float)current_param_reg / (float)current_reg;
        }
        valid_cnt++;
        HAL_Delay(50);
    }

    if (valid_cnt > 0) {
        current_offset = sum / valid_cnt;
    }
    return current_offset;
}

/* ---------- 静态辅助函数 ---------- */

/**
 * @brief  校验和验证（求和除最后一个字节）
 */
static uint8_t HLW8032_CheckSum(const uint8_t *frame)
{
    uint16_t sum = 0;
    for (int i = 2; i < HLW8032_FRAME_LEN - 1; i++) {
        sum += frame[i];
    }
    uint8_t calc = sum & 0xFF;
    uint8_t recv = frame[HLW8032_FRAME_LEN - 1];
    return (calc == recv) ? 1 : 0;
}

/**
 * @brief  解析完整帧，填充寄存器变量
 */
static void HLW8032_ParseFrame(const uint8_t *frame)
{
    voltage_param_reg  = ((uint32_t)frame[2]  << 16) | ((uint32_t)frame[3]  << 8) | frame[4];
    voltage_reg        = ((uint32_t)frame[5]  << 16) | ((uint32_t)frame[6]  << 8) | frame[7];
    current_param_reg  = ((uint32_t)frame[8]  << 16) | ((uint32_t)frame[9]  << 8) | frame[10];
    current_reg        = ((uint32_t)frame[11] << 16) | ((uint32_t)frame[12] << 8) | frame[13];
    power_param_reg    = ((uint32_t)frame[14] << 16) | ((uint32_t)frame[15] << 8) | frame[16];
    power_reg          = ((uint32_t)frame[17] << 16) | ((uint32_t)frame[18] << 8) | frame[19];
    data_update_reg    = frame[20];
    pf_reg             = ((uint16_t)frame[21] << 8) | frame[22];
}


void test_hlw8032(void)
{
    // 1. 初始化驱动
//    HLW8032_Init(&UART3_Handler);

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
}









