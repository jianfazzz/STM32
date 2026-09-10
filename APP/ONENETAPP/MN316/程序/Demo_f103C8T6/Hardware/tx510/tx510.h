#ifndef __TX510_H
#define __TX510_H

#include "main.h"
#include <stdint.h>
#include <stdbool.h>

#define TX510_BUF         			U2Buffer
#define TX510_CNT        			  UART2_Rx_cnt
#define TX510_BUFF_SIZE  			  USART_REC_LEN
#define TX510_SEND(data, len)   USART2_send((unsigned char *)data, len)

/* 命令ID */
#define TX510_CMD_IDENTIFY      0x12
#define TX510_CMD_REGISTER      0x13
#define TX510_CMD_DELETE_USER   0x20
#define TX510_CMD_DELETE_ALL    0x21

/* 响应ID */
#define TX510_REPLY_ID          0x00

/* 结果码 */
#define TX510_RES_SUCCESS       0x00
#define TX510_RES_NO_FACE       0x01
#define TX510_RES_ANGLE_BAD     0x03
#define TX510_RES_LIVENESS_2D   0x06
#define TX510_RES_LIVENESS_3D   0x07
#define TX510_RES_MATCH_FAIL    0x08
#define TX510_RES_DUPLICATE     0x09
#define TX510_RES_SAVE_FAIL     0x0A

/* 驱动返回值 */
#define TX510_RET_OK            0
#define TX510_RET_TIMEOUT       -1
#define TX510_RET_CHECKSUM_ERR  -2
#define TX510_RET_INVALID_FRAME -3
#define TX510_RET_BUSY          -4

/* 函数声明 */
int  tx510_init(void);                              // 初始化（配置串口，可忽略自动识别）
int  tx510_identify(uint16_t *user_id);            // 识别，成功返回user_id
int  tx510_register(uint16_t *user_id);            // 注册，成功返回新user_id
int  tx510_delete_user(uint16_t user_id);          // 删除指定用户
int  tx510_delete_all(void);                       // 删除所有用户

/* 调试打印开关（可选） */
#define TX510_DEBUG_PRINT  0
#if TX510_DEBUG_PRINT
    #define TX510_DBG(fmt, ...)  printf("[TX510] " fmt, ##__VA_ARGS__)
#else
    #define TX510_DBG(...)
#endif

#endif /* __TX510_H */


