/*
 * **************************************
 * Copyright (c) 2023-2025 野牛物联网
 *      All rights reserved.
 * **************************************
 */

#ifndef __NB_API_H__
#define __NB_API_H__
#include "nb_at.h"
extern at_task at;

/*SOCKET通信方式下(包括UDP/TCP),模块初始化 */
int nb_soctet_init( int socketId, const char* host, uint16_t port, int proto );


/*UDP/TCP通信方式下,模块上报数据 */
int nb_socket_report( int socketId, const char* buf, int len );
int nb_socket_recv( int socketId, char* buf, int len );

/*MQTT通信方式下,模块初始化 */
int nb_mqtt_init( char* protocolVer );


/*MQTT通信方式下,模块连接服务器 */
int nb_mqtt_conn( char * brokerAddress, uint16_t port, char *clientID, char *userName, char *password );


/*MQTT通信方式下,模块发布消息 */
int nb_mqtt_pub( char* topic, char* buf );


/*MQTT通信方式下,模块订阅消息 */
int nb_mqtt_sub( char* topic );

void nb_urc_set( const struct at_urc *urc_table, uint32_t table_sz );

int nb_deinit( void );


#endif

