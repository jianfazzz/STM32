#include "main.h"
#include "esp8266.h"
#include <string.h>
#include <stdio.h>

// ESP8266设备结构体
typedef struct {
    u8* rx_buffer;
    u16* rx_cnt;
    u16 buffer_size;
    void (*send_func)(u8* data, u16 len);
    u16 timeout_counter;
    u8 connection_id;
    char ssid[32];
    char password[32];
    u16 server_port;
} ESP8266_Device;

// 外部变量声明
//extern u8 mode, temp, gas, warningFlag;
//extern u8 num1, num2, num3, num4;
//extern u8 len_num1, len_num2, len_num3, len_num4;
extern u8 BlueToothFlag;
//extern u16 tempMax, gasMax;

// ESP8266设备实例
static ESP8266_Device esp_device = {0};

// 根据配置选择串口
#if (USART1_ESP)
    #define ESP_UART_BUFFER         U1Buffer
    #define ESP_UART_CNT            UART1_Rx_cnt
    #define ESP_UART_BUFFER_SIZE    USART_REC_LEN
    #define ESP_SEND_FUNC           USART1_send
#elif (USART2_ESP)
    #define ESP_UART_BUFFER         U2Buffer
    #define ESP_UART_CNT            UART2_Rx_cnt
    #define ESP_UART_BUFFER_SIZE    USART_REC_LEN
    #define ESP_SEND_FUNC           USART2_send
#else
    #error "Please define ESP8266_UART (USART1_ESP or USART2_ESP)"
#endif

// 私有函数声明
static u16 _ParseCommandValue(const char* data, const char* cmd_prefix);
static void _SendStatusData(void);
static void _ProcessReceivedCommands(const char* data);

/*******************************************************************************
* Function Name  : ESP8266_Init
* Description    : 初始化ESP8266设备
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void ESP8266_Init(void)
{
    // 初始化设备结构体
    esp_device.rx_buffer = ESP_UART_BUFFER;
    esp_device.rx_cnt = &ESP_UART_CNT;
    esp_device.buffer_size = ESP_UART_BUFFER_SIZE;
    esp_device.send_func = ESP_SEND_FUNC;
    esp_device.connection_id = 0;
    
    // 配置AP参数
    strncpy(esp_device.ssid, "ESP8266_WIFI", sizeof(esp_device.ssid)-1);
    strncpy(esp_device.password, "12345678", sizeof(esp_device.password)-1);
    esp_device.server_port = 8080;
    
    // 清空缓冲区
    ESP8266_Clear();
    
    // 初始化命令序列
    const char* init_cmds[] = {
        "AT\r\n",
        "AT+CWMODE=2\r\n",
        "AT+CWSAP=\"ESP8266_WIFI\",\"12345678\",5,3\r\n",
        "AT+CIPMUX=1\r\n",
        "AT+CIPSERVER=1,8080\r\n"
    };
    
    const char* expected_responses[] = {
        "OK",
        "OK",
        "OK",
        "OK",
        "OK"
    };
    
    // 执行初始化命令
    for(u8 i = 0; i < sizeof(init_cmds)/sizeof(init_cmds[0]); i++) {
        u8 retry = 3;  // 重试次数
        while(retry > 0) {
            if(ESP8266_SendCmd((char*)init_cmds[i], (char*)expected_responses[i], 200) == 0) {
                break;
            }
            retry--;
            delay_ms(100);
        }
        delay_ms(500);
    }
}

/*******************************************************************************
* Function Name  : ESP8266_Clear
* Description    : 清空接收缓冲区
*******************************************************************************/
void ESP8266_Clear(void)
{
    memset(esp_device.rx_buffer, 0, esp_device.buffer_size);
    *(esp_device.rx_cnt) = 0;
}

/*******************************************************************************
* Function Name  : ESP8266_WaitReceive
* Description    : 等待数据接收完成
* Return         : REV_OK/REV_WAIT
*******************************************************************************/
_Bool ESP8266_WaitReceive(void)
{
    static u16 last_rx_cnt = 0;
    
    if(*(esp_device.rx_cnt) == 0) {
        return REV_WAIT;
    }
    
    if(*(esp_device.rx_cnt) == last_rx_cnt) {
        *(esp_device.rx_cnt) = 0;
        last_rx_cnt = 0;
        return REV_OK;
    }
    
    last_rx_cnt = *(esp_device.rx_cnt);
    return REV_WAIT;
}

/*******************************************************************************
* Function Name  : ESP8266_SendCmd
* Description    : 发送AT命令并等待响应
* Input          : cmd - AT命令
*                  res - 期望响应
*                  timeout_ms - 超时时间(ms)
* Return         : 0-成功, 1-失败
*******************************************************************************/
_Bool ESP8266_SendCmd(char *cmd, char *res, u16 timeout_ms)
{
    u16 timeout = timeout_ms;
    
    esp_device.send_func((u8*)cmd, strlen(cmd));
    
    while(timeout--) {
        if(ESP8266_WaitReceive() == REV_OK) {
            if(strstr((const char *)esp_device.rx_buffer, res) != NULL) {
                ESP8266_Clear();
                return 0;
            }
        }
        delay_ms(1);
    }
    
    return 1;
}

/*******************************************************************************
* Function Name  : ESP8266_SendData
* Description    : 发送数据到客户端
* Input          : data - 数据指针
*                  len - 数据长度
*******************************************************************************/
void ESP8266_SendData(u8 *data, u16 len)
{
    char cmd[32];
    
    if(len == 0 || data == NULL) {
        return;
    }
    
    ESP8266_Clear();
    
    // 构建发送命令
    int cmd_len = snprintf(cmd, sizeof(cmd), "AT+CIPSEND=%d,%d\r\n", 
                          esp_device.connection_id, len);
    
    if(cmd_len > 0 && cmd_len < sizeof(cmd)) {
        if(ESP8266_SendCmd(cmd, ">", 10) == 0) {
            esp_device.send_func(data, len);
        }
    }
}

/*******************************************************************************
* Function Name  : ESP8266_GetIPD
* Description    : 解析接收到的IPD数据
* Input          : timeout - 超时计数
* Return         : 数据指针或NULL
*******************************************************************************/

// ESP8266状态定义
typedef enum {
    ESP_STATE_IDLE,
    ESP_STATE_CONNECTING,
    ESP_STATE_CONNECTED,
    ESP_STATE_SENDING,
    ESP_STATE_RECEIVING,
    ESP_STATE_ERROR
} ESP8266_State;

// 接收状态机
typedef enum {
    RX_STATE_IDLE,
    RX_STATE_WAIT_FOR_IPD,
    RX_STATE_WAIT_FOR_COLON,
    RX_STATE_READING_DATA
} ESP8266_RxState;

// 优化后的接收处理函数
u8* ESP8266_GetIPD(u16 timeout)
{
    static u16 last_timeout = 0;
    
    // 检查缓冲区中是否有IPD数据
    char* ipd_start = strstr((char*)esp_device.rx_buffer, "+IPD,");
    if(ipd_start == NULL) {
        // 另一种可能的格式（不带+号）
        ipd_start = strstr((char*)esp_device.rx_buffer, "IPD,");
    }
    
    if(ipd_start != NULL) {
        // 查找数据起始位置
        char* colon_ptr = strchr(ipd_start, ':');
        if(colon_ptr != NULL) {
            return (u8*)(colon_ptr + 1);  // 返回:之后的数据
        }
    }
    
    // 如果没找到，等待新的数据
    do {
        if(ESP8266_WaitReceive() == REV_OK) {
            // 再次检查
            ipd_start = strstr((char*)esp_device.rx_buffer, "+IPD,");
            if(ipd_start == NULL) {
                ipd_start = strstr((char*)esp_device.rx_buffer, "IPD,");
            }
            
            if(ipd_start != NULL) {
                char* colon_ptr = strchr(ipd_start, ':');
                if(colon_ptr != NULL) {
                    return (u8*)(colon_ptr + 1);
                }
            }
        }
        delay_ms(1);
    } while(timeout--);
    
    return NULL;
}

/*******************************************************************************
* Function Name  : ESP8266_Process
* Description    : ESP8266主处理函数（周期性调用）
*******************************************************************************/
void ESP8266_Process(void)
{
    static u16 status_timer = 0;
    
    // 处理接收数据
    u8* received_data = ESP8266_GetIPD(0);
    if(received_data != NULL) {
        _ProcessReceivedCommands((const char*)received_data);
        ESP8266_Clear();
    }
    
    // 定期发送状态数据（每100ms）
    status_timer++;
    if(status_timer >= 10) {  // 10 * 10ms = 100ms
        status_timer = 0;
        _SendStatusData();
    }
}

/*******************************************************************************
* Function Name  : _SendStatusData
* Description    : 发送状态数据（内部函数）
*******************************************************************************/
static void _SendStatusData(void)
{
    char status_buf[128];
    
    int len = snprintf(status_buf, sizeof(status_buf), 
                     "current_fingerprint_id%2d mode%02d daka%02d",
		current_fingerprint_id ,mode,daka);
    
    if(len > 0 && len < sizeof(status_buf)) {
        ESP8266_SendData((u8*)status_buf, len);
    }
		
		        if(daka == 1) {
            daka = 0;  // 在这里清零，而不是在 finger_ctrl 中
        }
}

/*******************************************************************************
* Function Name  : _ProcessReceivedCommands
* Description    : 处理接收到的命令（内部函数）
*******************************************************************************/
static void _ProcessReceivedCommands(const char* data)
{
    u16 value;
    
    if((value = _ParseCommandValue(data, "clockHour1:")) != 0) {
        clockHour1 = value - 1;
    }
    if((value = _ParseCommandValue(data, "clockMinu1:")) != 0) {
        clockMinu1 = value - 1;
    }
    if((value = _ParseCommandValue(data, "clockSec1:")) != 0) {
        clockSec1 = value - 1;
    }
    if((value = _ParseCommandValue(data, "clockHour2:")) != 0) {
        clockHour2 = value - 1;
    }
    if((value = _ParseCommandValue(data, "clockMinu2:")) != 0) {
        clockMinu2 = value - 1;
    }
    if((value = _ParseCommandValue(data, "clockSec2:")) != 0) {
        clockSec2 = value - 1;
    }
}

/*******************************************************************************
* Function Name  : _ParseCommandValue
* Description    : 解析命令值（内部函数）
* Input          : data - 接收到的数据
*                  cmd_prefix - 命令前缀
* Return         : 解析到的值（0表示未找到或无效）
*******************************************************************************/
static u16 _ParseCommandValue(const char* data, const char* cmd_prefix)
{
    const char* cmd_ptr = strstr(data, cmd_prefix);
    if(cmd_ptr == NULL) {
        return 0;
    }
    
    // 跳过前缀
    cmd_ptr += strlen(cmd_prefix);
    
    // 解析数字
    u16 value = 0;
    while(*cmd_ptr >= '0' && *cmd_ptr <= '9') {
        value = value * 10 + (*cmd_ptr - '0');
        cmd_ptr++;
        
        if(value > 999) {  // 限制最大值
            return 0;
        }
    }
    
    return value + 1;  // 返回+1以兼容原有逻辑
}

/*******************************************************************************
* Function Name  : ESP8266_SendMessage
* Description    : 发送特定消息
* Input          : value - 要发送的值
*******************************************************************************/
void ESP8266_SendMessage(u16 value)
{
    char msg_buf[32];
    
    int len = snprintf(msg_buf, sizeof(msg_buf), "ch2o%u", value);
    
    if(len > 0 && len < sizeof(msg_buf)) {
        ESP8266_SendData((u8*)msg_buf, len);
    }
}

/*******************************************************************************
* Function Name  : ESP8266_Reconnect
* Description    : 重新连接ESP8266
*******************************************************************************/
void ESP8266_Reconnect(void)
{
    ESP8266_Init();
}

/*******************************************************************************
* Function Name  : ESP8266_ChangeAP
* Description    : 修改AP配置
* Input          : new_ssid - 新SSID
*                  new_password - 新密码
*******************************************************************************/
void ESP8266_ChangeAP(const char* new_ssid, const char* new_password)
{
    if(new_ssid && new_password) {
        strncpy(esp_device.ssid, new_ssid, sizeof(esp_device.ssid)-1);
        strncpy(esp_device.password, new_password, sizeof(esp_device.password)-1);
        
        // 重新配置AP
        char cmd[64];
        snprintf(cmd, sizeof(cmd), "AT+CWSAP=\"%s\",\"%s\",5,3\r\n", 
                esp_device.ssid, esp_device.password);
        
        ESP8266_SendCmd(cmd, "OK", 10);
    }
}