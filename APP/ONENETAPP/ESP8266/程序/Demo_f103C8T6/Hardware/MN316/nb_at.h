#ifndef __NB_AT_H__
#define __NB_AT_H__
#define  AT_DATA_LEN    1024
#define  AT_OK          0
#define  AT_FAILED      0

#include "main.h"
#include "sys.h"

#define DelayMs( ms ) DELAY_ms( ms )

struct at_urc
{
    const char  *cmd_prefix;
    const char  *cmd_suffix;
    void        (*func)( const char *data, unsigned long size );
};
typedef struct at_urc *at_urc_t;

typedef struct __config {
    char        * name;
    uint32_t    usart_port;
    uint32_t    buardrate;
    uint32_t    user_buf_len;
    char        * cmd_begin;
    char        * line_end;
    uint32_t    mux_mode;
    uint32_t    timeout; /*command respond timeout */
}at_config;

/*at_cmd */
typedef struct at_task {
    void (*step_callback)();
    int32_t (*init)( at_config *config );
    int32_t (*cmd)( int8_t * cmd, int32_t len, const char * suffix, char * resp_buf, int* resp_len );
    int32_t (*sendBuf)( int8_t * buf, int32_t len, const char * suffix, char * resp_buf, int* resp_len );
    int32_t (*deinit)( void );
    
} at_task;

int32_t at_set_urc_table( const struct at_urc *urc_table, uint32_t table_sz );


#endif
