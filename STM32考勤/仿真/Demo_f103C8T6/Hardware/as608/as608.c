#include "main.h"	
#include "as608.h"

uint16_t user_id = 0;
uint8_t AS608_RECEICE_BUFFER[24];
//uint8_t daka = 0;
uint16_t current_fingerprint_id = 0;  // ← 添加：记录当前识别的指纹ID
//FINGERPRINT通信协议定义
uint8_t AS608_Pack_Head[6] = {0xEF,0x01,0xFF,0xFF,0xFF,0xFF};
uint8_t AS608_Get_Img[6] = {0x01,0x00,0x03,0x01,0x00,0x05};
uint8_t FP_Search[11]= {0x01,0x00,0x08,0x04,0x01,0x00,0x00,0x03,0xA1,0x00,0xB2};
uint8_t FP_Img_To_Buffer1[7]= {0x01,0x00,0x04,0x02,0x01,0x00,0x08};
uint8_t FP_Img_To_Buffer2[7]= {0x01,0x00,0x04,0x02,0x02,0x00,0x09};
uint8_t FP_Reg_Model[6]= {0x01,0x00,0x03,0x05,0x00,0x09};
uint8_t FP_Delet_All_Model[6]= {0x01,0x00,0x03,0x0D,0x00,0x11};
uint8_t FP_Save_Finger[9]= {0x01,0x00,0x06,0x06,0x01,0x00,0x0B,0x00,0x19};
uint8_t FP_Delete_Model[10]= {0x01,0x00,0x07,0x0C,0x00,0x00,0x00,0x01,0x00,0x00};

// ====================== 指纹管理 ======================
#define MAX_FINGERPRINTS    4

typedef struct {
    uint16_t id;
    uint8_t  enrolled;
} Fingerprint_Info;

Fingerprint_Info fingerprint_list[MAX_FINGERPRINTS] = {
    {1, 0},
    {2, 0},
    {3, 0},
    {4, 0}
};

uint8_t fingerprint_count = 0;

// ====================== GPIO初始化 ======================
void GPIO_Sta_Init(void)
{   
    GPIO_InitTypeDef GPIO_InitStruct;
    AS608_GPIO_CLK_ENABLE();
    GPIO_InitStruct.Pin = AS608_GPIO_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLDOWN;
    HAL_GPIO_Init(AS608_GPIO_PORT, &GPIO_InitStruct);
}

// ====================== 串口接收 ======================
uint8_t uart_recv(uint8_t *bufs, unsigned short timeout)
{
    uint8_t i;
    unsigned short RX_TimeOut = timeout;
    
    do
    {
        delay_ms(1);
        if(RX_TimeOut > 0)
        {
            if(--RX_TimeOut == 0)
            {
                uint8_t ret = AS608_CNT;
                if(AS608_CNT > 0)
                {
                    delay_ms(1);
                    for(i=0; i<AS608_CNT; i++)
                    {
                        *bufs = AS608_BUF[i];
                        bufs++;
                    }
                }
                AS608_CNT = 0;
                return ret;
            }
        }
    }
    while(1);
}

uint8_t AS608_Receive_Data(void)
{
    memset(AS608_RECEICE_BUFFER, 0, 24);
    return uart_recv(AS608_RECEICE_BUFFER, 500);
}

// ====================== 发送命令 ======================
void AS608_Cmd_Send_Pack_Head(void)
{
    AS608_SEND(AS608_Pack_Head, 6);
}

uint8_t AS608_Cmd_Get_Img(void)
{
    AS608_Cmd_Send_Pack_Head();
    AS608_SEND(AS608_Get_Img, 6);
    if(AS608_Receive_Data() > 0)
        return AS608_RECEICE_BUFFER[9];
    return 0xFE;
}

uint8_t FINGERPRINT_Cmd_Img_To_Buffer1(void)
{
    AS608_Cmd_Send_Pack_Head();
    AS608_SEND(FP_Img_To_Buffer1, 7);
    if(AS608_Receive_Data() > 0)
        return AS608_RECEICE_BUFFER[9];
    return 0xFE;
}

uint8_t FINGERPRINT_Cmd_Img_To_Buffer2(void)
{
    AS608_Cmd_Send_Pack_Head();
    AS608_SEND(FP_Img_To_Buffer2, 7);
    if(AS608_Receive_Data() > 0)
        return AS608_RECEICE_BUFFER[9];
    return 0xFE;
}

uint8_t FINGERPRINT_Cmd_Reg_Model(void)
{
    AS608_Cmd_Send_Pack_Head();
    AS608_SEND(FP_Reg_Model, 6);
    if(AS608_Receive_Data() > 0)
        return AS608_RECEICE_BUFFER[9];
    return 0xFE;
}

uint8_t FINGERPRINT_Cmd_Delete_All_Model(void)
{
    AS608_Cmd_Send_Pack_Head();
    AS608_SEND(FP_Delet_All_Model, 6);
    if(AS608_Receive_Data() > 0)
        return AS608_RECEICE_BUFFER[9];
    return 0xFE;
}

void FINGERPRINT_Cmd_Delete_Model(unsigned short uiID_temp)
{
    unsigned short uiSum_temp = 0;
    uint8_t i;

    FP_Delete_Model[4] = (uiID_temp & 0xFF00) >> 8;
    FP_Delete_Model[5] = (uiID_temp & 0x00FF);

    for(i=0; i<8; i++)
        uiSum_temp += FP_Delete_Model[i];

    FP_Delete_Model[8] = (uiSum_temp & 0xFF00) >> 8;
    FP_Delete_Model[9] = uiSum_temp & 0xFF;

    AS608_Cmd_Send_Pack_Head();
    AS608_SEND(FP_Delete_Model, 10);
}

unsigned short FINGERPRINT_Cmd_Search_Finger(void)
{
    AS608_Cmd_Send_Pack_Head();
    AS608_SEND(FP_Search, 11);
    if(AS608_Receive_Data() > 0 && AS608_RECEICE_BUFFER[9] == 0)
    {
        return (AS608_RECEICE_BUFFER[10] * 256 + AS608_RECEICE_BUFFER[11]);
    }
    return 0xFFFE;
}

uint8_t FINGERPRINT_Cmd_Save_Finger(unsigned short storeID)
{
    unsigned short temp = 0;
    uint8_t i;

    FP_Save_Finger[5] = (storeID & 0xFF00) >> 8;
    FP_Save_Finger[6] = storeID & 0x00FF;

    for(i=0; i<7; i++)
        temp += FP_Save_Finger[i];

    FP_Save_Finger[7] = (temp & 0xFF00) >> 8;
    FP_Save_Finger[8] = temp & 0xFF;

    AS608_Cmd_Send_Pack_Head();
    AS608_SEND(FP_Save_Finger, 9);
    if(AS608_Receive_Data() > 0)
        return AS608_RECEICE_BUFFER[9];
    return 0xFE;
}

// ====================== 核心功能 ======================

/**
 * @brief  查找指纹
 * @retval 指纹ID (1-999) 或 0xFFFE(未找到)
 */
unsigned short AS608_Find_Fingerprint(void)
{
    if(AS608_Cmd_Get_Img() == 0)
    {
        delay_ms(100);
        if(FINGERPRINT_Cmd_Img_To_Buffer1() == 0)
        {
            return FINGERPRINT_Cmd_Search_Finger();
        }
    }
    return 0xFFFE;
}

/**
 * @brief  添加指纹
 * @param  ID: 要保存的指纹ID (1-999)
 * @retval 0:成功, 其他:失败
 */
unsigned short AS608_Add_Fingerprint(unsigned short ID)
{
    if(AS608_Cmd_Get_Img() == 0)
    {
        delay_ms(100);
        if(FINGERPRINT_Cmd_Img_To_Buffer1() == 0)
        {
            if(AS608_Cmd_Get_Img() == 0)
            {
                delay_ms(100);
                if(FINGERPRINT_Cmd_Img_To_Buffer2() == 0)
                {
                    if(FINGERPRINT_Cmd_Reg_Model() == 0)
                    {
                        return FINGERPRINT_Cmd_Save_Finger(ID);
                    }
                }
            }
        }
    }
    return 0xFFFE;
}

// ====================== 获取下一个可用ID ======================
uint8_t GetNextAvailableID(void)
{
    for(uint8_t i = 0; i < MAX_FINGERPRINTS; i++)
    {
        if(fingerprint_list[i].enrolled == 0)
            return fingerprint_list[i].id;
    }
    return 0xFF;
}

// ====================== 主控制函数 ======================

void finger_ctrl(void)
{
    u8 ret, i;
    unsigned short fingerprint_id;
	
    
    if(PS_Sta == 1)
    {
        // ====== 删除模式 ======
        if(RegFingerprint == 2)
        {
            fingerprint_id = AS608_Find_Fingerprint();
            
            if(fingerprint_id != 0xFFFE && fingerprint_id <= MAX_FINGERPRINTS)
            {
                if(fingerprint_list[fingerprint_id - 1].enrolled == 1)
                {
                    FINGERPRINT_Cmd_Delete_Model(fingerprint_id);
                    fingerprint_list[fingerprint_id - 1].enrolled = 0;
                    fingerprint_count--;
                    
                    LCD_ShowChinese(0,48,"删除成功",LIGHTBLUE,BLACK,16,0);
                    
                }
                else
                {
                     LCD_ShowChinese(0,48,"未录入",LIGHTBLUE,BLACK,16,0);
                    
                }
            }
            else
            {
                LCD_ShowChinese(0,48,"未录入",LIGHTBLUE,BLACK,16,0);
                
            }
            
            delay_ms(800);
            LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
            shanchu = 0;
            RegFingerprint = 0;
        }
        
        // ====== 录入模式 ======
        else if(RegFingerprint == 1)
        {
            uint8_t next_id = GetNextAvailableID();
            
            if(next_id == 0xFF)
            {
                LCD_ShowChinese(0,48,"未录入",LIGHTBLUE,BLACK,16,0);
                delay_ms(800);
                 LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
                luru = 0;
                RegFingerprint = 0;
            }
            else
            {
          ret = AS608_Add_Fingerprint(next_id);
                
                if(ret == 0)
                {
                    fingerprint_list[next_id - 1].enrolled = 1;
                    fingerprint_count++;
                    
                    LCD_ShowChinese(0,48,"录入成功",LIGHTBLUE,BLACK,16,0);
                   
                    
                    if(fingerprint_count >= MAX_FINGERPRINTS)
                    {
//                        LCD_ShowChinese(0,48,"未录入",LIGHTBLUE,BLACK,16,0);
                        delay_ms(500);
                        luru = 0;
                        RegFingerprint = 0;
                    }
                }
                else
                {
                    LCD_ShowChinese(0,48,"未录入",LIGHTBLUE,BLACK,16,0);
                    
                }
                
                delay_ms(800);
                 LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
            }
        }
        
        // ====== 识别模式 ======
        else if(RegFingerprint == 0 && setn == 0)
        {
            fingerprint_id = AS608_Find_Fingerprint();
            
            if(fingerprint_id != 0xFFFE && fingerprint_id <= MAX_FINGERPRINTS)
            {
                if(fingerprint_list[fingerprint_id - 1].enrolled == 1)
                {
									current_fingerprint_id = fingerprint_id;  // ← 保存
                    if(mode == 1)
                    {
                       daka=1;
                         LCD_ShowChinese(32,56,"打卡成功",LIGHTBLUE,BLACK,16,0);
//												OLED_ShowNum(0, 6, fingerprint_id, 1, 2);
//								Serial_Printf("$鎵撳崱鎴愬姛#\r\n");
//							sprintf(buf, "$%2d ,打卡成功#\r\n",fingerprint_id+1);		
                       JQ8900PlayTrackNum(0x01);
                        
                        // 根据序号执行操作
                        switch(fingerprint_id)
                        {
                            case 1:
                       LCD_ShowChinese(0,56,"张三",LIGHTBLUE,BLACK,16,0);
														Serial_Printf("$寮犱笁鎵撳崱鎴愬姛#\r\n");
                        break;
                    case 2:
                       LCD_ShowChinese(0,56,"李四",LIGHTBLUE,BLACK,16,0);
														Serial_Printf("$鏉庡洓鎵撳崱鎴愬姛#\r\n");
                        break;
                    case 3:
                       LCD_ShowChinese(0,56,"王五",LIGHTBLUE,BLACK,16,0);
														Serial_Printf("$鐜嬩簲鎵撳崱鎴愬姛#\r\n");
                        break;
                    case 4:
                       LCD_ShowChinese(0,56,"赵六",LIGHTBLUE,BLACK,16,0);
														Serial_Printf("$璧靛叚鎵撳崱鎴愬姛#\r\n");
                        break;
                        }
                    }
                    else if(mode == 0)
                    {
                        daka=1;
                        LCD_ShowChinese(32,56,"打卡失败",LIGHTBLUE,BLACK,16,0);
//											Serial_Printf("$鎵撳崱瓒呮椂#\r\n");
//							sprintf(buf, "$%2d ,打卡超时#\r\n",fingerprint_id+1);	
											 JQ8900PlayTrackNum(0x02);
											                        // 根据序号执行操作
                        switch(fingerprint_id)
                        {
                             case 1:
                       LCD_ShowChinese(0,56,"张三",LIGHTBLUE,BLACK,16,0);
														 	Serial_Printf("$寮犱笁鎵撳崱澶辫触#\r\n");
                        break;
                    case 2:
                       LCD_ShowChinese(0,56,"李四",LIGHTBLUE,BLACK,16,0);
															Serial_Printf("$鏉庡洓鎵撳崱澶辫触#\r\n");
                        break;
                    case 3:
                       LCD_ShowChinese(0,56,"王五",LIGHTBLUE,BLACK,16,0);
															Serial_Printf("$鐜嬩簲鎵撳崱澶辫触#\r\n");
                        break;
                    case 4:
                       LCD_ShowChinese(0,56,"赵六",LIGHTBLUE,BLACK,16,0);
															Serial_Printf("$璧靛叚鎵撳崱澶辫触#\r\n");
                        break;
                        }
                        
                    }
                }
                else
                {
                     LCD_ShowChinese(32,56,"未录入",LIGHTBLUE,BLACK,16,0);
                    
                }
            }
            else
            {
                LCD_ShowChinese(32,56,"未录入",LIGHTBLUE,BLACK,16,0);
               
            }
            
            delay_ms(800);
             LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
        }
				 
    }

}