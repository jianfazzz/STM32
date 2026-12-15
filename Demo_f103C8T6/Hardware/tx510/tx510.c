#include "main.h"	
#include "tx510.h"
#include <string.h>

/* 超时时间（毫秒） */
#define TX510_TIMEOUT_MS    2000

/* 计算校验和：累加和（取低8位），从 data_start 开始，长度 len */
static uint8_t tx510_checksum(const uint8_t *data, uint8_t len)
{
    uint8_t sum = 0;
    for (uint8_t i = 0; i < len; i++) {
        sum += data[i];
    }
    return sum;
}


/* 构建发送帧（不含SyncWord，返回帧长度） */
static uint16_t tx510_build_frame(uint8_t msg_id, const uint8_t *data, uint16_t data_len,
                                  uint8_t *out_frame, uint16_t max_len)
{
    if (!out_frame || max_len < (1 + 4 + data_len + 1))
        return 0;

    uint16_t idx = 0;
    out_frame[idx++] = msg_id;                     // MsgID

    // Size (小端序)
    out_frame[idx++] = (uint8_t)(data_len & 0xFF);
    out_frame[idx++] = (uint8_t)((data_len >> 8) & 0xFF);
    out_frame[idx++] = (uint8_t)((data_len >> 16) & 0xFF);
    out_frame[idx++] = (uint8_t)((data_len >> 24) & 0xFF);

    // Data
    if (data && data_len) {
        memcpy(&out_frame[idx], data, data_len);
        idx += data_len;
    }

    // Checksum（对 out_frame 中所有字节累加）
    uint8_t chk = tx510_checksum(out_frame, idx);
    out_frame[idx++] = chk;

    return idx;   // 返回整个帧（不含SyncWord）的长度
}

/* 发送完整命令（含SyncWord） */
static int tx510_send_cmd(uint8_t msg_id, const uint8_t *data, uint16_t data_len)
{
    uint8_t frame_body[256];     // 最大支持数据段 250 字节
    uint16_t body_len = tx510_build_frame(msg_id, data, data_len, frame_body, sizeof(frame_body));
    if (body_len == 0)
        return TX510_RET_INVALID_FRAME;

    // 组装完整帧：SyncWord(2B) + frame_body
    uint8_t full_frame[258];
    full_frame[0] = 0xEF;
    full_frame[1] = 0xAA;
    memcpy(&full_frame[2], frame_body, body_len);

    // 发送
    TX510_SEND(full_frame, body_len + 2);
    return TX510_RET_OK;
}
/* 公共结果转换：将协议结果码转换为驱动统一错误码 */
static int tx510_convert_result(uint8_t result, uint16_t *user_id)
{
    switch (result) {
        case TX510_RES_SUCCESS:
            return TX510_RET_OK;
        case TX510_RES_NO_FACE:
            return -5;
        case TX510_RES_ANGLE_BAD:
            return -6;
        case TX510_RES_LIVENESS_2D:
            return -7;
        case TX510_RES_LIVENESS_3D:
            return -8;
        case TX510_RES_MATCH_FAIL:
            return -9;
        case TX510_RES_DUPLICATE:
            return -10;
        case TX510_RES_SAVE_FAIL:
            return -11;
        default:
            return -12;
    }
}
/* 等待并解析响应（同步阻塞） */
static int tx510_wait_response(uint8_t expected_msg_id, uint16_t *out_user_id,
                               uint8_t *out_result, uint32_t timeout_ms)
{
    uint32_t start_tick = HAL_GetTick();
    uint8_t buffer[TX510_BUFF_SIZE];
    uint16_t total_len = 0;

    while ((HAL_GetTick() - start_tick) < timeout_ms) {
        /* 拷贝当前接收数据（临界区保护） */
        __disable_irq();
        total_len = (TX510_CNT < sizeof(buffer)) ? TX510_CNT : sizeof(buffer);
        memcpy(buffer, TX510_BUF, total_len);
        __enable_irq();

        /* 在拷贝的数据中查找同步头 */
        for (uint16_t i = 0; i < total_len - 1; i++) {
            if (buffer[i] == 0xEF && buffer[i+1] == 0xAA) {
                /* 最小帧长：SyncWord(2) + ReplyID(1) + Size(4) + Data(至少2) + Checksum(1) = 10 */
                if (total_len - i < 10) continue;

                uint8_t *p = &buffer[i+2];
                uint8_t reply_id = p[0];
                if (reply_id != 0x00) continue;

                /* 读取数据区长度（大端，4字节） */
                uint32_t data_size = ((uint32_t)p[1] << 24) | ((uint32_t)p[2] << 16) |
                                     ((uint32_t)p[3] << 8)  | p[4];
                uint32_t frame_len = 2 + 1 + 4 + data_size + 1;
                if (total_len - i < frame_len) continue;

                if (data_size < 2) continue;

                /* 计算校验和（累加：Reply_MsgId + Size + Data） */
                uint8_t calc_sum = 0;
                for (uint8_t j = 0; j < (1 + 4 + data_size); j++) {
                    calc_sum += p[j];
                }
                uint8_t recv_sum = p[1 + 4 + data_size];
                if (calc_sum != recv_sum) continue;    // 校验失败，丢弃

                /* 可选：检查 MsgID 是否匹配 */
                uint8_t orig_msg = p[1 + 4];           // Data 第一个字节
                if (orig_msg != expected_msg_id) continue;

                /* 提取 Result 和 User_id */
                uint8_t result = p[1 + 4 + 1];         // Data 第二个字节
                if (out_result) *out_result = result;

                if (out_user_id) *out_user_id = 0;
                if (result == 0x00 && data_size >= 3) {
                    /* User_id 为大端（示例中为 00 00） */
                    uint16_t uid = ((uint16_t)p[1 + 4 + 2] << 8) | p[1 + 4 + 3];
                    if (out_user_id) *out_user_id = uid;
                }

                /* 清空接收缓冲区 */
								
                __disable_irq();
                TX510_CNT = 0;
                memset(TX510_BUF, 0, TX510_BUFF_SIZE);
                __enable_irq();

                /* 根据 result 返回 */
                if (result == 0x00) {
                    return TX510_RET_OK;
                } 
            }
        }
        HAL_Delay(10);
    }

    /* 超时，清空缓冲区并返回超时错误 */
    __disable_irq();
    TX510_CNT = 0;
    memset(TX510_BUF, 0, TX510_BUFF_SIZE);
    __enable_irq();
    return TX510_RET_TIMEOUT;
}
/* 公共发送+等待函数 */
static int tx510_do_command(uint8_t cmd_id, const uint8_t *data, uint16_t data_len,
                            uint16_t *out_user_id, uint8_t *out_result)
{
    __disable_irq();
    TX510_CNT = 0;
    memset(TX510_BUF, 0, TX510_BUFF_SIZE);
    __enable_irq();

    int ret = tx510_send_cmd(cmd_id, data, data_len);
    if (ret != TX510_RET_OK)
        return ret;

    return tx510_wait_response(cmd_id, out_user_id, out_result, TX510_TIMEOUT_MS);
}



/* ==================== 对外接口 ==================== */

int tx510_init(void)
{

    // 等待模块稳定（上电复位时间）
    HAL_Delay(1000);

    // 清空接收缓冲区（原子操作，暂时关闭中断避免冲突）
    __disable_irq();
    TX510_CNT = 0;
    memset(TX510_BUF, 0, TX510_BUFF_SIZE);
    __enable_irq();

    // 等待并丢弃所有已发送的数据（尤其是自动识别帧）
    uint32_t start = HAL_GetTick();
    while ((HAL_GetTick() - start) < 500) {
        __disable_irq();
        uint16_t cnt = TX510_CNT;
        __enable_irq();
        if (cnt > 0) {
            // 有新数据，重置等待计时
            start = HAL_GetTick();
            __disable_irq();
            TX510_CNT = 0;
            memset(TX510_BUF, 0, TX510_BUFF_SIZE);
            __enable_irq();
        }
        HAL_Delay(20);
    }

    // 再次确认缓冲区为空
    __disable_irq();
    TX510_CNT = 0;
    __enable_irq();

    return TX510_RET_OK;
}
int tx510_identify(uint16_t *user_id)
{
    uint8_t result;
    int ret = tx510_do_command(TX510_CMD_IDENTIFY, NULL, 0, user_id, &result);
    if (ret == TX510_RET_OK) {
        return tx510_convert_result(result, user_id);
    }
    return ret;
}

int tx510_register(uint16_t *user_id)
{
    uint8_t result;
    int ret = tx510_do_command(TX510_CMD_REGISTER, NULL, 0, user_id, &result);
    if (ret == TX510_RET_OK) {
        return tx510_convert_result(result, user_id);
    }
    return ret;
}

int tx510_delete_user(uint16_t user_id)
{
    uint8_t data[2] = { (uint8_t)(user_id & 0xFF), (uint8_t)((user_id >> 8) & 0xFF) };
    uint8_t result;
    int ret = tx510_do_command(TX510_CMD_DELETE_USER, data, 2, NULL, &result);
    if (ret == TX510_RET_OK) {
        return (result == TX510_RES_SUCCESS) ? TX510_RET_OK : -1;
    }
    return ret;
}

int tx510_delete_all(void)
{
    uint8_t result;
    int ret = tx510_do_command(TX510_CMD_DELETE_ALL, NULL, 0, NULL, &result);
    if (ret == TX510_RET_OK) {
        return (result == TX510_RES_SUCCESS) ? TX510_RET_OK : -1;
    }
    return ret;
}

//void test_tx510(void)
//{
//    uint16_t user_id;
//    int ret;

//    // 1. 初始化驱动
//    tx510_init();

//    // 2. 识别
//    ret = tx510_identify(&user_id);
//    if (ret == TX510_RET_OK) {
//        printf("识别成功，用户ID: %d\n", user_id);
//    } else {
//        printf("识别失败，错误码: %d\n", ret);
//    }

//    // 3. 注册（需要人脸对准摄像头）
//    ret = tx510_register(&user_id);
//    if (ret == TX510_RET_OK) {
//        printf("注册成功，新用户ID: %d\n", user_id);
//    } else {
//        printf("注册失败，错误码: %d\n", ret);
//    }

//    // 4. 删除指定用户（例如ID=1）
//    ret = tx510_delete_user(1);
//    if (ret == TX510_RET_OK)
//        printf("删除成功\n");
//    else
//        printf("删除失败\n");

//    // 5. 删除全部
//    ret = tx510_delete_all();
//    if (ret == TX510_RET_OK)
//        printf("全部删除成功\n");
//    else
//        printf("全部删除失败\n");
//		
//}

