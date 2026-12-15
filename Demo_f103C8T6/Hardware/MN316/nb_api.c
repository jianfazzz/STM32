
#include "nb_api.h"
#include "mn316.h"
#include "delay.h"
static char     g_host[32];
static uint16_t g_port;
static uint16_t g_proto;

/*模块上电通用初始化 */
int nb_comm_init()
{
    int ret;
    int timecnt = 0;

    at_config at_user_conf = {
        .name       = AT_MODU_NAME,
        .usart_port = AT_USART_PORT,
        .buardrate  = AT_BUARDRATE,
        .cmd_begin  = AT_CMD_BEGIN,
        .line_end   = AT_LINE_END,
        .mux_mode   = 1,    /*support multi connection mode */
        .timeout    = 2000, /*  ms */
    };

    at.init( &at_user_conf );

    ret = NB_checkDevice();

    /*复位模块 */
    ret = NB_pwrdown();

    for ( timecnt = 1; timecnt <= 8; timecnt++ )
    {
        printf( "[INFO]Waiting power on %d\r\n", timecnt );
        delay_ms( 1000 );
    }

    while ( 1 )
    {
        ret = NB_checkDevice();
        if ( ret == AT_OK )
            break;
        delay_ms( 500 );
    }
    NB_setATI( 0 );             /*关闭回显 */
    ret = 0;
    while ( 1 )
    {
        ret = 0;
        ret |= NB_getCimi();
        ret |= NB_getCGSN();

        if ( ret == AT_OK )
            break;
        delay_ms( 500 );
    }

    /*等待注网成功 */
    while ( timecnt < 120 )
    {
        ret = NB_netstat();
        printf( "[INFO]Waiting for join network\r\n" );
        printf( "[INFO]NB_netstat\r\n" );
        ret = NB_checkCsq();
        printf( "[INFO]NB_checkCsq\r\n" );
        ret = NB_getCereg();
        printf( "[INFO]NB_getCereg \r\n" );
        ret |= NB_queryIp();
        if ( ret == AT_OK )
        {
            break;
        }
        delay_ms( 500 );
        timecnt++;
    }
    printf( "[INFO]Join network success!\r\n" );
    ret |= NB_getCereg();

    if ( ret < 0 )
    {
        printf( "[ERROR]Reg network fail %d\r\n", ret );
        return (ret);
    }
    printf( "[INFO]Reg network success!\r\n" );
    return (ret);
}


/*SOCKET通信方式下(包括UDP/TCP),模块初始化 */
int nb_soctet_init( int socketId, const char* host, uint16_t port, int proto )
{
    int ret;
    nb_comm_init();
    ret = NB_MN316_socketCreate( 0, (char *) host, port, proto );
    if ( ret != AT_OK )
    {
        printf( "[INFO]nb_MN316_socketCreate fail\n" );
    }
    memcpy( g_host, host, strlen( host ) + 1 );
    g_port  = port;
    g_proto = proto;
    return (ret);
}


/*UDP/TCP通信方式下,模块上报数据 */
int nb_socket_report( int socketId, const char* buf, int len )
{
    int ret;
    if ( buf == NULL || len <= 0 )
        return (-1);
    ret = NB_MN316_socketStrSend( socketId, buf, len,
                                  g_host, g_port, g_proto );
    return (ret);
}


/*UDP/TCP通信方式下,读取模块数据 */
int nb_socket_recv( int socketId, char* buf, int len )
{
    int ret;
    if ( buf == NULL || len <= 0 )
        return (-1);
    ret = NB_MN316_socketStrRecv( socketId, buf, len );
    return (ret);
}


/*MQTT通信方式下,模块初始化 */
int nb_mqtt_init( char* protocolVer )
{
    int ret;
    nb_comm_init();

    ret = NB_MN316_mqttOpen( protocolVer );
    if ( ret == AT_OK )
        printf( "[INFO]nb_MN316_mqtt open\r\n" );
    return (ret);
}


/*MQTT通信方式下,模块连接 */
int nb_mqtt_conn( char * brokerAddress, uint16_t port, char *clientID, char *userName, char *password )
{
    int ret;

    ret = NB_MN316_mqttConnet( brokerAddress, port, clientID, userName, password );
    if ( ret == AT_OK )
        printf( "[INFO]nb_MN316_mqtt set config success\r\n" );
    return (ret);
}


/*MQTT通信方式下,模块订阅消息 */
int nb_mqtt_sub( char* topic )
{
    return (NB_MN316_mqttSub( topic ) );
}


/*MQTT通信方式下,模块上报数据 */
int nb_mqtt_pub( char* topic, char* buf )
{
    return (NB_MN316_mqttPub( topic, buf, strlen( buf ) ) );
}


/*
 * 注册模块URC上报通知，通过回调函数实现通知功能
 */
void nb_urc_set( const struct at_urc *urc_table, uint32_t table_sz )
{
    at_set_urc_table( urc_table, table_sz );
}


int nb_deinit( void )
{
    NB_pwrdown();
    at.deinit();
    return (0);
}

