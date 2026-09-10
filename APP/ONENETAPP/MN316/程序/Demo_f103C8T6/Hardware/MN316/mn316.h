#ifndef _MN316_H
#define _MN316_H

#include "main.h"

#define ONENET_PRODUCT_ID   "0r8JR5w7Ow"
#define ONENET_DEVICE_NAME  "test"
#define ONENET_DEVICE_KEY   "version=2018-10-31&res=products%2F0r8JR5w7Ow%2Fdevices%2Ftest&et=1907026643&method=md5&sign=HwvCWvt1ekeDf0I5RstGjQ%3D%3D"

#define ONENET_MQTT_BROKER  "183.230.40.96"
#define ONENET_MQTT_PORT    1883

#define TOPIC_PROPERTY_POST        "$sys/0r8JR5w7Ow/test/thing/property/post"
#define TOPIC_PROPERTY_SET_REPLY   "$sys/0r8JR5w7Ow/test/thing/property/set"
#define TOPIC_PROPERTY_QUERY_REPLY "$sys/0r8JR5w7Ow/test/thing/property/post/reply"

typedef enum {
    MQTT_STATE_DISCONNECTED = 0,
    MQTT_STATE_CONNECTING,
    MQTT_STATE_CONNECTED,
    MQTT_STATE_ERROR
} MQTT_State;

extern volatile MQTT_State g_mqtt_state;
extern volatile uint16_t   g_msg_id;
static void MN316_Handle_Property_Set(const char *payload);

void OneNET_MQTT_Init(void);
void OneNET_MQTT_Publish_Property(float temp, float humi,int tempMax, int humMax);
void MN316_Process_Received_Data(void);
	
void OneNET_MQTT_Check_And_Reconnect(void);
void ProcessMN316MQTTURC(const char *urc_line);
int  hex_to_hexStr(const char *bufin, int len, char *bufout);

#endif


