#include "main.h"
#include "usart.h"
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>

/* ---------- 外设控制宏（已定义） ---------- */
#define UARTx_Handler UART1_Handler
#define GPSRec	    0              //定位
#define as608 		  0              //指纹
#define air780Rec   0              //短信
#define esp32Rec    0              //摄像头
#define esp8266   	0              //WiFi
#define esp8266_ot  0              //WiFi_ot
#define JW01    		0              //CO2
#define TVOC    		0              //三合一
#define tx510    		0              //人脸识别
#define hlw8032     0              //220V传感器  
#define mn316   	  0              //4G模块 
/* ---------- 全局变量（原有） ---------- */
u16 UART1_Rx_cnt = 0, UART2_Rx_cnt = 0, UART3_Rx_cnt = 0;
UART_HandleTypeDef UART1_Handler, UART2_Handler, UART3_Handler;

#define RXBUFFERSIZE 1
u8 flag = 0;
u8 USART1Buf[RXBUFFERSIZE];
u8 USART2Buf[RXBUFFERSIZE];
u8 USART3Buf[RXBUFFERSIZE];

u8 U1Buffer[USART_REC_LEN];
u8 U2Buffer[USART_REC_LEN];
u8 U3Buffer[USART_REC_LEN];
u8 JWBuffer[USART_REC_LEN];
u8 Send_answer = 0;
uint16_t HCHO = 0, VOC = 0, CO2 = 0;
u8 UART3_Rx_Do;

/* ---------- 新增：USART1 接收结构体（仅用于 MN316） ---------- */
USART1_RxTypeDef usart1_rx;

/* ---------- 新增：下行数据全局变量（供 mn316.c 使用） ---------- */
char g_mqtt_recv_buffer[512];
volatile uint8_t g_mqtt_recv_ready = 0;

/* ---------- 新增：USART1 管理函数（专供 MN316） ---------- */
void USART1_ClearRx(void)
{
    usart1_rx.Len = 0;
    usart1_rx.CompleteFlag = 0;
    usart1_rx.ErrorFlag = 0;
    memset(usart1_rx.Buf, 0, USART1_RX_BUF_SIZE);
}

void USART1_StartRxIT(void)
{
    USART1_ClearRx();
    HAL_UART_Receive_IT(&UART1_Handler, &usart1_rx.Buf[0], 1);
}

/* 处理单个接收字节（内部使用） */
/* 处理单个接收字节（内部使用） */
static void USART1_ProcessByte(uint8_t byte)
{
    // 缓冲区溢出保护
    if (usart1_rx.Len >= USART1_RX_BUF_SIZE - 1) {
        usart1_rx.ErrorFlag = 1;
        usart1_rx.Len = 0;
    }

    usart1_rx.Buf[usart1_rx.Len++] = byte;

    if (byte == '\n') {
        // 处理行结束：去除 '\r' 并添加 '\0'
        if (usart1_rx.Len >= 2 && usart1_rx.Buf[usart1_rx.Len - 2] == '\r') {
            usart1_rx.Buf[usart1_rx.Len - 2] = '\0';
        } else {
            usart1_rx.Buf[usart1_rx.Len - 1] = '\0';
        }
        usart1_rx.CompleteFlag = 1;

        /* ===== 新增：立即捕获 MQTT 下行数据 ===== */
        if (strstr((char*)usart1_rx.Buf, "+MQTTPUBLISH") != NULL) {
            strncpy(g_mqtt_recv_buffer, (char*)usart1_rx.Buf, sizeof(g_mqtt_recv_buffer) - 1);
            g_mqtt_recv_buffer[sizeof(g_mqtt_recv_buffer) - 1] = '\0';
            g_mqtt_recv_ready = 1;   // 通知主循环处理
        }
        /* ======================================= */

        // 重要：重置 Len，使下次接收从头开始
        usart1_rx.Len = 0;
    }
}
/* ---------- 串口初始化（原有，已修改 USART1 部分） ---------- */
void UART_Setinit(uint32_t bound1, uint32_t bound2, uint32_t bound3)
{
#if(Enable_UART1)
    UART1_Handler.Instance = USART1;
    UART1_Handler.Init.BaudRate = bound1;
    UART1_Handler.Init.WordLength = UART_WORDLENGTH_8B;
    UART1_Handler.Init.StopBits = UART_STOPBITS_1;
    UART1_Handler.Init.Parity = UART_PARITY_NONE;
    UART1_Handler.Init.Mode = UART_MODE_TX_RX;
    UART1_Handler.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    HAL_UART_Init(&UART1_Handler);
    __HAL_UART_ENABLE_IT(&UART1_Handler, UART_IT_RXNE);

    // 如果启用 MN316，使用新接收框架；否则使用旧方式（兼容其他外设）
#if(mn316)
    USART1_StartRxIT();                     // 使用新缓冲区
#else
    HAL_UART_Receive_IT(&UART1_Handler, (u8 *)USART1Buf, 1); // 旧方式
#endif
#endif

#if(Enable_UART2)
    UART2_Handler.Instance = USART2;
    UART2_Handler.Init.BaudRate = bound2;
    UART2_Handler.Init.WordLength = UART_WORDLENGTH_8B;
    UART2_Handler.Init.StopBits = UART_STOPBITS_1;
    UART2_Handler.Init.Parity = UART_PARITY_NONE;
    UART2_Handler.Init.Mode = UART_MODE_TX_RX;
    UART2_Handler.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    HAL_UART_Init(&UART2_Handler);
    __HAL_UART_ENABLE_IT(&UART2_Handler, UART_IT_RXNE);
    HAL_UART_Receive_IT(&UART2_Handler, (u8 *)USART2Buf, 1);
#endif

#if(Enable_UART3)
    UART3_Handler.Instance = USART3;
    UART3_Handler.Init.BaudRate = bound3;
    UART3_Handler.Init.WordLength = UART_WORDLENGTH_8B;
    UART3_Handler.Init.StopBits = UART_STOPBITS_1;
    UART3_Handler.Init.Parity = UART_PARITY_NONE;
    UART3_Handler.Init.Mode = UART_MODE_TX_RX;
    UART3_Handler.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    HAL_UART_Init(&UART3_Handler);
    __HAL_UART_ENABLE_IT(&UART3_Handler, UART_IT_RXNE);
    HAL_UART_Receive_IT(&UART3_Handler, (u8 *)USART3Buf, 1);
#endif
}

/* ---------- 专门初始化 USART1（若需要单独调用） ---------- */
void USART1_InitForMN316(uint32_t baudrate)
{
    UART1_Handler.Instance = USART1;
    UART1_Handler.Init.BaudRate = baudrate;
    UART1_Handler.Init.WordLength = UART_WORDLENGTH_8B;
    UART1_Handler.Init.StopBits = UART_STOPBITS_1;
    UART1_Handler.Init.Parity = UART_PARITY_NONE;
    UART1_Handler.Init.Mode = UART_MODE_TX_RX;
    UART1_Handler.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    HAL_UART_Init(&UART1_Handler);
    __HAL_UART_ENABLE_IT(&UART1_Handler, UART_IT_RXNE);
    USART1_StartRxIT();
}

/* ---------- 发送函数（原有，无改动） ---------- */
void USART1_send(u8* buf, u8 len) { HAL_UART_Transmit(&UART1_Handler, buf, len, 0xffff); }
void USART2_send(u8* buf, u8 len) { HAL_UART_Transmit(&UART2_Handler, buf, len, 0xffff); }
void USART3_send(u8* buf, u8 len) { HAL_UART_Transmit(&UART3_Handler, buf, len, 0xffff); }

/* ---------- 新增：发送字符串 / 格式化输出（可用于 MN316） ---------- */
void USART1_Send(const uint8_t *data, uint16_t len)
{
    HAL_UART_Transmit(&UART1_Handler, (uint8_t*)data, len, HAL_MAX_DELAY);
}

void USART1_SendString(const char *str)
{
    if (str) USART1_Send((const uint8_t*)str, strlen(str));
}

void USART1_Printf(const char *fmt, ...)
{
    char buf[256];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    USART1_SendString(buf);
}

/* ---------- AT 命令发送与等待响应（完整行匹配，增加下行拦截） ---------- */
uint8_t Send_AT_Command(const char *cmd, const char *expect, uint32_t timeout_ms)
{
    uint32_t start = HAL_GetTick();

    USART1_ClearRx();                     // 清空旧数据

    USART1_SendString(cmd);
    USART1_SendString("\r\n");

    while ((HAL_GetTick() - start) < timeout_ms) {
        if (usart1_rx.CompleteFlag) {

            if (strstr((char*)usart1_rx.Buf, expect) != NULL) {
                USART1_ClearRx();
                return 1;
            }
            // 可选的错误检测
            if (strstr((char*)usart1_rx.Buf, "ERROR") != NULL ||
                strstr((char*)usart1_rx.Buf, "+CME ERROR") != NULL) {
                USART1_ClearRx();
                return 0;
            }
            USART1_ClearRx(); // 不匹配，清空继续等待下一行
        }
        if (usart1_rx.ErrorFlag) {
            USART1_ClearRx();
            return 0;
        }
    }
    return 0; // 超时
}

/* ---------- 串口 MSP 初始化（HAL 回调，原有） ---------- */
void HAL_UART_MspInit(UART_HandleTypeDef *huart)
{
    GPIO_InitTypeDef GPIO_Initure;
#if(Enable_UART1)
    if (huart->Instance == USART1) {
        __HAL_RCC_GPIOA_CLK_ENABLE();
        __HAL_RCC_USART1_CLK_ENABLE();
        GPIO_Initure.Pin = GPIO_PIN_9;
        GPIO_Initure.Mode = GPIO_MODE_AF_PP;
        GPIO_Initure.Pull = GPIO_PULLUP;
        GPIO_Initure.Speed = GPIO_SPEED_FREQ_HIGH;
        HAL_GPIO_Init(GPIOA, &GPIO_Initure);
        GPIO_Initure.Pin = GPIO_PIN_10;
        GPIO_Initure.Mode = GPIO_MODE_AF_INPUT;
        HAL_GPIO_Init(GPIOA, &GPIO_Initure);
        HAL_NVIC_EnableIRQ(USART1_IRQn);
        HAL_NVIC_SetPriority(USART1_IRQn, 3, 3);
    }
#endif
#if(Enable_UART2)
    if (huart->Instance == USART2) {
        __HAL_RCC_GPIOA_CLK_ENABLE();
        __HAL_RCC_USART2_CLK_ENABLE();
        GPIO_Initure.Pin = GPIO_PIN_2;
        GPIO_Initure.Mode = GPIO_MODE_AF_PP;
        GPIO_Initure.Pull = GPIO_PULLUP;
        GPIO_Initure.Speed = GPIO_SPEED_FREQ_HIGH;
        HAL_GPIO_Init(GPIOA, &GPIO_Initure);
        GPIO_Initure.Pin = GPIO_PIN_3;
        GPIO_Initure.Mode = GPIO_MODE_AF_INPUT;
        HAL_GPIO_Init(GPIOA, &GPIO_Initure);
        HAL_NVIC_EnableIRQ(USART2_IRQn);
        HAL_NVIC_SetPriority(USART2_IRQn, 3, 2);
    }
#endif
#if(Enable_UART3)
    if (huart->Instance == USART3) {
        __HAL_RCC_GPIOB_CLK_ENABLE();
        __HAL_RCC_USART3_CLK_ENABLE();
        GPIO_Initure.Pin = GPIO_PIN_10;
        GPIO_Initure.Mode = GPIO_MODE_AF_PP;
        GPIO_Initure.Pull = GPIO_PULLUP;
        GPIO_Initure.Speed = GPIO_SPEED_FREQ_HIGH;
        HAL_GPIO_Init(GPIOB, &GPIO_Initure);
        GPIO_Initure.Pin = GPIO_PIN_11;
        GPIO_Initure.Mode = GPIO_MODE_INPUT;
        HAL_GPIO_Init(GPIOB, &GPIO_Initure);
        HAL_NVIC_EnableIRQ(USART3_IRQn);
        HAL_NVIC_SetPriority(USART3_IRQn, 3, 1);
    }
#endif
}

/* ---------- 中断服务函数（原有，无改动） ---------- */
void USART1_IRQHandler(void) { HAL_UART_IRQHandler(&UART1_Handler); }
void USART2_IRQHandler(void) { HAL_UART_IRQHandler(&UART2_Handler); }
void USART3_IRQHandler(void) { HAL_UART_IRQHandler(&UART3_Handler); }

/* ---------- 接收完成回调（核心修改点） ---------- */
#define FRAME_HEADER      0x9C
#define FRAME_MIN_LENGTH  14
#define UART1_BUFFER_SIZE 128

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    /* ========== MN316 使用新框架 ========== */
#if(mn316)
    if (huart->Instance == USART1) {
        USART1_ProcessByte(usart1_rx.Buf[usart1_rx.Len]); // 处理刚接收的字节
        HAL_UART_Receive_IT(&UART1_Handler, &usart1_rx.Buf[usart1_rx.Len], 1);
        return;
    }
#endif

#if(hlw8032)
    if (huart->Instance == USART3) {
        HLW8032_FeedByte(*USART3Buf);
        HAL_UART_Receive_IT(&UART3_Handler, (u8 *)USART3Buf, 1);
        return;
    }
#endif

#if(tx510)
    if (huart->Instance == USART2) {
        U2Buffer[UART2_Rx_cnt] = *USART2Buf;
        ++UART2_Rx_cnt;
        if (UART2_Rx_cnt > 512) UART2_Rx_cnt = 0;
        HAL_UART_Receive_IT(&UART2_Handler, (u8 *)USART2Buf, 1);
    }
#endif

#if(esp32Rec)
    if (huart->Instance == USART3) {
        if (UART3_Rx_cnt < USART_REC_LEN - 1) {
            U3Buffer[UART3_Rx_cnt] = *USART3Buf;
            UART3_Rx_cnt++;
            if (*USART3Buf == '\n') {
                U3Buffer[UART3_Rx_cnt] = '\0';
                UART3_Rx_Do = 1;
            }
        } else {
            UART3_Rx_cnt = 0;
        }
        HAL_UART_Receive_IT(&UART3_Handler, USART3Buf, 1);
    }
#endif

#if(air780Rec)
    if (huart->Instance == USART1) {
        U1Buffer[UART1_Rx_cnt] = *USART1Buf;
        ++UART1_Rx_cnt;
        if (UART1_Rx_cnt > 1024) UART1_Rx_cnt = 0;
        HAL_UART_Receive_IT(&UART1_Handler, (u8 *)USART1Buf, 1);
    }
#endif

#if(ZigebRec)
    if (huart->Instance == USART1) {
        uint8_t receivedByte = *USART1Buf;
        if (UART1_Rx_cnt == 0 && receivedByte != FRAME_HEADER) {
            HAL_UART_Receive_IT(&UART1_Handler, (u8 *)USART1Buf, 1);
            return;
        }
        U1Buffer[UART1_Rx_cnt] = receivedByte;
        UART1_Rx_cnt++;
        if (UART1_Rx_cnt >= FRAME_MIN_LENGTH) {
            UR1_flg = 1;
            UART1_Rx_cnt = 0;
        } else if (UART1_Rx_cnt >= UART1_BUFFER_SIZE) {
            UART1_Rx_cnt = 0;
        }
        HAL_UART_Receive_IT(&UART1_Handler, (u8 *)USART1Buf, 1);
    }
#endif

#if(as608)
    if (huart->Instance == USART1) {
        U1Buffer[UART1_Rx_cnt] = *USART1Buf;
        ++UART1_Rx_cnt;
        if (UART1_Rx_cnt > 255) UART1_Rx_cnt = 0;
        HAL_UART_Receive_IT(&UART1_Handler, (u8 *)USART1Buf, 1);
    }
#endif
#if(esp8266)
    if (huart->Instance == USART1) {
        U1Buffer[UART1_Rx_cnt] = *USART1Buf;
        ++UART1_Rx_cnt;
        if (UART1_Rx_cnt > 255) UART1_Rx_cnt = 0;
        HAL_UART_Receive_IT(&UART1_Handler, (u8 *)USART1Buf, 1);
    }
#endif
#if(esp8266_ot)
    if (huart->Instance == USART1) {
        ESP8266_FeedByte(*USART1Buf);
        HAL_UART_Receive_IT(&UART1_Handler, (u8 *)USART1Buf, 1);
        return;
    }
#endif

#if(JW01)
    if (huart->Instance == USART3) {
        JWBuffer[UART3_Rx_cnt] = *USART3Buf;
        U3Buffer[UART3_Rx_cnt] = *USART3Buf;
        if (U3Buffer[UART3_Rx_cnt] == 0x2C) {
            flag = 1;
        }
        if (flag) {
            ++UART3_Rx_cnt;
            if (UART3_Rx_cnt >= 5) {
                UART3_Rx_cnt = 0;
                flag = 0;
            }
        }
        CO2 = (unsigned int)(JWBuffer[1] * 256 + JWBuffer[2]);
        HAL_UART_Receive_IT(&UART3_Handler, (u8 *)USART3Buf, 1);
    }
//		uint16_t co2 = _Wavefiltering(CO2, &ch2onum, 20);				
//		if(UART3_Rx_cnt>255)UART3_Rx_cnt=0;	
//		sprintf(display,"co2:%03dppm ",co2);
//		OLED_ShowStr(0,0,(uint8_t *)display,2,0);		
#endif

#if(TVOC)
if(huart->Instance == USART3)
{
    uint8_t received_data = *USART3Buf;
    
    if(UART3_Rx_cnt < 2000) 
    {
        JWBuffer[UART3_Rx_cnt] = received_data;
        U3Buffer[UART3_Rx_cnt] = received_data;
        
        if(received_data == 0x2C)
        {
            flag = 1;
            UART3_Rx_cnt = 0;  
        }
        else if(flag)
        {
            UART3_Rx_cnt++;
            
            // 修改为7个字节（0x2C + 6个数据字节）
            if(UART3_Rx_cnt >= 7)  
            {
                // 修正索引错误
                CO2 = (unsigned int)(JWBuffer[1] << 8) | JWBuffer[2];
                HCHO = (unsigned int)(JWBuffer[3] << 8) | JWBuffer[4];
                VOC = (unsigned int)(JWBuffer[5] << 8) | JWBuffer[6]; // 修正索引
                
                UART3_Rx_cnt = 0;
                flag = 0;
            }
        }
    }
    else
    {
        UART3_Rx_cnt = 0;
        flag = 0;
    }
    
    HAL_UART_Receive_IT(&UART3_Handler, (uint8_t *)USART3Buf, 1);
}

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
#endif

#if(GPSRec)
    if (huart->Instance == USART1) {
        uint8_t Res = *USART1Buf;
        if (Res == '$') UART1_Rx_cnt = 0;
        U1Buffer[UART1_Rx_cnt++] = Res;
        if (U1Buffer[0] == '$' && U1Buffer[4] == 'M' && U1Buffer[5] == 'C') {
            if (Res == '\n') {
                memset(Save_Data.GPS_Buffer, 0, GPS_Buffer_Length);
                memcpy(Save_Data.GPS_Buffer, U1Buffer, UART1_Rx_cnt);
                Save_Data.isGetData = true;
                UART1_Rx_cnt = 0;
                memset(U1Buffer, 0, sizeof(U1Buffer));
            }
        }
        if (UART1_Rx_cnt >= sizeof(U1Buffer)) UART1_Rx_cnt = 0;
        HAL_UART_Receive_IT(&UART1_Handler, USART1Buf, 1);
    }
#endif
}

//指纹bound=57600
//定位bound=9600
//蓝牙bound=9600
//短信bound=115200
//wifibound=115200
//人脸识别bound=115200
//220V电压电流bound=4800
//JW01bound=9600
//TVOCbound=9600
//MN3164G模块bound=9600
void Uart_Init(void)
{
    UART_Setinit(115200, 115200, 9600);
}

/* ---------- 调试打印函数（原有，未改动） ---------- */
void send_message(void)
{
#if(English_Display)
    Serial_PutString("\r\n======================================================================");
    // ... 原有内容 ...
#endif
}

void Serial_PutString(char *str)
{
    uint16_t len = 0;
    while (str[len] != '\0' && len < 0xFFFF) len++;
    if (len > 0) HAL_UART_Transmit(&UARTx_Handler, (void *)str, len, TX_TIMEOUT);
}

#define UART_TX_BUF_SIZE 1024
void Serial_Printf(const char *fmt, ...)
{
    static char tx_buf[UART_TX_BUF_SIZE];
    va_list args;
    int required_len;
    va_start(args, fmt);
    required_len = vsnprintf(NULL, 0, fmt, args) + 1;
    va_end(args);
    if (required_len <= UART_TX_BUF_SIZE) {
        va_start(args, fmt);
        vsnprintf(tx_buf, sizeof(tx_buf), fmt, args);
        va_end(args);
        HAL_UART_Transmit(&UART2_Handler, (uint8_t*)tx_buf, strlen(tx_buf), HAL_MAX_DELAY);
    } else {
        char *large_buf = malloc(required_len);
        if (large_buf) {
            va_start(args, fmt);
            vsnprintf(large_buf, required_len, fmt, args);
            va_end(args);
            for (int i = 0; i < required_len; i += UART_TX_BUF_SIZE - 1) {
                int chunk_len = (required_len - i) > (UART_TX_BUF_SIZE - 1) ?
                                (UART_TX_BUF_SIZE - 1) : (required_len - i);
                HAL_UART_Transmit(&UART2_Handler, (uint8_t*)&large_buf[i], chunk_len, HAL_MAX_DELAY);
            }
            free(large_buf);
        } else {
            HAL_UART_Transmit(&UART2_Handler, (uint8_t*)"[MEM_ERR]\r\n", 11, HAL_MAX_DELAY);
        }
    }
}

void Serial_PutHex(uint8_t *data, uint16_t len)
{
    const char hexTable[] = "0123456789ABCDEF";
    uint8_t hexBuf[3];
    for (uint16_t i = 0; i < len; i++) {
        hexBuf[0] = hexTable[(data[i] >> 4) & 0x0F];
        hexBuf[1] = hexTable[data[i] & 0x0F];
        HAL_UART_Transmit(&UARTx_Handler, hexBuf, 2, TX_TIMEOUT);
        if (i < len - 1) {
            uint8_t space = ' ';
            HAL_UART_Transmit(&UARTx_Handler, &space, 1, TX_TIMEOUT);
        }
    }
}

