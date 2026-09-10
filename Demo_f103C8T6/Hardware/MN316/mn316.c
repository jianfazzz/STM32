#include "usart.h"
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include "mn316.h"
#include <ctype.h>   // 提供 toupper
/* ---- 外部变量声明（来自 usart.c） ---- */
extern char g_mqtt_recv_buffer[];
extern volatile uint8_t g_mqtt_recv_ready;

/* ---- 全局变量定义 ---- */
volatile MQTT_State g_mqtt_state = MQTT_STATE_DISCONNECTED;
volatile uint16_t g_msg_id = 0; 
static char g_json_buf[512];     // 用于构建JSON数据的缓冲区（只保留一个）
static char g_cmd_buffer[512];   // 用于构建AT指令的临时缓冲区
static char g_hex_buf[1024];     // 用于存储十六进制转换结果（JSON长度*2+1）

// 需要你在 main.h 或 mn316.h 中声明 extern float tempMax, humMax;
//// 如果已在其他地方定义，这里直接使用。
//extern float tempMax, humMax;   // 假设你在 main.c 中定义了这两个全局变量

/* ========== 新增：处理云平台下行数据 ========== */

// 手动解析 JSON 中的数值（避免引入 cJSON）
static int ParseJsonInt(const char *json, const char *key) {
    char search[32];
    snprintf(search, sizeof(search), "\"%s\"", key);
    char *p = strstr(json, search);
    if (!p) return -1;
    p = strchr(p, ':');  // 找冒号
    if (!p) return -1;
    p++;  // 跳过冒号
    while (*p == ' ' || *p == '\t') p++;
    return atoi(p);  // 取整数值
}


// 处理属性查询（重新上报当前值）
static void MN316_Handle_Property_Query(void) {
    Serial_Printf("Query received, reporting current status...\r\n");
//    // 重新上报温湿度（假设你已有 temperature, hum 全局变量）
//    extern float temperature, hum;  // 在 main.c 中定义
    OneNET_MQTT_Publish_Property(temperature, hum,tempMax,humMax);
}

// 主循环调用的下行数据处理函数
void MN316_Process_Received_Data(void) {
    if (g_mqtt_recv_ready == 0) return;
    g_mqtt_recv_ready = 0;

    // 调试打印（确认进入）
    Serial_Printf("[PROCESS] %s\r\n", g_mqtt_recv_buffer);

    char *line = g_mqtt_recv_buffer;
    if (strstr(line, "+MQTTPUBLISH") == NULL) return;

    // 提取 topic 和 payload（代码不变，但加入调试打印）
    char *p = strstr(line, "+MQTTPUBLISH:");
    if (!p) return;
    p += strlen("+MQTTPUBLISH:");
    int comma_count = 0;
    char *topic_start = p;
    while (*topic_start && comma_count < 4) {
        if (*topic_start == ',') comma_count++;
        topic_start++;
    }
    char *topic_end = strchr(topic_start, ',');
    if (!topic_end) return;
    char topic[64];
    int topic_len = topic_end - topic_start;
    if (topic_len >= sizeof(topic)) topic_len = sizeof(topic) - 1;
    strncpy(topic, topic_start, topic_len);
    topic[topic_len] = '\0';
    Serial_Printf("Topic: %s\r\n", topic);   // 打印 topic

    char *len_start = topic_end + 1;
    char *len_end = strchr(len_start, ',');
    if (!len_end) return;
    int payload_len = atoi(len_start);
    char *payload_start = len_end + 1;
    char *end = strstr(payload_start, "\r\n");
    if (end) *end = '\0';
    Serial_Printf("Payload: %s\r\n", payload_start);   // 打印 payload

    // 分发处理
    if (strstr(topic, "property/set") != NULL) {
        MN316_Handle_Property_Set(payload_start);
    } else if (strstr(topic, "property/post/reply") != NULL) {
        MN316_Handle_Property_Query();   // 或处理其他响应
    } else {
        Serial_Printf("Unknown topic\r\n");
    }
}

/* ====================================================== */

// 初始化MQTT连接（上电后调用一次）
void OneNET_MQTT_Init(void) {
    g_mqtt_state = MQTT_STATE_CONNECTING;
    Serial_Printf("Starting MN316 MQTT Init...\r\n");

    // 1. 基础通信检查（确认模组响应正常）
    if (!Send_AT_Command("AT", "OK", 5000)) {
        g_mqtt_state = MQTT_STATE_ERROR;
        Serial_Printf("Error: No response from MN316. Check hardware.\r\n");
        return;
    }
    Serial_Printf("Step 1: AT OK.\r\n");

    // 2. 查询SIM卡状态
    if (!Send_AT_Command("AT+CPIN?", "READY", 5000)) {
        g_mqtt_state = MQTT_STATE_ERROR;
        Serial_Printf("Error: SIM not ready. Check SIM card.\r\n");
        return;
    }
    Serial_Printf("Step 2: SIM OK.\r\n");

    // 3. 检查网络注册状态
    if (!Send_AT_Command("AT+CEREG?", "CTZEU", 20000)) {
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
    Serial_Printf("Step 4: MQTTCFG Set OK.\r\n");
	
    // 5. 打开MQTT客户端
    snprintf(g_cmd_buffer, sizeof(g_cmd_buffer), "AT+MQTTOPEN=1,1,0,0,0,\"\",\"\"");
    if (!Send_AT_Command(g_cmd_buffer, "MQTTOPEN:OK", 10000)) {
        g_mqtt_state = MQTT_STATE_ERROR;
        Serial_Printf("Error: MQTT open failed.\r\n");
        return;
    }
    Serial_Printf("Step 5: MQTT Client Opened.\r\n");
		delay_ms(500);
    snprintf(g_cmd_buffer, sizeof(g_cmd_buffer), "AT+MQTTSUB=\"%s\",0", 
             TOPIC_PROPERTY_SET_REPLY);
    Send_AT_Command(g_cmd_buffer, "OK", 10000);
		delay_ms(500);
    snprintf(g_cmd_buffer, sizeof(g_cmd_buffer), "AT+MQTTSUB=\"%s\",0", 
             TOPIC_PROPERTY_POST);
    Send_AT_Command(g_cmd_buffer, "OK", 10000);		
		delay_ms(500);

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

// 心跳检测与断线重连
void OneNET_MQTT_Check_And_Reconnect(void) {
    static uint32_t last_heartbeat = 0;
    // 每隔60秒查询一次连接状态
    if (HAL_GetTick() - last_heartbeat > 60000) {
        last_heartbeat = HAL_GetTick();
        if (!Send_AT_Command("AT+MQTTSTAT?\r\n", "OK", 5000)) {
            Serial_Printf("MQTT disconnected. Trying to reconnect...\r\n");
            g_mqtt_state = MQTT_STATE_DISCONNECTED;
            OneNET_MQTT_Init();  	// 重新初始化
            return;
        }
    }
}
// 发布属性数据（温度、湿度等）
void OneNET_MQTT_Publish_Property(float temp, float humi,int tempMax, int humMax) {
    if (g_mqtt_state != MQTT_STATE_CONNECTED) {
        Serial_Printf("MQTT not connected, cannot publish.\r\n");
        return;
    }
    g_msg_id++;
    // 构建符合OneJSON规范的JSON字符串
    snprintf(g_json_buf, sizeof(g_json_buf),
        "{\"id\":\"%u\",\"version\":\"1.0\",\"params\":{"
        "\"tem\":{\"value\":%.0f},"
        "\"humi\":{\"value\":%.0f},"		
        "\"tempMax\":{\"value\":%d},"
        "\"humMax\":{\"value\":%d}"			
        "}}",
        g_msg_id, 
		temp, humi,tempMax, humMax);

    // 将 JSON 字符串转换为十六进制字符串（大写，无空格）
    int json_len = strlen(g_json_buf);
    hex_to_hexStr(g_json_buf, json_len, g_hex_buf);

    // 发送 Publish 指令，数据部分直接跟十六进制字符串，不加双引号
    snprintf(g_cmd_buffer, sizeof(g_cmd_buffer),
             "AT+MQTTPUB=\"%s\",0,0,0,%d,%s",
             TOPIC_PROPERTY_POST, json_len, g_hex_buf);
    
    Send_AT_Command(g_cmd_buffer, "OK", 5000);
}
// 处理属性设置
static void MN316_Handle_Property_Set(const char *payload) {
    int new_tempMax = ParseJsonInt(payload, "tempMax");
    if (new_tempMax >= 0) {
        tempMax = (float)new_tempMax;
    }	
	
    int new_humMax = ParseJsonInt(payload, "humMax");
    if (new_humMax >= 0) {
        humMax = (float)new_humMax;
    }

}
//void test(){
//	
//    while (1)
//    {
//			#if(key_pad_Set)	
//				Keypad_Handle();
//				KeyPress(Keypad_Scan());				
//			#endif	
//			#if(button_Set)	
//				KeyScanHandle();
//			#endif	

//			Display();
//			CotorFun();		

//			OneNET_MQTT_Publish_Property(temperature, hum,tempMax, humMax);//上报
//			MN316_Process_Received_Data();				//下发
//			OneNET_MQTT_Check_And_Reconnect();		//心跳包		

//		}
//}

		
		