
#include <stdio.h>
#include <string.h>
#include "nb_api.h"
#include "mn316.h"
#include "sys.h"
#include "string.h"
#include "nb_at.h"
#include "main.h"
#include "delay.h"
extern UART_HandleTypeDef UART1_Handler;
extern TIM_HandleTypeDef htim2;
static UART_HandleTypeDef   huartx;

static uint16_t             uartxRxstate    = 0;
static uint16_t             uartxTxstate    = 0;
static uint8_t              uartxRxBuf[512];
static uint8_t              uartxTxBuf[512];
static uint8_t              aRxBuffer[128];
static const struct at_urc  *gUrcTable;
static uint8_t              gUrcTableSize;

uint8_t NBAT_checkUrc( uint8_t *outResponse, uint32_t len );


#define    UARTX_RECV_END (0x8000)

void HAL_UART_RxCpltCallback( UART_HandleTypeDef *huart )
{
    HAL_UART_Receive_IT( &UART1_Handler, (uint8_t *) &aRxBuffer, 1 ); /*再开启接收中断 */
}


void USART1_IRQHandler( void )
{
    if ( UART1_Handler.Instance == USART1 )
    {
        uint8_t     res;
        uint32_t    flage = (&UART1_Handler)->Instance->SR;
        if ( (__HAL_UART_GET_FLAG( &UART1_Handler, UART_FLAG_ORE ) != RESET) )
        {   /*溢出 */
            __HAL_UART_CLEAR_OREFLAG( &UART1_Handler );
        }
        if ( (__HAL_UART_GET_FLAG( &UART1_Handler, UART_FLAG_PE ) != RESET) )
        {
            __HAL_UART_CLEAR_PEFLAG( &UART1_Handler );
        }
        if ( (__HAL_UART_GET_FLAG( &UART1_Handler, UART_FLAG_FE ) != RESET) )
        {
            __HAL_UART_CLEAR_FEFLAG( &UART1_Handler );
        }
        if ( (__HAL_UART_GET_FLAG( &UART1_Handler, UART_FLAG_NE ) != RESET) )
        {
            __HAL_UART_CLEAR_NEFLAG( &UART1_Handler );
        }

        if ( (__HAL_UART_GET_FLAG( &UART1_Handler, UART_FLAG_RXNE ) != RESET) )
        {
            /*printf( "a" ); */
            res = (uint8_t) (UART1_Handler.Instance->DR & (uint16_t) 0x00FF);
            if ( (uartxRxstate & UARTX_RECV_END) == 0 )
            {
                if ( uartxRxstate == 0x00 )
                {
                    memset( (uint8_t *) uartxRxBuf, 0x00, sizeof(uartxRxBuf) );
                }
                if ( uartxRxstate < sizeof(uartxRxBuf) )
                {
                    TIM2->CNT = 0;                          /*计数器清空 */
                    HAL_TIM_Base_Start( &htim2 );
                    uartxRxBuf[uartxRxstate++] = res;       /*记录接收到的值 */
                }
                else
                {
                    uartxRxstate |= UARTX_RECV_END;         /*强制标记接收完成 */
                }
            }
        }
    }
    HAL_UART_Receive_IT( &huartx, (uint8_t *) &aRxBuffer, 1 );
}

void TIM2_IRQHandler( void )
{
    /*printf("[INFO]timeout\r\n"); */
    if ( (uartxRxstate & 0x7FFF) != 0 )
    {
        if ( uartxTxstate == 1 )
            uartxRxstate |= UARTX_RECV_END; /*指令响应 */
        else if ( uartxTxstate == 0 )
        {
            /*检查URC */
            NBAT_checkUrc( uartxRxBuf, uartxRxstate );
        }
    }
    HAL_TIM_IRQHandler( &htim2 );
    HAL_TIM_Base_Stop( &htim2 );
}



void UARTx_write( uint8_t *buf, uint16_t length )
{
    uint16_t i;
    for ( i = 0; i < length; i++ )  /*循环发送数据 */
    {
        while ( (huartx.Instance->SR & 0x40) == 0 )
            ;
        huartx.Instance->DR = buf[i];
    }
}


char* NBAT_checkCmd( char *str )
{
    char *strx = 0;
    if ( uartxRxstate & UARTX_RECV_END )
    {                                               /*接收到一次数据了 */
        uartxRxBuf[uartxRxstate & 0x7FFF]   = 0;    /*添加结束符 */
        strx                                = (char *) strstr( (const char *) uartxRxBuf, (const char *) str );
    }
    return (strx);
}


int NBAT_sendBuf( char *buf, char *ack, uint32_t waittime, uint8_t *outResponse )
{
    uint8_t     res     = 0;
    uint16_t    sendLen = 0;
    if ( strlen( buf ) > sizeof(uartxTxBuf) )
    {
        printf( "NBAT_sendCmd Len is %d\r\n", strlen( buf ) );
        return (2);
    }
    /*不为0表示有URC数据接收 */
    while ( uartxRxstate != 0 )
        ;

    /*发送标志位置位 */
    uartxTxstate = 1;

    sendLen = sprintf( (char *) uartxTxBuf, "%s", buf );
    UARTx_write( uartxTxBuf, sendLen );

    waittime *= 10 * 100;
    if ( ack && waittime )
    {
        while ( --waittime )
        {
            delay_us( 10 );
            if ( uartxRxstate & UARTX_RECV_END )
            {
                if ( NBAT_checkCmd( ack ) )
                {
                    if ( outResponse != NULL )
                    {
                        memcpy( outResponse, uartxRxBuf, uartxRxstate & 0x7FFF );
                        outResponse[uartxRxstate & 0x7FFF] = 0;
                    }
                    /*得到有效数据 */
                    uartxRxstate = 0;
                    break;
                }
            }
        }
        if ( waittime == 0 )
            res = 1;
    }
    uartxRxstate    = 0;
    uartxTxstate    = 0;
    return (res);
}


uint8_t NBAT_sendCmd( char *cmd, char *ack, uint32_t waittime, uint8_t *outResponse )
{
    uint8_t     res     = 0;
    uint16_t    sendLen = 0;
    if ( strlen( cmd ) > sizeof(uartxTxBuf) )
    {
        printf( "NBAT_sendCmd Len is %d\r\n", strlen( cmd ) );
        return (2);
    }
    /*不为0表示有URC数据接收 */
    while ( uartxRxstate != 0 )
        ;
    uartxTxstate = 1;                                           /*发送标志位置位 */

    sendLen = sprintf( (char *) uartxTxBuf, "%s", cmd );
    UARTx_write( uartxTxBuf, sendLen );                         /*发送命令 */
    UARTx_write( AT_LINE_END, strlen( AT_LINE_END ) - 1 );      /*发送结束符号 */

    waittime *= 10 * 100;
    if ( ack && waittime )                                      /*需要等待应答 */
    {
        while ( --waittime )                                    /*等待倒计时 */
        {
            delay_us( 10 );
            if ( uartxRxstate & UARTX_RECV_END )                /*接收到期待的应答结果 */
            {
                if ( NBAT_checkCmd( ack ) )
                {
                    if ( outResponse != NULL )
                    {
                        memcpy( outResponse, uartxRxBuf, uartxRxstate & 0x7FFF );
                        outResponse[uartxRxstate & 0x7FFF] = 0;
                    }
                    uartxRxstate = 0;
                    /*得到有效数据 */
                    break;
                }
            }
        }
        if ( waittime == 0 )
            res = 1;
    }
    uartxRxstate    = 0;
    uartxTxstate    = 0;
    return (res);
}


uint8_t NBAT_checkUrc( uint8_t *outResponse, uint32_t len )
{
    uint8_t idx;
    uint8_t *strPtr     = outResponse;
    uint8_t strLen      = 0;
    char    * strStart  = NULL;
    char    * strEnd    = NULL;
    /*printf( "NBAT_checkUrc:" ); */
    for ( idx = 0; idx < gUrcTableSize; idx++ )
    {
        strStart = strstr( (char *) strPtr, gUrcTable[idx].cmd_prefix );
        if ( strStart != 0 )
        {
            strLen  = strlen( gUrcTable[idx].cmd_prefix );
            strEnd  = strstr( (char *) strPtr + strLen, gUrcTable[idx].cmd_suffix );
            strLen  = strEnd - strStart + strlen( gUrcTable[idx].cmd_suffix );
            if ( strEnd != 0 )
                gUrcTable[idx].func( (const char *) strPtr, strLen );
            strPtr += strLen;
        }
    }
    uartxRxstate = 0;   /*检查完URC之后清零 */
    return (1);
}


uint8_t NBAT_recvData( char *ack, uint16_t waittime, uint8_t *outResponse )
{
    uint8_t res = 0;
    if ( (uartxRxstate & UARTX_RECV_END) == 0 )
        return (2);
    if ( ack && waittime )                              /*需要等待应答 */
    {
        /*等待倒计时 */
        do
        {
            delay_ms( 10 );
            if ( uartxRxstate & UARTX_RECV_END )        /*接收到期待的应答结果 */
            {
                if ( NBAT_checkCmd( ack ) )
                {
                    memcpy( outResponse, uartxRxBuf, uartxRxstate & 0x7FFF );
                    outResponse[uartxRxstate & 0x7FFF]  = 0;
                    uartxRxstate                        = 0;
                    break;                              /*得到有效数据 */
                }
            }
        }
        while ( --waittime );
        if ( waittime == 0 )
            res = 1;
    }
    return (res);
}

int32_t at_deinit( void )
{
    return (0);
}


int32_t at_cmd( int8_t *cmd, int32_t len, const char *suffix, char *resp_buf, int* resp_len )
{
    uint32_t    recvLen = 0;
    int         result;
    result = NBAT_sendCmd( (char *) cmd, (char *) suffix, 100, (uint8_t *) resp_buf );
    return (result);
}


int32_t at_buf( int8_t *buf, int32_t len, const char *suffix, char *resp_buf, int* resp_len )
{
    uint32_t    recvLen = 0;
    int         result;
    result = NBAT_sendBuf( (char *) buf, (char *) suffix, 100, (uint8_t *) resp_buf );
    return (result);
}


int32_t at_set_urc_table( const struct at_urc *urc_table, uint32_t table_sz )
{
    uint8_t idx;

    if ( table_sz > 5 )
        return (-1);
    for ( idx = 0; idx < table_sz; idx++ )
    {
        if ( urc_table[idx].cmd_prefix == NULL || urc_table[idx].cmd_suffix == NULL )
        {
            printf( "[ERROR]at_set_urc_table fail\r\n" );
            return (-2);
        }
    }
    gUrcTable       = urc_table;
    gUrcTableSize   = table_sz;
    return (0);
}


at_task at =
{
    .deinit     = at_deinit,
    .cmd        = at_cmd,
    .sendBuf    = at_buf,
};

