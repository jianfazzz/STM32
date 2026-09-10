#include "main.h"
#include "esp32.h"



#if (ESP32_UART1)
    #define ESP32_BUF         U1Buffer
    #define ESP32_CNT         UART1_Rx_cnt
    #define ESP32_BUFF_SIZE   USART_REC_LEN
    #define ESP32_SEND(data, len)  USART1_send((unsigned char *)data, len)
#elif (ESP32_UART2)
    #define ESP32_BUF         U3Buffer
    #define ESP32_CNT         UART3_Rx_cnt
    #define ESP32_BUFF_SIZE   USART_REC_LEN
    #define ESP32_SEND(data, len)  USART3_send((unsigned char *)data, len)
#else
    #error "Please define BC26_UART as USART1 or USART2!"
		#error "Please define BC26_UART as USART1 or USART2!"
#endif
		
char g_extracted_ip[64] = {0}; // 存储提取的IP
volatile uint8_t g_ip_valid = 0;       // 结果有效标志

void ESP32_Get_URL_DirectMode(void) 
{
    const char *pattern = "\"video\":{\"str\":\"mjpg\",\"url\":\"";
    const char *start_ptr, *end_ptr;

    // 1. 重置状态
//    memset((void*)g_extracted_ip, 0, sizeof(g_extracted_ip));
    g_ip_valid = 0;

    // 2. 查找模式串
    start_ptr = strstr((const char*)ESP32_BUF, pattern);
    if (start_ptr == NULL) return;

    // 3. 定位URL起始位置
    start_ptr += strlen(pattern);

    // 4. 查找URL结束位置
    end_ptr = strchr(start_ptr, '"');
    if (end_ptr == NULL) return;

    // 5. 提取URL到全局数组
    size_t url_len = end_ptr - start_ptr;
    if (url_len >= sizeof(g_extracted_ip) - 1) return;

    strncpy((char*)g_extracted_ip, start_ptr, url_len);
    g_extracted_ip[url_len] = '\0'; // 确保终止符
    g_ip_valid = 1;                // 标记结果有效
		Extract_IP_For_LCD();
}

/**
 * @brief 清空 BC26_BUF 缓冲区
 */
void ESP32_Clear_BUF(void)
{
    memset(ESP32_BUF, 0, sizeof(ESP32_BUF)); // 全部清零
		ESP32_CNT=0; 
}


volatile char g_display_ip[16] = {0};    // ?????IP(?"192.168.0.163")
uint8_t G_display_ip[16] = {0};
uint16_t num1 = 0,num2 = 0,num3 = 0,num4 = 0;
char gg_display_ip[16] = {1,9,2,1,6,8,0,1,6,3};


// ??:?? num3?num4 ???
uint8_t len_num1 = 0;
uint8_t len_num2 = 0;
uint8_t len_num3 = 0;
uint8_t len_num4 = 0;

void Extract_IP_For_LCD(void) {
    u8 i;
    const char *ip_start = g_extracted_ip + 7;  // ?? "http://"

    // ?? IP ? g_display_ip
    size_t ip_len = strlen(ip_start);
    if (ip_len >= sizeof(g_display_ip))
        ip_len = sizeof(g_display_ip) - 1;

    strncpy((char*)g_display_ip, ip_start, ip_len);
    g_display_ip[ip_len] = '\0';  // ??????

    // ?? IP
    num1 = num2 = num3 = num4 = 0;
    if (sscanf((const char*)g_display_ip, "%hu.%hu.%hu.%hu", &num1, &num2, &num3, &num4) != 4) {
        g_ip_valid = 0;  // ????
        return;
    }
    g_ip_valid = 1;  // IP ??

    // ?? num3 / num4 ???
    char tmp[8];
		sprintf(tmp, "%d", num1);
    len_num1 = strlen(tmp);

    sprintf(tmp, "%d", num2);
    len_num2 = strlen(tmp);
		
    sprintf(tmp, "%d", num3);
    len_num3 = strlen(tmp);

    sprintf(tmp, "%d", num4);
    len_num4 = strlen(tmp);

//   	LCD_ShowChinese(0,112,"初始化完成",BLUE,WHITE,16,0);	//测试显示中文：日
		HAL_Delay(10);
}


