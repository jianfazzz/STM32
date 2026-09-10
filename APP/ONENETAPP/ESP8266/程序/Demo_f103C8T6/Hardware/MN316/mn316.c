#include "usart.h"
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>   // atof
#include "mn316.h"

/* ---- 全局变量定义 ---- */
volatile MQTT_State g_mqtt_state = MQTT_STATE_DISCONNECTED;
volatile uint16_t g_msg_id = 0; 
static char g_json_buf[512];      // 构建JSON用的缓冲区
static char g_cmd_buffer[512];    // 构建AT指令的临时缓冲区
static char g_hex_buf[1024];      // 十六进制转换结果缓冲区


/* ---- 初始化MQTT连接（保留原有逻辑，只修改了订阅主题） ---- */
void OneNET_MQTT_Init(void) {
    g_mqtt_state = MQTT_STATE_CONNECTING;
    Serial_Printf("Starting MN316 MQTT Init...\r\n");

    // 1. 基础通信检查
    if (!Send_AT_Command("AT\r\n", "OK", 5000)) {
        g_mqtt_state = MQTT_STATE_ERROR;
        Serial_Printf("Error: No response from MN316. Check hardware.\r\n");
        return;
    }
    Serial_Printf("Step 1: AT OK.\r\n");

    // 2. 查询SIM卡状态
    if (!Send_AT_Command("AT+CPIN?\r\n", "READY", 5000)) {
        g_mqtt_state = MQTT_STATE_ERROR;
        Serial_Printf("Error: SIM not ready. Check SIM card.\r\n");
        return;
    }
    Serial_Printf("Step 2: SIM OK.\r\n");

    // 3. 检查网络注册状态
    if (!Send_AT_Command("AT+CEREG?\r\n", "OK", 10000)) {
        g_mqtt_state = MQTT_STATE_ERROR;
        Serial_Printf("Error: Not registered to NB-IoT network.\r\n");
        return;
    }
    Serial_Printf("Step 3: NB-IoT Network OK.\r\n");
		
    // 4. 发送MQTT CONNECT报文（三元组认证）
    snprintf(g_cmd_buffer, sizeof(g_cmd_buffer), "AT+MQTTCFG=\"%s\",%d,\"%s\",60,\"%s\",\"%s\",1,0", 
             ONENET_MQTT_BROKER, ONENET_MQTT_PORT, ONENET_DEVICE_NAME, ONENET_PRODUCT_ID, ONENET_DEVICE_KEY);
    if (!Send_AT_Command(g_cmd_buffer, "OK", 5000)) {
        g_mqtt_state = MQTT_STATE_ERROR;
        Serial_Printf("Error: MQTTCFG set failed.\r\n");
        return;
    }
    Serial_Printf("Step 5: MQTTCFG Set OK.\r\n");
		
    // 5. 打开MQTT客户端
    snprintf(g_cmd_buffer, sizeof(g_cmd_buffer), "AT+MQTTOPEN=1,1,0,0,0,\"\",\"\"");
    if (!Send_AT_Command(g_cmd_buffer, "OK", 10000)) {
        g_mqtt_state = MQTT_STATE_ERROR;
        Serial_Printf("Error: MQTT open failed.\r\n");
        return;
    }
    Serial_Printf("Step 4: MQTT Client Opened.\r\n");

    // 6. 订阅下行主题（修改为正确的主题）
    //    订阅属性设置主题（平台下发配置用）
    snprintf(g_cmd_buffer, sizeof(g_cmd_buffer), 
             "AT+MQTTSUB=\"$sys/%s/%s/thing/property/set\",0",
             ONENET_PRODUCT_ID, ONENET_DEVICE_NAME);
    Send_AT_Command(g_cmd_buffer, "OK", 10000);
    //    订阅属性查询/上报回复主题
    snprintf(g_cmd_buffer, sizeof(g_cmd_buffer), "AT+MQTTSUB=\"%s\",0", 
             TOPIC_PROPERTY_POST);
    Send_AT_Command(g_cmd_buffer, "OK", 10000);
		
     snprintf(g_cmd_buffer, sizeof(g_cmd_buffer), "AT+MQTTSUB=\"%s\",0", 
             TOPIC_PROPERTY_QUERY_REPLY);
    Send_AT_Command(g_cmd_buffer, "OK", 10000);  
		 
    g_mqtt_state = MQTT_STATE_CONNECTED;
    Serial_Printf("Step 6: Topics subscribed. MQTT Init Complete!\r\n");
}

int hex_to_hexStr( const char *bufin, int len, char *bufout )
{
    int i = 0;
    if ( NULL == bufin || len <= 0 || NULL == bufout )
    {
        return (-1);
    }
    for ( i = 0; i < len; i++ )
    {
        sprintf( bufout + i * 2, "%02X", bufin[i] );
    }
    return (0);
}

void hexStr_to_hex( const unsigned char *source, unsigned char *dest, int sourceLen )
{
    short           i;
    unsigned char   highByte, lowByte;
    for ( i = 0; i < sourceLen; i += 2 )
    {
        highByte    = toupper( source[i] );
        lowByte     = toupper( source[i + 1] );
        if ( highByte > 0x39 )
            highByte -= 0x37;
        else
            highByte -= 0x30;
        if ( lowByte > 0x39 )
            lowByte -= 0x37;
        else
            lowByte -= 0x30;
        dest[i / 2] = (highByte << 4) | lowByte;
    }
    return;
}

// 发布属性数据（保持不变）
void OneNET_MQTT_Publish_Property(float temp, float humi) {
    if (g_mqtt_state != MQTT_STATE_CONNECTED) {
        Serial_Printf("MQTT not connected, cannot publish.\r\n");
        return;
    }
    g_msg_id++;
    snprintf(g_json_buf, sizeof(g_json_buf),
        "{\"id\":\"%u\",\"version\":\"1.0\",\"params\":{"
        "\"tem\":{\"value\":%.0f},"
        "\"humi\":{\"value\":%.0f}"		
        "}}",
        g_msg_id, 
		temp, humi);

    int json_len = strlen(g_json_buf);
    hex_to_hexStr(g_json_buf, json_len, g_hex_buf);

    snprintf(g_cmd_buffer, sizeof(g_cmd_buffer),
             "AT+MQTTPUB=\"%s\",0,0,0,%d,%s",
             TOPIC_PROPERTY_POST, json_len, g_hex_buf);
    
    Send_AT_Command(g_cmd_buffer, "OK", 5000);
}

// 心跳检测与断线重连（保持不变）
void OneNET_MQTT_Check_And_Reconnect(void) {
    static uint32_t last_heartbeat = 0;
    if (HAL_GetTick() - last_heartbeat > 60000) {
        last_heartbeat = HAL_GetTick();
        if (!Send_AT_Command("AT+MQTTSTAT?\r\n", "OK", 5000)) {
            Serial_Printf("MQTT disconnected. Trying to reconnect...\r\n");
            g_mqtt_state = MQTT_STATE_DISCONNECTED;
            OneNET_MQTT_Init();
            return;
        }
    }
}

/* ===== 以下为新增：平台下行属性解析与回复 ===== */

// 从 JSON 字符串中提取 "id" 字段的值（支持字符串或数字）
static int extract_request_id(const char *json, char *id_buf, int buf_len)
{
    const char *p = strstr(json, "\"id\"");
    if (!p) return 0;

    p += 4;
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;
    if (*p != ':') return 0;
    p++;
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;

    int is_string = (*p == '"');
    if (is_string) p++;

    int idx = 0;
    while (*p && idx < buf_len - 1) {
        if (is_string) {
            if (*p == '"') break;
        } else {
            if (*p == ',' || *p == '}' || *p == ' ' || *p == '\t' || *p == '\r' || *p == '\n')
                break;
        }
        id_buf[idx++] = *p++;
    }
    id_buf[idx] = '\0';
    return (idx > 0);
}

// 从 JSON 中解析指定 key 的整数值
static int parse_json_int(const char *json, const char *key) {
    char pattern[32];
    snprintf(pattern, sizeof(pattern), "\"%s\":", key);
    const char *p = strstr(json, pattern);
    if (!p) return 0;
    p += strlen(pattern);
    while (*p == ' ' || *p == '\t') p++;
    int val = 0;
    while (*p >= '0' && *p <= '9') {
        val = val * 10 + (*p - '0');
        p++;
    }
    return val;
}

// 从 JSON 中解析指定 key 的浮点数
static float parse_json_float(const char *json, const char *key) {
    char pattern[32];
    snprintf(pattern, sizeof(pattern), "\"%s\":", key);
    const char *p = strstr(json, pattern);
    if (!p) return 0.0f;
    p += strlen(pattern);
    while (*p == ' ' || *p == '\t') p++;
    char val[16];
    int i = 0;
    while (*p && *p != ',' && *p != '}' && *p != '\n' && i < 15) {
        val[i++] = *p++;
    }
    val[i] = '\0';
    return (float)atof(val);
}

// 发送属性设置回复（直接通过 USART1 发送，不调用 Send_AT_Command）
static void MQTT_Reply_Set(const char *request_id, int code, const char *msg)
{
    char reply_json[256];
    snprintf(reply_json, sizeof(reply_json),
             "{\"id\":\"%s\",\"code\":%d,\"msg\":\"%s\"}",
             request_id, code, msg);

    int json_len = strlen(reply_json);
    char hex_reply[512];
    hex_to_hexStr(reply_json, json_len, hex_reply);

    char topic[128];
    snprintf(topic, sizeof(topic), "$sys/%s/%s/thing/property/set_reply",
             ONENET_PRODUCT_ID, ONENET_DEVICE_NAME);

    char at_cmd[600];
    snprintf(at_cmd, sizeof(at_cmd),
             "AT+MQTTPUB=\"%s\",0,0,0,%d,%s",
             topic, json_len, hex_reply);
    USART1_send((u8*)at_cmd, strlen(at_cmd));
}

/* 由 usart.c 的 Send_AT_Command 调用的 URC 处理入口 */
void ProcessMN316MQTTURC(const char *urc_line)
{
    const char *json_start = strchr(urc_line, '{');
    if (!json_start) return;

    char request_id[64] = {0};
    if (!extract_request_id(json_start, request_id, sizeof(request_id))) {
        return;
    }

    tempMax = parse_json_float(json_start, "tempMax");
    humMax  = parse_json_int(json_start, "humMax");

    MQTT_Reply_Set(request_id, 200, "success");
}

