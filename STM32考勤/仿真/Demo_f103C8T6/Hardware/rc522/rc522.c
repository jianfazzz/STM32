#include "main.h"
#include "RC522.h"
#include <string.h>

// ====================== 卡片管理（张三李四王五赵六） ======================

Card_Info card_list[MAX_CARDS] = {
    {1, 0, {0}},
    {2, 0, {0}},
    {3, 0, {0}},
    {4, 0, {0}}
};
uint8_t daka = 0;  // 添加这行
uint8_t card_count = 0;
uint16_t current_RC522_id = 0;

// ====================== 全局变量 ======================
uint8_t IC_UID[4];
uint8_t IC_Type[2];
uint8_t card_1[4]={0xC3,0xB2,0x37,0xC5};
uint8_t card_2[4]={0xA3,0x09,0x3C,0xFB};
uint8_t ID_num=0;
uint8_t Card_KEY[6]={0xff,0xff,0xff,0xff,0xff,0xff};
uint8_t Card_Data[16];
uint8_t Write_Card_Data[16]={0};

// ====================== 卡片管理函数 ======================

/**
 * @brief  获取下一个可用卡ID (1-4)
 * @retval 1-4 或 0xFF(已满)
 */
uint8_t GetNextAvailableCardID(void)
{
    for(uint8_t i = 0; i < MAX_CARDS; i++)
    {
        if(card_list[i].enrolled == 0)
            return card_list[i].id;
    }
    return 0xFF;
}

/**
 * @brief  根据卡数据查找卡ID
 * @param  card_data: 卡数据指针
 * @retval 卡ID (1-4) 或 0xFF(未找到)
 */
uint8_t FindCardIDByData(uint8_t *card_data)
{
    for(uint8_t i = 0; i < MAX_CARDS; i++)
    {
        if(card_list[i].enrolled == 1)
        {
            if(memcmp(card_list[i].card_data, card_data, 16) == 0)
            {
                return card_list[i].id;
            }
        }
    }
    return 0xFF;
}

// ====================== RC522 初始化 ======================

void RC522_Init(void)
{
    RC522_SPI_GPIO_Init();

    delay_ms(50);
    PcdReset();

    delay_ms(10);
    PcdAntennaOff();
    
    delay_ms(10);
    PcdAntennaOn();

    Serial_PutString("RFID-MFRC522 初始化完成\n");
}

// ====================== RC522 启动函数 ======================

void RC522_Start(uint8_t block, uint8_t option, uint8_t *Write_Card_Data)
{
    static uint8_t i = 0;
    if(PcdRequest(PICC_REQALL, IC_Type) == MI_OK)
    {		
        uint16_t cardType = (IC_Type[0] << 8) | IC_Type[1];
        
        if(PcdAnticoll(IC_UID) == MI_OK)
        {
            if(PcdSelect(IC_UID) == MI_OK)
            {
                if(PcdAuthState(PICC_AUTHENT1A, block, Card_KEY, IC_UID) == MI_OK)
                {						
                    if(option == readID)
                    {
                        if(PcdRead(block, Card_Data) == MI_OK)
                        {
                            OPERA_ID_MODE();  // 调用卡片操作函数
                        }
                    }
                    else if(option == writeID)
                    {						
                        if(PcdWrite(block, Write_Card_Data) == MI_OK)
                        {
                            delay_ms(8);
                            if(PcdRead(block, Card_Data) == MI_OK)
                            {                  								
                            }
                        }
                    }	
                }
            }
        }	
    }

    PcdAntennaOff();
    delay_ms(10);
    PcdAntennaOn();	
}

// ====================== 核心操作函数（张三李四王五赵六）Card Full ======================

void OPERA_ID_MODE(void)
{
    u8 i;
    
    // ====== 录入模式 ======
    if(Register == 1 && Delete == 0)
    {
        // 检查是否已存在
        if(FindCardIDByData(Card_Data) != 0xFF)
        {
           LCD_ShowString(0,48,(uint8_t *)"Card Exists     ",BLUE,BLACK,16,0);
            HAL_Delay(1000);
           LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
            return;
        }
        
        // 获取下一个可用ID
        uint8_t next_id = GetNextAvailableCardID();
        
        if(next_id == 0xFF)  // 已满
        {
            LCD_ShowString(0,48,(uint8_t *)"Card Full    ",BLUE,BLACK,16,0);
            HAL_Delay(1000);
            LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
            return;
        }
        
        // 录入卡片
        memcpy(card_list[next_id - 1].card_data, Card_Data, 16);
        card_list[next_id - 1].enrolled = 1;
        card_count++;
        
       LCD_ShowChinese(0,48,"录入成功",LIGHTBLUE,BLACK,16,0);
        delay_ms(800);
       LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
        
        Register = 0;
        luru = 0;
       LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
        InitDisplay = 1;
    }
    
    // ====== 删除模式 ======
    else if(Register == 0 && Delete == 1)
    {
        uint8_t card_id = FindCardIDByData(Card_Data);
        
        if(card_id != 0xFF)  // 找到
        {
            memset(card_list[card_id - 1].card_data, 0, 16);
            card_list[card_id - 1].enrolled = 0;
            card_count--;
            LCD_ShowChinese(0,48,"删除成功",LIGHTBLUE,BLACK,16,0);
            
            delay_ms(800);
           LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
        }
        else  // 未找到
        {
            LCD_ShowString(0,48,(uint8_t *)"No Exists    ",BLUE,BLACK,16,0);
            delay_ms(800);
            LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
        }
        
        Delete = 0;
        shanchu = 0;
        LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
        InitDisplay = 1;
    }
    
    // ====== 识别模式（张三李四王五赵六） ======
    else if(setn == 0 && Register == 0 && Delete == 0)
    {
        uint8_t card_id = FindCardIDByData(Card_Data);
        
        if(card_id != 0xFF)  // 找到卡片
        {
            current_fingerprint_id = card_id;  // 保存卡ID
            
            if(mode == 1)  // 在时间段内
            {
                daka=1;
                LCD_ShowChinese(32,56,"打卡成功",LIGHTBLUE,BLACK,16,0);
							  JQ8900PlayTrackNum(0x01);
//              Serial_Printf("$鎵撳崱鎴愬姛#\r\n");
//							sprintf(buf, "$%2d ,打卡成功#\r\n",fingerprint_id+1);					
                
                // ====== 根据序号显示姓名 ======
                switch(card_id)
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
                delay_ms(1000);
               LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
            }
            else  // 不在时间段内
            {
               daka=1;
                LCD_ShowChinese(32,56,"打卡失败",LIGHTBLUE,BLACK,16,0);
                 JQ8900PlayTrackNum(0x02);
//               Serial_Printf("$鎵撳崱瓒呮椂#\r\n");
//							sprintf(buf, "$%2d ,打卡超时#\r\n",fingerprint_id+1);
                
                // ====== 根据序号显示姓名 ======
                switch(card_id)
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
                delay_ms(1000);
                LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
            }
        }
        else  // 未录入
        {
            LCD_ShowChinese(32,56,"未录入",LIGHTBLUE,BLACK,16,0);
            
            delay_ms(1000);
            LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
        }
        
        InitDisplay = 1;
    }
}

// ====================== SPI GPIO初始化 ======================

void RC522_SPI_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_Initure;
    
    RC522_GPIO_Reset_CLK_ENABLE();
    RC522_GPIO_CS_CLK_ENABLE();   
    
    GPIO_Initure.Pin = RC522_RST_Pin;
    GPIO_Initure.Mode = GPIO_MODE_OUTPUT_PP;             
    GPIO_Initure.Pull = GPIO_PULLUP;             
    GPIO_Initure.Speed = GPIO_SPEED_FREQ_HIGH;                    
    HAL_GPIO_Init(RC522_RST_GPIO_Port, &GPIO_Initure);

    GPIO_Initure.Pin = RC522_GPIO_CS_PIN;
    HAL_GPIO_Init(RC522_GPIO_CS_PORT, &GPIO_Initure);
}

// ====================== SPI读写函数 ======================

int SPI_WriteNBytes(SPI_TypeDef* SPIx, uint8_t *p_TxData, uint32_t sendDataNum)
{
    int retry = 0;
    while(sendDataNum--)
    {
        while((SPIx->SR & SPI_FLAG_TXE) == 0)
        {
            retry++;
            if(retry > 20000) return -1;
        }
        SPIx->DR = *p_TxData++;
        retry = 0;
        while((SPIx->SR & SPI_FLAG_RXNE) == 0)
        {
            SPIx->SR = SPIx->SR;
            retry++;
            if(retry > 20000) return -1;
        }
        SPIx->DR;
    }
    return 0;
}

int SPI_ReadNBytes(SPI_TypeDef* SPIx, uint8_t *p_RxData, uint32_t readDataNum)
{
    int retry = 0;
    while(readDataNum--)
    {
        SPIx->DR = 0xFF;
        while(!(SPIx->SR & SPI_FLAG_TXE))
        {
            retry++;
            if(retry > 20000) return -1;
        }
        retry = 0;
        while(!(SPIx->SR & SPI_FLAG_RXNE))
        {
            retry++;
            if(retry > 20000) return -1;
        }
        *p_RxData++ = SPIx->DR;
    }
    return 0;
}

// ====================== RC522 底层驱动函数 ======================

char PcdComMF522(uint8_t Command, uint8_t *pInData, uint8_t InLenByte, uint8_t *pOutData, uint32_t *pOutLenBit)
{
    char status = MI_ERR;
    uint8_t irqEn = 0x00;
    uint8_t waitFor = 0x00;
    uint8_t lastBits;
    uint8_t n;
    uint32_t i;
    
    switch (Command)
    {
    case PCD_AUTHENT:
        irqEn = 0x12;
        waitFor = 0x10;
        break;
    case PCD_TRANSCEIVE:
        irqEn = 0x77;
        waitFor = 0x30;
        break;
    default:
        break;
    }
    
    WriteRawRC(ComIEnReg, irqEn | 0x80);
    ClearBitMask(ComIrqReg, 0x80);
    WriteRawRC(CommandReg, PCD_IDLE);
    SetBitMask(FIFOLevelReg, 0x80);
    
    for (i = 0; i < InLenByte; i++)
    {
        WriteRawRC(FIFODataReg, pInData[i]);
    }
    WriteRawRC(CommandReg, Command);
    
    if (Command == PCD_TRANSCEIVE)
    {
        SetBitMask(BitFramingReg, 0x80);
    }
    
    i = 800;
    do
    {
        n = ReadRawRC(ComIrqReg);
        i--;
    } while ((i != 0) && !(n & 0x01) && !(n & waitFor));
    
    ClearBitMask(BitFramingReg, 0x80);
    
    if (i != 0)
    {
        if (!(ReadRawRC(ErrorReg) & 0x1B))
        {
            status = MI_OK;
            if (n & irqEn & 0x01)
            {
                status = MI_NOTAGERR;
            }
            if (Command == PCD_TRANSCEIVE)
            {
                n = ReadRawRC(FIFOLevelReg);
                lastBits = ReadRawRC(ControlReg) & 0x07;
                if (lastBits)
                {
                    *pOutLenBit = (n - 1) * 8 + lastBits;
                }
                else
                {
                    *pOutLenBit = n * 8;
                }
                if (n == 0)
                {
                    n = 1;
                }
                if (n > MAXRLEN)
                {
                    n = MAXRLEN;
                }
                for (i = 0; i < n; i++)
                {
                    pOutData[i] = ReadRawRC(FIFODataReg);
                }
            }
        }
        else
        {
            status = MI_ERR;
        }
    }
    SetBitMask(ControlReg, 0x80);
    WriteRawRC(CommandReg, PCD_IDLE);
    return status;
}

char PcdRequest(uint8_t req_code, uint8_t *pTagType)
{
    char status;
    uint32_t unLen;
    uint8_t ucComMF522Buf[MAXRLEN];

    ClearBitMask(Status2Reg, 0x08);
    WriteRawRC(BitFramingReg, 0x07);
    SetBitMask(TxControlReg, 0x03);
    
    ucComMF522Buf[0] = req_code;
    status = PcdComMF522(PCD_TRANSCEIVE, ucComMF522Buf, 1, ucComMF522Buf, &unLen);
    
    if ((status == MI_OK) && (unLen == 0x10))
    {
        *pTagType = ucComMF522Buf[0];
        *(pTagType + 1) = ucComMF522Buf[1];
    }
    else
    {
        status = MI_ERR;
    }
    return status;
}

char PcdAnticoll(uint8_t *pSnr)
{
    char status;
    uint8_t i, snr_check = 0;
    uint32_t unLen;
    uint8_t ucComMF522Buf[MAXRLEN];
    
    ClearBitMask(Status2Reg, 0x08);
    WriteRawRC(BitFramingReg, 0x00);
    ClearBitMask(CollReg, 0x80);
    
    ucComMF522Buf[0] = PICC_ANTICOLL1;
    ucComMF522Buf[1] = 0x20;
    status = PcdComMF522(PCD_TRANSCEIVE, ucComMF522Buf, 2, ucComMF522Buf, &unLen);
    
    if (status == MI_OK)
    {
        for (i = 0; i < 4; i++)
        {
            *(pSnr + i) = ucComMF522Buf[i];
            snr_check ^= ucComMF522Buf[i];
        }
        if (snr_check != ucComMF522Buf[i])
        {
            status = MI_ERR;
        }
    }
    SetBitMask(CollReg, 0x80);
    return status;
}

char PcdSelect(uint8_t *pSnr)
{
    char status;
    uint8_t i;
    uint32_t unLen;
    uint8_t ucComMF522Buf[MAXRLEN];
    
    ucComMF522Buf[0] = PICC_ANTICOLL1;
    ucComMF522Buf[1] = 0x70;
    ucComMF522Buf[6] = 0;
    for (i = 0; i < 4; i++)
    {
        ucComMF522Buf[i + 2] = *(pSnr + i);
        ucComMF522Buf[6] ^= *(pSnr + i);
    }
    CalulateCRC(ucComMF522Buf, 7, &ucComMF522Buf[7]);
    ClearBitMask(Status2Reg, 0x08);
    status = PcdComMF522(PCD_TRANSCEIVE, ucComMF522Buf, 9, ucComMF522Buf, &unLen);
    
    if ((status == MI_OK) && (unLen == 0x18))
    {
        status = MI_OK;
    }
    else
    {
        status = MI_ERR;
    }
    return status;
}

char PcdAuthState(uint8_t auth_mode, uint8_t addr, uint8_t *pKey, uint8_t *pSnr)
{
    char status;
    uint32_t unLen;
    uint8_t i, ucComMF522Buf[MAXRLEN];
    
    ucComMF522Buf[0] = auth_mode;
    ucComMF522Buf[1] = addr;
    for (i = 0; i < 6; i++)
    {
        ucComMF522Buf[i + 2] = *(pKey + i);
    }
    for (i = 0; i < 6; i++)
    {
        ucComMF522Buf[i + 8] = *(pSnr + i);
    }
    status = PcdComMF522(PCD_AUTHENT, ucComMF522Buf, 12, ucComMF522Buf, &unLen);
    
    if ((status != MI_OK) || (!(ReadRawRC(Status2Reg) & 0x08)))
    {
        status = MI_ERR;
    }
    return status;
}

char PcdRead(uint8_t addr, uint8_t *pData)
{
    char status;
    uint32_t unLen;
    uint8_t i, ucComMF522Buf[MAXRLEN];
    
    ucComMF522Buf[0] = PICC_READ;
    ucComMF522Buf[1] = addr;
    CalulateCRC(ucComMF522Buf, 2, &ucComMF522Buf[2]);
    status = PcdComMF522(PCD_TRANSCEIVE, ucComMF522Buf, 4, ucComMF522Buf, &unLen);
    
    if ((status == MI_OK) && (unLen == 0x90))
    {
        for (i = 0; i < 16; i++)
        {
            *(pData + i) = ucComMF522Buf[i];
        }
    }
    else
    {
        status = MI_ERR;
    }
    return status;
}

char PcdWrite(uint8_t addr, uint8_t *pData)
{
    char status;
    uint32_t unLen;
    uint8_t i, ucComMF522Buf[MAXRLEN];
    
    ucComMF522Buf[0] = PICC_WRITE;
    ucComMF522Buf[1] = addr;
    CalulateCRC(ucComMF522Buf, 2, &ucComMF522Buf[2]);
    status = PcdComMF522(PCD_TRANSCEIVE, ucComMF522Buf, 4, ucComMF522Buf, &unLen);
    
    if ((status != MI_OK) || (unLen != 4) || ((ucComMF522Buf[0] & 0x0F) != 0x0A))
    {
        status = MI_ERR;
    }
    if (status == MI_OK)
    {
        for (i = 0; i < 16; i++)
        {
            ucComMF522Buf[i] = *(pData + i);
        }
        CalulateCRC(ucComMF522Buf, 16, &ucComMF522Buf[16]);
        status = PcdComMF522(PCD_TRANSCEIVE, ucComMF522Buf, 18, ucComMF522Buf, &unLen);
        
        if ((status != MI_OK) || (unLen != 4) || ((ucComMF522Buf[0] & 0x0F) != 0x0A))
        {
            status = MI_ERR;
        }
    }
    return status;
}

char PcdReset(void)
{
    RC522_Reset_Disable();
    delay_ms(10);
    RC522_Reset_Enable();
    delay_ms(60);
    RC522_Reset_Disable();
    delay_ms(500);
    WriteRawRC(CommandReg, PCD_RESETPHASE);
    delay_ms(2);

    WriteRawRC(ModeReg, 0x3D);
    WriteRawRC(TReloadRegL, 30);
    WriteRawRC(TReloadRegH, 0);
    WriteRawRC(TModeReg, 0x8D);
    WriteRawRC(TPrescalerReg, 0x3E);
    WriteRawRC(TxAutoReg, 0x40);

    ClearBitMask(TestPinEnReg, 0x80);
    WriteRawRC(TxAutoReg, 0x40);

    return MI_OK;
}

void PcdAntennaOn(void)
{
    uint8_t i;
    i = ReadRawRC(TxControlReg);
    if (!(i & 0x03))
    {
        SetBitMask(TxControlReg, 0x03);
    }
}

void PcdAntennaOff(void)
{
    ClearBitMask(TxControlReg, 0x03);
}

uint8_t ReadRawRC(uint8_t Address)
{
    uint8_t ucAddr;
    uint8_t ucResult = 0;
    ucAddr = ((Address << 1) & 0x7E) | 0x80;
    delay_ms(1);
    RC522_CS_Enable();
    SPI_WriteNBytes(SPI2, &ucAddr, 1);
    SPI_ReadNBytes(SPI2, &ucResult, 1);
    RC522_CS_Disable();
    return ucResult;
}

void WriteRawRC(uint8_t Address, uint8_t value)
{
    uint8_t ucAddr;
    uint8_t write_buffer[2] = {0};
    ucAddr = ((Address << 1) & 0x7E);
    write_buffer[0] = ucAddr;
    write_buffer[1] = value;
    delay_ms(1);
    RC522_CS_Enable();
    SPI_WriteNBytes(SPI2, write_buffer, 2);
    RC522_CS_Disable();
}

void SetBitMask(uint8_t reg, uint8_t mask)
{
    uint8_t temp = 0x00;
    temp = ReadRawRC(reg);
    WriteRawRC(reg, temp | mask);
}

void ClearBitMask(uint8_t reg, uint8_t mask)
{
    uint8_t temp = 0x00;
    temp = ReadRawRC(reg);
    WriteRawRC(reg, temp & ~mask);
}

void CalulateCRC(uint8_t *pIndata, uint8_t len, uint8_t *pOutData)
{
    uint8_t i, n;
    ClearBitMask(DivIrqReg, 0x04);
    WriteRawRC(CommandReg, PCD_IDLE);
    SetBitMask(FIFOLevelReg, 0x80);
    for (i = 0; i < len; i++)
    {
        WriteRawRC(FIFODataReg, *(pIndata + i));
    }
    WriteRawRC(CommandReg, PCD_CALCCRC);
    i = 0xFF;
    do
    {
        n = ReadRawRC(DivIrqReg);
        i--;
    } while ((i != 0) && !(n & 0x04));
    pOutData[0] = ReadRawRC(CRCResultRegL);
    pOutData[1] = ReadRawRC(CRCResultRegM);
}

// ====================== 测试函数 ======================

void test_RC522(void)
{
    RC522_Init();
    while(1)
    {
        RC522_Start(0, readID, Write_Card_Data);
        delay_ms(100);
    }
}