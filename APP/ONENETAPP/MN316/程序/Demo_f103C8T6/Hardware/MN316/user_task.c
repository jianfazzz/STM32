
#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include "nb_api.h"
#include "mn316.h"
#include "user_task.h"
#include "delay.h"


#define DEMO_UDP_HOST   "123.207.210.43"
#define DEMO_UDP_PORT   (9999)

#define DEMO_TCP_HOST   "123.207.210.43"
#define DEMO_TCP_PORT   (8888)

#define DEMO_MQTT_HOST      "123.207.210.43"
#define DEMO_MQTT_PORT      (1883)
#define DEMO_MQTT_Cient_ID  "clientExample_1234"
#define DEMO_MQTT_UserName  ""
#define DEMO_MQTT_Password  ""
#define DEMO_MQTT_TOPIC     "topic/example_8808"

#define DEMO_ONNET_brokerAddress    "183.230.40.96"
#define DEMO_ONNET_port             (1883)
#define DEMO_ONNET_cientId          "EC800816"
#define DEMO_ONNET_userName         "WtF1aQE659"
#define DEMO_ONNET_password         "version=2018-10-31&res=products%2FWtF1aQE659%2Fdevices%2FEC800816&et=2537256630&method=md5&sign=VJfBWuWM43wPgj%2BH7B0G8w%3D%3D"
#define DEMO_ONNET_pubtopic         "$sys/WtF1aQE659/EC800816/thing/property/post"
#define DEMO_ONNET_subtopic         "$sys/WtF1aQE659/EC800816/thing/property/set"

#define DEMO_ALIYUN_brokerAddress   "iot-06z00f8bo0pxsix.mqtt.iothub.aliyuncs.com"
#define DEMO_ALIYUN_port            (1883)
#define DEMO_ALIYUN_cientId         "k0jupm3hCdL.ML307842|securemode=2,signmethod=hmacsha256,timestamp=1701254764452|"
#define DEMO_ALIYUN_userName        "ML307842&k0jupm3hCdL"
#define DEMO_ALIYUN_password        "3d6c79c780d8923307a9ac2b00a57b5881fc4950d13389f8bc2c18fd84b6e3ef"
#define DEMO_ALIYUN_pubtopic        "/sys/k0jupm3hCdL/ML307842/thing/event/property/post"
#define DEMO_ALIYUN_subtopic        "/sys/k0jupm3hCdL/ML307842/thing/event/property/set"

uint8_t g_connetOkFlage         = 0;
uint8_t g_mqttOpenOkFlage       = 0;
uint8_t g_mqttConnetOkFlage     = 0;
uint8_t g_onenetConnetEvent     = 0;

char                    sendData[128];
char                    recvData[128];


void nb_mqtt_dataIoctl( const char *buf, unsigned long size )
{
    char    recvData[256];
    int     socketId;
    printf( "[INFO]This is nb_mqtt_dataIoctl!\r\n" );
    memset( recvData, 0, 256 );
    memcpy( recvData, buf, size );

    if ( strstr( (char *) recvData, "+MQTTOPEN:OK" ) != NULL )
    {
        g_mqttConnetOkFlage = 1;
    }
    else if ( strstr( (char *) recvData, "+MQTTPUBLISH:" ) != NULL )
    {
        printf( "[INFO]MQTT RECV success!\r\n" );
        printf( "%s", recvData );
    }
}


static struct at_urc mqtt_urc_table[] = {
    { "+MQTTOPEN:",    "\r\n", nb_mqtt_dataIoctl },
    { "+MQTTPUBLISH:", "\r\n", nb_mqtt_dataIoctl },
};

void nb_mqtt_task_entry( void )
{
    uint32_t    uwRet = 0;
    int32_t     atRet = AT_FAILED;
    uint32_t    count = 0;
    float       temp = 24, ill = 54.0, light = 26.0;
    char        sendData[256];

    printf( "[INFO]This is nb_mqtt_task_entry!\r\n" );
    g_mqttOpenOkFlage = 0;
    nb_urc_set( mqtt_urc_table, sizeof(mqtt_urc_table) / sizeof(mqtt_urc_table[0]) );
    /*1.1打开 */
    atRet = nb_mqtt_init( NULL );

    if ( atRet != 0 )
    {
        printf( "[ERROR]nb_mqtt_init fail \r\n" );
        return;
    }

    /*1.2连接 */
    g_mqttConnetOkFlage = 0;
    atRet               = nb_mqtt_conn( DEMO_MQTT_HOST, DEMO_MQTT_PORT, DEMO_MQTT_Cient_ID, NULL, NULL );
    if ( atRet != 0 )
    {
        printf( "[ERROR]nb_mqtt_conn fail \r\n" );
        return;
    }

    count = 0;
    while ( 1 )
    {
        if ( g_mqttConnetOkFlage == 1 )
        {
            printf( "[INFO]Mqtt connect success!\r\n" );
            break;
        }
        delay_ms( 1000 );
        if ( count > 120 )
        {
            printf( "[ERROR]Mqtt connect timeout \r\n" );
            return;
        }
    }

    /*1.3订阅消息 */
    uwRet = nb_mqtt_sub( DEMO_MQTT_TOPIC );
    if ( uwRet != 0 )
    {
        printf( "[ERROR]Mqtt Subscriber error \r\n" );
        return;
    }

    /*1.4发布消息 */
    count = 0;
    while ( 1 )
    {
        count++;
        /*随机数据 */
        sprintf( sendData, "hello yeniu!I am MN316,cnt%d!", count );
        printf( "\r\n" );
        printf( "[INFO]*****************************************\r\n" );
        printf( "[INFO]MQTT publish-->%s\r\n", sendData );

        nb_mqtt_pub( DEMO_MQTT_TOPIC, sendData );
         delay_ms( 5000 );

        if ( count > 10 )
            break;
    }
}


void nb_onenet_dataIoctl( const char *buf, unsigned long size )
{
    char    recvData[256];
    int     recvLen;
    printf( "[INFO]This is nb_onenet_dataIoctl!\r\n" );
    memset( recvData, 0, 256 );
    memcpy( recvData, buf, size );

    if ( strstr( (char *) recvData, "+MQTTOPEN:OK" ) != NULL )
    {
        g_mqttConnetOkFlage = 1;
    }
    else if ( strstr( (char *) recvData, "+MQTTPUBLISH:" ) != NULL )
    {
        printf( "[INFO]MQTT RECV success!\r\n" );
        printf( "%s", recvData );
    }
}


static struct at_urc onenet_urc_table[] = {
    { "+MQTTOPEN:",    "\r\n", nb_mqtt_dataIoctl },
    { "+MQTTPUBLISH:", "\r\n", nb_mqtt_dataIoctl },
};

void nb_onenet_task_entry( void )
{
    uint32_t    uwRet   = 0;
    int32_t     atRet   = AT_FAILED;
    uint32_t    count   = 0;
    char        sendData[256];
    float       temp = 24, ill = 54.0, light = 26.0;

    //printf( "[INFO]This is nb_onenet_task_entry!\r\n" );
    /*1.1打开 */
    nb_urc_set( onenet_urc_table, sizeof(onenet_urc_table) / sizeof(onenet_urc_table[0]) );

    /*1.2连接 */
    g_mqttConnetOkFlage = 0;
    atRet               = nb_mqtt_conn( DEMO_ONNET_brokerAddress, DEMO_ONNET_port,
                                        DEMO_ONNET_cientId, DEMO_ONNET_userName, DEMO_ONNET_password );
    if ( atRet != 0 )
    {
        //printf( "[ERROR]nb_mqtt_conn fail \r\n" );
        return;
    }

    count = 0;
    while ( 1 )
    {
        if ( g_mqttConnetOkFlage == 1 )
        {
            //printf( "[INFO]onenet Mqtt connect success!\r\n" );
            break;
        }
        delay_ms( 1000 );
      
        if ( count > 120 )
        {
            //printf( "[ERROR]onenet Mqtt connect timeout \r\n" );
            return;
        }
    }

    /*1.3订阅消息 */
    uwRet = nb_mqtt_sub( DEMO_ONNET_subtopic );
    if ( uwRet != 0 )
    {
        //printf( "[ERROR]onenet Mqtt Subscriber error \r\n" );
        return;
    }

    g_onenetConnetEvent = 0;
    count               = 0;
    while ( 1 )
    {
        count++;
        /*数据sendData */
        /*{"id":"123","version":"1.0","params":{"CurrentTemperature":{"value":11.3},"LightLux":{"value":1000.3},"SoilMoisture":{"value":51.4}}} */
        sprintf( sendData, "{\
\"id\":\"1234\",\
\"version\":\"1.0\",\
\"params\":{\
\"CurrentTemperature\":{\"value\":%2.1f},\
\"LightLux\":{\"value\":%3.1f},\
\"SoilMoisture\":{\"value\":%2.1f}}\
}", temp, light, ill );
        //printf( "\r\n" );
       // printf( "[INFO]*****************************************\r\n" );
        //printf( "[INFO]Onenet send %d-->%s\r\n", count, sendData );
        uwRet = nb_mqtt_pub( DEMO_ONNET_pubtopic, sendData );
        if ( uwRet != 0 )
            return;
        delay_ms( 5000 );

        temp    += 0.1;
        temp    = temp > 38.0 ? 24.0 : temp;

        light   += 0.1;
        light   = light > 99.9 ? 24.0 : light;

        ill += 0.1;
        ill = ill > 99.9 ? 24.0 : ill;

        if ( count > 10 )
            break;
    }
}


uint32_t nb_task( NBAppDemoPath_t protocolType )
{
    uint32_t    uwRet = 0;
    char        taskName[32];
    void        (*threadnb_entry)();

    
    if ( protocolType == NBDemoPath_ONENET )
    {
        memcpy( taskName, "nb_onenet_task", strlen( "nb_onenet_task" ) );
        threadnb_entry = nb_onenet_task_entry;
    }
    threadnb_entry();
    return (uwRet);
}


uint32_t create_work_test( NBAppDemoPath_t protocolType )
{
    uint32_t uwRet = 0;    
    uwRet           = nb_task( protocolType );
    if ( uwRet != 0 )
    {
        return (0);
    }
    return (uwRet);
}

