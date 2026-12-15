#include "main.h"
#include "esp8266_ot.h"
#include <stdlib.h>

#define PRODUCEKEY          "Fe4qS0P1u8"
#define DEVICENAME          "test"
#define TOKEN               "version=2018-10-31&res=products%2FFe4qS0P1u8%2Fdevices%2Ftest&et=1907026643&method=md5&sign=C6Rk9TG2Hmn%2BGzKdGPdIIw%3D%3D"

static const char MQTT_CONFIG_CMD[] = "AT+MQTTUSERCFG=0,1,\"%s\",\"%s\",\"%s\",0,0,\"\"\r\n";
static const char MQTT_SUBSCRIBE_CMD[] = "AT+MQTTSUB=0,\"$sys/%s/%s/thing/property/%s\",%d\r\n";

#if (USART1_ESP)
    #define ESP8266_BUF         U1Buffer
    #define ESP8266_CNT         UART1_Rx_cnt
    #define ESP8266_BUFF_SIZE   USART_REC_LEN
    #define ESP8266_SEND(data, len)  USART1_send((unsigned char *)data, len)
#elif (USART2_ESP)
    #define ESP8266_BUF         U2Buffer
    #define ESP8266_CNT         UART2_Rx_cnt
    #define ESP8266_BUFF_SIZE   USART_REC_LEN
    #define ESP8266_SEND(data, len)  USART2_send((unsigned char *)data, len)
#else
    #error "Please define ESP8266_UART as USART1 or USART2!"
#endif

/*---------------- 环形缓冲区 -----------------*/
#define ESP_RX_BUF_SIZE  1024
static uint8_t  esp_rx_ring[ESP_RX_BUF_SIZE];
static volatile uint16_t esp_rx_head = 0;
static uint16_t esp_rx_tail = 0;

void ESP8266_FeedByte(uint8_t ch)
{
    esp_rx_ring[esp_rx_head] = ch;
    esp_rx_head = (esp_rx_head + 1) % ESP_RX_BUF_SIZE;
}

int ESP8266_ReadLine(char *line, int max_len, uint32_t timeout_ms)
{
    uint32_t start = HAL_GetTick();
    int idx = 0;
    while (1) {
        while (esp_rx_head != esp_rx_tail) {
            char c = esp_rx_ring[esp_rx_tail];
            esp_rx_tail = (esp_rx_tail + 1) % ESP_RX_BUF_SIZE;
            line[idx++] = c;
            if (c == '\n' || idx >= max_len - 1) {
                line[idx] = '\0';
                return idx;
            }
        }
        if (HAL_GetTick() - start >= timeout_ms) {
            if (idx > 0) {
                line[idx] = '\0';
                return idx;
            }
            return 0;
        }
        HAL_Delay(1);
    }
}

void ESP8266_FlushRing(void)
{
    esp_rx_tail = esp_rx_head;
}

void ESP8266_Clear(void)
{
    memset(ESP8266_BUF, 0, ESP8266_BUFF_SIZE);
    ESP8266_CNT = 0;
}

_Bool ESP8266_SendCmd(char *cmd, char *res, uint32_t timeout_ms)
{
    ESP8266_FlushRing();
    ESP8266_SEND((unsigned char *)cmd, strlen(cmd));

    char line[128];
    uint32_t start = HAL_GetTick();
    while (HAL_GetTick() - start < timeout_ms)
    {
        if (ESP8266_ReadLine(line, sizeof(line), 50))
        {
            if (strstr(line, "+MQTTSUBRECV:") != NULL)
            {
                ProcessMQTTURC(line);
                continue;
            }
            if (strstr(line, res) != NULL)
                return 0;
            if (strstr(line, "ERROR") != NULL)
                return 1;
        }
    }
    return 1;
}

void Onenet_Init(void)
{
    uint8_t Judge = 0;
    Judge = ESP8266_OneNet_Init();
    HAL_Delay(500);
    while (Judge);
}

char ESP8266_OneNet_Init(void)
{
    char cmd[512];
    ESP8266_Clear();

    if (ESP8266_SendCmd("AT+RST\r\n", "ready", 5000))
        return 1;
    HAL_Delay(1000);

    if (ESP8266_SendCmd("AT\r\n", "OK", 2000))
        return 2;

    if (ESP8266_SendCmd("AT+CWMODE=1\r\n", "OK", 2000))
        return 3;

    if (ESP8266_SendCmd("AT+CWDHCP=1,1\r\n", "OK", 2000))
        return 4;

    if (ESP8266_SendCmd("AT+CWJAP=\"main\",\"88888888\"\r\n", "GOT IP", 10000))
        return 5;

    memset(cmd, 0, sizeof(cmd));
    snprintf(cmd, sizeof(cmd), MQTT_CONFIG_CMD, DEVICENAME, PRODUCEKEY, TOKEN);
    if (ESP8266_SendCmd(cmd, "OK", 5000))
        return 6;

    if (ESP8266_SendCmd("AT+MQTTCONN=0,\"mqtts.heclouds.com\",1883,1\r\n", "OK", 10000))
        return 7;

    memset(cmd, 0, sizeof(cmd));
    snprintf(cmd, sizeof(cmd), MQTT_SUBSCRIBE_CMD, PRODUCEKEY, DEVICENAME, "post/reply", 2);
    if (ESP8266_SendCmd(cmd, "OK", 5000))
        return 8;

    memset(cmd, 0, sizeof(cmd));
    snprintf(cmd, sizeof(cmd), MQTT_SUBSCRIBE_CMD, PRODUCEKEY, DEVICENAME, "set", 2);
    if (ESP8266_SendCmd(cmd, "OK", 5000))
        return 9;

    ESP8266_Clear();
    return 0;
}

// 发送属性设置回复
int ESP8266_MQTT_Reply_Set(const char *request_id, int code, const char *msg)
{
    char cmd[512];
    snprintf(cmd, sizeof(cmd),
        "AT+MQTTPUB=0,\"$sys/%s/%s/thing/property/set/reply\","
        "\"{\\\"id\\\":\\\"%s\\\",\\\"code\\\":%d,\\\"msg\\\":\\\"%s\\\"}\",0,0\r\n",
        PRODUCEKEY, DEVICENAME, request_id, code, msg);
    ESP8266_SEND((unsigned char *)cmd, strlen(cmd));
    delay_ms(50);
//		Serial_Printf("AT+MQTTPUB=0,\"$sys/%s/%s/thing/property/set/reply\","
//        "\"{\\\"id\\\":\\\"%s\\\",\\\"code\\\":%d,\\\"msg\\\":\\\"%s\\\"}\",0,0\r\n",
//        PRODUCEKEY, DEVICENAME, request_id, code, msg);
    return 0;
}
// 从 JSON 字符串中提取 "id" 字段的值（支持字符串或数字）
static int extract_request_id(const char *json, char *id_buf, int buf_len)
{
    const char *p = strstr(json, "\"id\"");
    if (!p) return 0;

    p += 4; // 跳过 "id"
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;
    if (*p != ':') return 0;
    p++;
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;

    // 判断值类型
    int is_string = (*p == '"');
    if (is_string) p++; // 跳过开始的引号

    int idx = 0;
    while (*p && idx < buf_len - 1) {
        if (is_string) {
            if (*p == '"') break; // 结束引号
        } else {
            // 数字类型：遇到逗号、右花括号、空白结束
            if (*p == ',' || *p == '}' || *p == ' ' || *p == '\t' || *p == '\r' || *p == '\n')
                break;
        }
        id_buf[idx++] = *p++;
    }
    id_buf[idx] = '\0';
    return (idx > 0);
}
// 从 JSON 中解析指定 key 的整数值（适用于 tempMax、humMax 等整数属性）
static int parse_json_int(const char *json, const char *key) {
    char pattern[32];
    snprintf(pattern, sizeof(pattern), "\"%s\":", key);
    const char *p = strstr(json, pattern);
    if (!p) return 0;

    p += strlen(pattern);
    // 跳过空白（AT返回的JSON一般无空白，但安全起见）
    while (*p == ' ' || *p == '\t') p++;

    int val = 0;
    while (*p >= '0' && *p <= '9') {
        val = val * 10 + (*p - '0');
        p++;
    }
    return val;
}
// 如果需要解析浮点数（例如温度可能带小数），可使用此函数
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
void ESP8266_ProcessPending(void)
{
    char line[128];
    while (esp_rx_head != esp_rx_tail)
    {
        if (ESP8266_ReadLine(line, sizeof(line), 0))
        {
            if (strstr(line, "+MQTTSUBRECV:") != NULL)
                ProcessMQTTURC(line);
        }
        else
            break;
    }
}
// 返回值：1-成功解析到浮点数，0-未找到该字段
static int parse_json_float_ex(const char *json, const char *key, float *out_val) {
    char pattern[32];
    snprintf(pattern, sizeof(pattern), "\"%s\":", key);
    const char *p = strstr(json, pattern);
    if (!p) return 0;

    p += strlen(pattern);
    while (*p == ' ' || *p == '\t') p++;

    char val[16];
    int i = 0;
    while (*p && *p != ',' && *p != '}' && *p != '\n' && i < 15) {
        val[i++] = *p++;
    }
    val[i] = '\0';
    *out_val = (float)atof(val);
    return 1;
}

// 返回值：1-成功解析到整数，0-未找到该字段
static int parse_json_int_ex(const char *json, const char *key, int *out_val) {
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
    *out_val = val;
    return 1;
}
int ESP8266_MQTTSend(uint8_t temperature, uint8_t hum,float tempMax, uint8_t humMax)
{
    char SendArray[512];
    snprintf(SendArray, sizeof(SendArray),
        "AT+MQTTPUB=0,\"$sys/%s/%s/thing/property/post\","
        "\""
        "{\\\"id\\\": \\\"123\\\"\\,\\\"params\\\":{"
            "\\\"TEM\\\":{\\\"value\\\":%d}\\,"
            "\\\"HUM\\\":{\\\"value\\\":%d}\\,"
            "\\\"tempMax\\\":{\\\"value\\\":%.1f}\\,"		
            "\\\"humMax\\\":{\\\"value\\\":%d}"
        "}}"
        "\""
        ",0,0\r\n",
        PRODUCEKEY, DEVICENAME, temperature, hum,tempMax,humMax);

    ESP8266_SEND(SendArray, strlen(SendArray));
    delay_ms(50);
    ESP8266_Clear();
    return 0;
}
void ProcessMQTTURC(const char *urc_line) {
    // 提取主题
    const char *topic_start = strchr(urc_line, '"');
    if (!topic_start) return;
    const char *topic_end = strchr(topic_start + 1, '"');
    if (!topic_end) return;
    
    char topic[128];
    int len = topic_end - topic_start - 1;
    if (len >= (int)sizeof(topic)) return;
    strncpy(topic, topic_start + 1, len);
    topic[len] = '\0';
    
    // 只处理属性设置主题
    if (strstr(topic, "/thing/property/set") == NULL) {
        return;
    }
    
    // 找到完整 JSON 的起始（第一个 '{'）
    const char *json_start = strchr(urc_line, '{');
    if (!json_start) return;
    
    // 提取 request_id（外层 JSON 中的 id）
    char request_id[64] = {0};
    if (!extract_request_id(json_start, request_id, sizeof(request_id))) {
        return; 
    }
    
    // 解析 params 内的属性
		//支持float和int,根据数据类型调用parse_json_float_ex();或者parse_json_int_ex();
    float new_tempMax;
    int new_humMax;
    if (parse_json_float_ex(json_start, "tempMax", &new_tempMax)) {
        tempMax = new_tempMax;
    }
    if (parse_json_int_ex(json_start, "humMax", &new_humMax)) {
        humMax = new_humMax;
    }
		

		
    // 回复
    ESP8266_MQTT_Reply_Set(request_id, 200, "success");
}


//void xx(void)
//{
//		Onenet_Init();

//		ESP8266_MQTTSend(temperature, hum, tempMax, humMax);
//		ESP8266_ProcessPending();
//		HAL_Delay(10);
//}


