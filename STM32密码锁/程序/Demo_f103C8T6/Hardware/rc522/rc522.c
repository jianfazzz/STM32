#include "main.h"
#include "RC522.h"
#include <string.h>

extern void LCD_ShowChinese(u16 x,u16 y,u8 *s,u16 fc,u16 bc,u8 sizey,u8 mode);

// M1卡分为16个扇区，每个扇区由四个块（块0、块1、块2、块3）组成
// 将16个扇区的64个块按绝对地址编号为：0~63,每块16个字节
// 第0个扇区的块0（即绝对地址0块），用于存放厂商代码，已经固化不可更改 
// 每个扇区的块0、块1、块2为数据块，可用于存放数据
// 每个扇区的块3为控制块（绝对地址为:块3、块7、块11.....）包括密码A，存取控制、密码B等


// 全局变量
uint8_t IC_UID[4]; //UID卡片序列号,4字节
uint8_t IC_Type[2];//卡类型代码，2字节,0x0400，Mifare_One(S50)
uint8_t card_1[4]={0xC3,0xB2,0x37,0xC5};//蓝卡1卡号
uint8_t card_2[4]={0xA3,0x09,0x3C,0xFB};//白卡2卡号
uint8_t ID_num=0;//当前操作的序号
uint8_t Card_KEY[6]={0xff,0xff,0xff,0xff,0xff,0xff};//验证密码
uint8_t Card_Data[16];//读取出的块数据




void RC522_Init(void)
{
    RC522_SPI_GPIO_Init();//初始化RC522的复位引脚和片选引脚

    delay_ms(50);
    PcdReset();//复位RC522读卡器

    delay_ms(10);
    PcdAntennaOff();//关闭天线发射
    
    delay_ms(10);
    PcdAntennaOn();//开启天线发射

    Serial_PutString("RFID-MFRC522 初始化完成\nPress KEY0 Or KEY1 To Start...\r\n");  //初始化完成
}

void RC522_Start(uint8_t block,uint8_t option,uint8_t *Write_Card_Data)
{
    static uint8_t i = 0;
    if(PcdRequest(PICC_REQALL,IC_Type) == MI_OK)//寻卡
    {		
        uint16_t cardType = (IC_Type[0] << 8) | IC_Type[1];
        switch (cardType)
        {
            case 0x4400:
                Serial_PutString("\r\nMifare UltraLight\r\n");
                break;
            case 0x0400:
                Serial_PutString("\r\nMifare One(S50)\r\n");
                break;
            case 0x0200:
                Serial_PutString("\r\nMifare One(S70)\r\n");
                break;
            case 0x0800:
                Serial_PutString("\r\nMifare Pro(X)\r\n");
                break;
            case 0x4403:
                Serial_PutString("\r\nMifare DESFire\r\n");
                break;
            default:
                Serial_PutString("\r\nUnknown Card\r\n");
                break;
        }
        if(PcdAnticoll(IC_UID)==MI_OK)//防冲撞
        {
            if((IC_UID[0]==card_1[0])&&(IC_UID[1]==card_1[1])&&(IC_UID[2]==card_1[2])&&(IC_UID[3]==card_1[3]))
            {
                ID_num=1; 
                Serial_Printf("The User is: %d, Blue card",ID_num);                      
            }
            else if((IC_UID[0]==card_2[0])&&(IC_UID[1]==card_2[1])&&(IC_UID[2]==card_2[2])&&(IC_UID[3]==card_2[3]))
            {
                ID_num=2;
                Serial_Printf("The User is: %d, White card",ID_num);                           
            }
            Serial_Printf("\r\ncard_ID: %02X:%02X:%02X:%02X\r\n",IC_UID[0],IC_UID[1],IC_UID[2],IC_UID[3]); //打印卡的UID号
            
            if(PcdSelect(IC_UID)==MI_OK)//选卡
            {
                if(PcdAuthState(PICC_AUTHENT1A,block,Card_KEY,IC_UID)==MI_OK)//验证A密钥,对应块
                {						
                    if(option==readID)//读操作
                    {
                        if(PcdRead(block,Card_Data)==MI_OK)
                        {
                            Serial_PutString("\n读取结果: \n");
                            Serial_Printf("block %d date:\r\n",block);
               
                            for(int i=0;i<16;i++)
                            {
                                Serial_Printf("%02X ",Card_Data[i]);
                            } 
                            Serial_PutString("\r\n"); 
                            if((setn == 2) && (Register==1 || Delete == 1))
                            {
															sprintf(str,"IC:%02X%02X%02X%02X",Card_Data[0],Card_Data[1],Card_Data[2],Card_Data[3]);
															LCD_ShowString(8, 48, (uint8_t *)str, RED, BLACK, 16, 0);//显示卡号
															
                                HAL_Delay(1000);
                            }
                            OPERA_ID_MODE();
                        }
                    }
                    else if(option==writeID)//写操作
                    {						
                        if(PcdWrite(block,Write_Card_Data)==MI_OK)
                        {
                            delay_ms(8);
                            if(PcdRead(block,Card_Data)==MI_OK)
                            {
                                Serial_PutString("\n写入完成\n");
                                Serial_Printf("block %d date:\r\n",block);
                                for(int i=0;i<16;i++)
                                {
                                    Serial_Printf("%02X ",Card_Data[i]);
                                } 
                                Serial_PutString("\r\n");                     								
                            }
                        }
                    }	
                }
                else
                {
                    Serial_PutString("\r\n验证失败\r\n");
                }
            }
            else
            {
                Serial_PutString("\r\n选卡失败\r\n");
            }
        }
        else
        {
            Serial_PutString("\r\n防冲撞失败\r\n");
        }	
    }
    else
    {	
        Serial_PutString("\r\n寻卡失败\r\n");
        if((setn == 2) && (Register==1 || Delete == 1))
        {
            switch(i)
            {
                case 0:    LCD_ShowString(0,48,(uint8_t *)"      ()        ",BLUE,BLACK,16,0);break;
                case 1:    LCD_ShowString(0,48,(uint8_t *)"     (())       ",BLUE,BLACK,16,0);break;
                case 2:    LCD_ShowString(0,48,(uint8_t *)"    ((()))      ",BLUE,BLACK,16,0);break;
                case 3:    LCD_ShowString(0,48,(uint8_t *)"   (((())))     ",BLUE,BLACK,16,0);break;
                case 4:    LCD_ShowString(0,48,(uint8_t *)"  ((((()))))    ",BLUE,BLACK,16,0);break;
                case 5:    LCD_ShowString(0,48,(uint8_t *)"                ",BLUE,BLACK,16,0);break;
                default :  i = 0; break;
            }
            i++;
        }else{
            InitDisplay = 1;
        }
    }

    PcdAntennaOff();//关闭天线发射
    delay_ms(10);
    PcdAntennaOn();//开启天线发射	
}

void RC522_SPI_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_Initure;
    
    RC522_GPIO_Reset_CLK_ENABLE();
    RC522_GPIO_CS_CLK_ENABLE();   
    
    GPIO_Initure.Pin=RC522_RST_Pin;
    GPIO_Initure.Mode=GPIO_MODE_OUTPUT_PP;             
    GPIO_Initure.Pull=GPIO_PULLUP;     //复位和片选引脚低电平有效,默认上拉             
    GPIO_Initure.Speed=GPIO_SPEED_FREQ_HIGH;                    
    HAL_GPIO_Init(RC522_RST_GPIO_Port,&GPIO_Initure);

    GPIO_Initure.Pin=RC522_GPIO_CS_PIN;
    HAL_GPIO_Init(RC522_GPIO_CS_PORT,&GPIO_Initure);
}

int SPI_WriteNBytes(SPI_TypeDef* SPIx, uint8_t *p_TxData,uint32_t sendDataNum)
{
    int retry=0;
    while(sendDataNum--){
        while((SPIx->SR&SPI_FLAG_TXE)==0)//等待发送区空
        {
            retry++;
            if(retry>20000)return -1;
        }
        SPIx->DR=*p_TxData++;//发送一个byte
        retry=0;
        while((SPIx->SR&SPI_FLAG_RXNE)==0)//等待接收完一个byte
        {
            SPIx->SR = SPIx->SR;
            retry++;
            if(retry>20000)return -1;
        }
        SPIx->DR;
    }
    return 0;
}

int SPI_ReadNBytes(SPI_TypeDef* SPIx, uint8_t *p_RxData,uint32_t readDataNum)
{
    int retry=0;
    while(readDataNum--){
        SPIx->DR = 0xFF;
        while(!(SPIx->SR&SPI_FLAG_TXE)){
            retry++;
            if(retry>20000)return -1;
        }
        retry = 0;
        while(!(SPIx->SR&SPI_FLAG_RXNE)){
            retry++;
            if(retry>20000)return -1;
        }
        *p_RxData++ = SPIx->DR;
    }
    return 0;
}

char PcdComMF522(uint8_t Command,uint8_t *pInData,uint8_t InLenByte,uint8_t *pOutData,uint32_t *pOutLenBit)
{
    char status = MI_ERR;
    uint8_t irqEn = 0x00;
    uint8_t waitFor = 0x00;
    uint8_t lastBits;
    uint8_t n;
    uint32_t i;
    switch (Command)
    {
    case PCD_AUTHENT:   //Mifare认证
        irqEn = 0x12;   //允许错误中断请求ErrIEn  允许空闲中断IdleIEn
        waitFor = 0x10; //认证寻卡等待时候 查询空闲中断标志位
        break;
    case PCD_TRANSCEIVE://接收发送 发送接收
        irqEn = 0x77;   //允许TxIEn RxIEn IdleIEn LoAlertIEn ErrIEn TimerIEn
        waitFor = 0x30; //寻卡等待时候 查询接收中断标志位与 空闲中断标志位
        break;
    default:
        break;
    }
    WriteRawRC(ComIEnReg, irqEn | 0x80); //IRqInv置位管脚IRQ与Status1Reg的IRq位的值相反
    ClearBitMask(ComIrqReg, 0x80);       //Set1该位清零时，CommIRqReg的屏蔽位清零
    WriteRawRC(CommandReg, PCD_IDLE);    //写空闲命令
    SetBitMask(FIFOLevelReg, 0x80);      //置位FlushBuffer清除内部FIFO的读和写指针以及ErrReg的BufferOvfl标志位被清除
    for (i = 0; i < InLenByte; i++)
    {
        WriteRawRC(FIFODataReg, pInData[i]);//写数据进FIFOdata
    }
    WriteRawRC(CommandReg, Command);//写命令 
    if (Command == PCD_TRANSCEIVE)
    {
        SetBitMask(BitFramingReg, 0x80);//StartSend置位启动数据发送 该位与收发命令使用时才有效
    }
    i = 800;//根据时钟频率调整，操作M1卡最大等待时间25ms
    do
    {
        n = ReadRawRC(ComIrqReg);//查询事件中断
        i--;
    } while ((i != 0) && !(n & 0x01) && !(n & waitFor));//退出条件i=0,定时器中断，与写空闲命令
    ClearBitMask(BitFramingReg, 0x80);//清理允许StartSend位
    if (i != 0)
    {
        if (!(ReadRawRC(ErrorReg) & 0x1B))//读错误标志寄存器BufferOfI CollErr ParityErr ProtocolErr
        {
            status = MI_OK;
            if (n & irqEn & 0x01)//是否发生定时器中断
            {
                status = MI_NOTAGERR;
            }
            if (Command == PCD_TRANSCEIVE)
            {
                n = ReadRawRC(FIFOLevelReg);//读FIFO中保存的字节数
                lastBits = ReadRawRC(ControlReg) & 0x07;//最后接收到得字节的有效位数
                if (lastBits)
                {
                    *pOutLenBit = (n - 1) * 8 + lastBits;//N个字节数减去1（最后一个字节）+最后一位的位数 读取到的数据总位数
                }
                else
                {
                    *pOutLenBit = n * 8;//最后接收到的字节整个字节有效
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
    SetBitMask(ControlReg, 0x80); // stop timer now
    WriteRawRC(CommandReg, PCD_IDLE);
    return status;
}

char PcdRequest(uint8_t req_code, uint8_t *pTagType)
{
    char status;
    uint32_t unLen;
    uint8_t ucComMF522Buf[MAXRLEN];

    ClearBitMask(Status2Reg, 0x08);  //清除RC522寄存位,清理指示MIFARECyptol单元接通以及所有卡的数据通信被加密的情况

    WriteRawRC(BitFramingReg, 0x07); //写RC522寄存器，发送的最后一个字节的七位

    SetBitMask(TxControlReg, 0x03);  ////写RC522寄存位，TX1,TX2管脚的输出信号传递经发送调制的13.56的能量载波信号
    
    ucComMF522Buf[0] = req_code;//存入寻卡方式

    status = PcdComMF522(PCD_TRANSCEIVE, ucComMF522Buf, 1, ucComMF522Buf, &unLen);
    
    if ((status == MI_OK) && (unLen == 0x10))//寻卡成功返回卡类型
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
    ClearBitMask(Status2Reg, 0x08);//清MFCryptol On位,只有成功执行MFAuthent命令后，该位才能置位
    WriteRawRC(BitFramingReg, 0x00);//清理寄存器,停止收发
    ClearBitMask(CollReg, 0x80);//清ValuesAfterColl所有接收的位在冲突后被清除
    ucComMF522Buf[0] = PICC_ANTICOLL1;//卡片防冲突命令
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
    ucComMF522Buf[0] = PICC_ANTICOLL1;//防冲撞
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

char PcdValue(uint8_t dd_mode, uint8_t addr, uint8_t *pValue)
{
    char status;
    uint32_t unLen;
    uint8_t i, ucComMF522Buf[MAXRLEN];
    ucComMF522Buf[0] = dd_mode;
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
            ucComMF522Buf[i] = *(pValue + i);
        }
        CalulateCRC(ucComMF522Buf, 4, &ucComMF522Buf[4]);
        unLen = 0;
        status = PcdComMF522(PCD_TRANSCEIVE, ucComMF522Buf, 6, ucComMF522Buf, &unLen);
        if (status != MI_ERR)
        {
            status = MI_OK;
        }
    }
    if (status == MI_OK)
    {
        ucComMF522Buf[0] = PICC_TRANSFER;
        ucComMF522Buf[1] = addr;
        CalulateCRC(ucComMF522Buf, 2, &ucComMF522Buf[2]);

        status = PcdComMF522(PCD_TRANSCEIVE, ucComMF522Buf, 4, ucComMF522Buf, &unLen);

        if ((status != MI_OK) || (unLen != 4) || ((ucComMF522Buf[0] & 0x0F) != 0x0A))
        {
            status = MI_ERR;
        }
    }
    return status;
}

char PcdBakValue(uint8_t sourceaddr, uint8_t goaladdr)
{
    char status;
    uint32_t unLen;
    uint8_t ucComMF522Buf[MAXRLEN];
    ucComMF522Buf[0] = PICC_RESTORE;
    ucComMF522Buf[1] = sourceaddr;
    CalulateCRC(ucComMF522Buf, 2, &ucComMF522Buf[2]);
    status = PcdComMF522(PCD_TRANSCEIVE, ucComMF522Buf, 4, ucComMF522Buf, &unLen);
    if ((status != MI_OK) || (unLen != 4) || ((ucComMF522Buf[0] & 0x0F) != 0x0A))
    {
        status = MI_ERR;
    }
    if (status == MI_OK)
    {
        ucComMF522Buf[0] = 0;
        ucComMF522Buf[1] = 0;
        ucComMF522Buf[2] = 0;
        ucComMF522Buf[3] = 0;
        CalulateCRC(ucComMF522Buf, 4, &ucComMF522Buf[4]);
        status = PcdComMF522(PCD_TRANSCEIVE, ucComMF522Buf, 6, ucComMF522Buf, &unLen);
        if (status != MI_ERR)
        {
            status = MI_OK;
        }
    }
    if (status != MI_OK)
    {
        return MI_ERR;
    }
    ucComMF522Buf[0] = PICC_TRANSFER;
    ucComMF522Buf[1] = goaladdr;
    CalulateCRC(ucComMF522Buf, 2, &ucComMF522Buf[2]);
    status = PcdComMF522(PCD_TRANSCEIVE, ucComMF522Buf, 4, ucComMF522Buf, &unLen);
    if ((status != MI_OK) || (unLen != 4) || ((ucComMF522Buf[0] & 0x0F) != 0x0A))
    {
        status = MI_ERR;
    }
    return status;
}

char PcdHalt(void)
{
    uint32_t unLen;
    uint8_t ucComMF522Buf[MAXRLEN];

    ucComMF522Buf[0] = PICC_HALT;
    ucComMF522Buf[1] = 0;
    CalulateCRC(ucComMF522Buf, 2, &ucComMF522Buf[2]);

    PcdComMF522(PCD_TRANSCEIVE, ucComMF522Buf, 4, ucComMF522Buf, &unLen);

    return MI_OK;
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

char PcdReset(void)
{
    RC522_Reset_Disable();
    delay_ms(10);
    RC522_Reset_Enable();
    delay_ms(60);
    RC522_Reset_Disable();
    delay_ms(500);
    WriteRawRC(CommandReg, PCD_RESETPHASE);//复位指令0x0F  
    delay_ms(2);

    WriteRawRC(ModeReg, 0x3D);//定义发送和接收常用模式,和Mifare卡通讯，CRC初始值0x6363
    WriteRawRC(TReloadRegL, 30);//16位定时器低位
    WriteRawRC(TReloadRegH, 0);//16位定时器高位
    WriteRawRC(TModeReg, 0x8D);//定义内部定时器的设置
    WriteRawRC(TPrescalerReg, 0x3E);//设置定时器分频系数
    WriteRawRC(TxAutoReg, 0x40);//调制发送信号为100%ASK

    ClearBitMask(TestPinEnReg, 0x80);
    WriteRawRC(TxAutoReg, 0x40);

    return MI_OK;
}
 
uint8_t ReadRawRC(uint8_t Address)
{
    uint8_t ucAddr;
    uint8_t ucResult = 0;
    ucAddr = ((Address << 1) & 0x7E) | 0x80;//最高位置1，读操作;最低为默认0
    delay_ms(1);
    RC522_CS_Enable();
    SPI_WriteNBytes(SPI2, &ucAddr, 1);  //向总线写多个数据
    SPI_ReadNBytes(SPI2, &ucResult, 1); //向总线读多个数据
    RC522_CS_Disable();
    return ucResult;
}
 
void WriteRawRC(uint8_t Address, uint8_t value)
{
    uint8_t ucAddr;
    uint8_t write_buffer[2] = {0};
    ucAddr = ((Address << 1) & 0x7E);//最高位置0，写操作;最低为默认0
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
    temp = ReadRawRC(reg);        //读寄存器
    WriteRawRC(reg, temp | mask); //将目标位置1 
}
 
void ClearBitMask(uint8_t reg, uint8_t mask)
{
    uint8_t temp = 0x00;
    temp = ReadRawRC(reg);
    WriteRawRC(reg, temp & ~mask);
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

void RC522_Config(uint8_t Card_Type)
{
    ClearBitMask(Status2Reg, 0x08);
    WriteRawRC(ModeReg, 0x3D);
    WriteRawRC(RxSelReg, 0x86);
    WriteRawRC(RFCfgReg, 0x7F);
    WriteRawRC(TReloadRegL, 30);
    WriteRawRC(TReloadRegH, 0);
    WriteRawRC(TModeReg, 0x8D);
    WriteRawRC(TPrescalerReg, 0x3E);
    delay_ms(5);
    PcdAntennaOn();
}
// Flash地址定义
#define FLASH_CARD_ADDR     ((u32)0x0800F800)              // 卡片数据存储地址
#define FLASH_CARD_ID_ADDR  FLASH_CARD_ADDR                 // 卡片标识字符串地址
#define FLASH_CARD1_ADDR    (FLASH_CARD_ADDR + 0x40)        // 卡片1存储地址
#define FLASH_CARD2_ADDR    (FLASH_CARD_ADDR + 0x80)        // 卡片2存储地址
#define FLASH_CARD3_ADDR    (FLASH_CARD_ADDR + 0xC0)        // 卡片3存储地址

/**
 * @brief       存储卡片数据到Flash
 * @param       无
 * @retval      无
 */
void Store_CardData(void)
{
    // 存储卡片1数据
    Flash_WriteData(FLASH_CARD1_ADDR, (uint16_t*)ucArray1_ID, sizeof(ucArray1_ID) / 2);
    HAL_Delay(20);
    
    // 存储卡片2数据
    Flash_WriteData(FLASH_CARD2_ADDR, (uint16_t*)ucArray2_ID, sizeof(ucArray2_ID) / 2);
    HAL_Delay(20);
    
    // 存储卡片3数据
    Flash_WriteData(FLASH_CARD3_ADDR, (uint16_t*)ucArray3_ID, sizeof(ucArray3_ID) / 2);
    HAL_Delay(20);
}

/**
 * @brief       从Flash读取卡片数据
 * @param       无
 * @retval      无
 */
void Read_CardData(void)
{
    // 读取卡片1数据
    Flash_ReadData(FLASH_CARD1_ADDR, (uint16_t*)ucArray1_ID, sizeof(ucArray1_ID) / 2);
    HAL_Delay(20);
    
    // 读取卡片2数据
    Flash_ReadData(FLASH_CARD2_ADDR, (uint16_t*)ucArray2_ID, sizeof(ucArray2_ID) / 2);
    HAL_Delay(20);
    
    // 读取卡片3数据
    Flash_ReadData(FLASH_CARD3_ADDR, (uint16_t*)ucArray3_ID, sizeof(ucArray3_ID) / 2);
    HAL_Delay(20);
}

/**
 * @brief       检查是否是新的单片机，是的话清空卡片存储区，否则保留
 * @param       无
 * @retval      无
 */
void CheckNewMcu_Card(void)
{
    uint8_t comper_str[6];
    
    Flash_ReadData(FLASH_CARD_ID_ADDR, (uint16_t*)comper_str, 5);
    comper_str[5] = '\0';
    
    if(strstr((char *)comper_str, "CARD") == NULL)  // 新的单片机
    {
        // 写入标识
        Flash_WriteData(FLASH_CARD_ID_ADDR, (uint16_t*)"CARD", 5);
        HAL_Delay(50);
        
        // 初始化卡片数据为0
        memset(ucArray1_ID, 0, sizeof(ucArray1_ID));
        memset(ucArray2_ID, 0, sizeof(ucArray2_ID));
        memset(ucArray3_ID, 0, sizeof(ucArray3_ID));
        
        // 存储初始化的卡片数据
        Store_CardData();
        HAL_Delay(50);
    }
    else
    {
        // 旧单片机，读取Flash中保存的卡片数据
        Read_CardData();
    }
}

// 在全局变量区域添加计数标志
uint8_t cardCounted[3] = {0, 0, 0};  // 记录三张卡是否已经计过数

int found = 0;
void OPERA_ID_MODE(void)
{
	found = 0;
	if(setn == 2)
	{
    if(Register==1 && Delete == 0)
    {
        // 注册模式 - 只保存卡片，不增加cardNum
        // 检查是否已存在相同ID - 最多3张卡
        if((strstr((char *)ucArray1_ID,(char *)Card_Data) == NULL)
            && (strstr((char *)ucArray2_ID,(char *)Card_Data) == NULL) 
            && (strstr((char *)ucArray3_ID,(char *)Card_Data) == NULL))
        {
            // 注册逻辑 - 最多3张卡
            if(ucArray1_ID[0] == 0)
            {
                sprintf((char *)ucArray1_ID,"%s",Card_Data);//把IC卡号拷贝
                cardCounted[0] = 0;  // 重置计数标志
								Store_CardData();  // 保存到Flash
								LCD_ShowString(0,48,(uint8_t *)"Save OK      ",BLUE,BLACK,16,0);
                HAL_Delay(1000);
            }
            else if(ucArray2_ID[0] == 0)
            {
                sprintf((char *)ucArray2_ID,"%s",Card_Data);//把IC卡号拷贝
                cardCounted[1] = 0;  // 重置计数标志
							Store_CardData();  // 保存到Flash
                LCD_ShowString(0,48,(uint8_t *)"Save OK      ",BLUE,BLACK,16,0);
                HAL_Delay(1000);
            }
            else if(ucArray3_ID[0] == 0)
            {
                sprintf((char *)ucArray3_ID,"%s",Card_Data);//把IC卡号拷贝
                cardCounted[2] = 0;  // 重置计数标志
								Store_CardData();  // 保存到Flash
                LCD_ShowString(0,48,(uint8_t *)"Save OK      ",BLUE,BLACK,16,0);
                HAL_Delay(1000);
            }
            else
            {
							LCD_ShowString(0,48,(uint8_t *)"Max 3 Cards   ",BLUE,BLACK,16,0);
                HAL_Delay(2000);
            }
            Register=0;
            LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
            InitDisplay = 1;
						LCD_ShowString(32,0,(uint8_t *)"IC MODE",MAGENTA,BLACK,16,0);
						LCD_ShowString(32,16,(uint8_t *)"  ADD  ",MAGENTA,BLACK,16,0);
						LCD_ShowString(32,32,(uint8_t *)" DELETE",MAGENTA,BLACK,16,0);
        }
        else
        {
						LCD_ShowString(0,48,(uint8_t *)"Card Exists     ",BLUE,BLACK,16,0);
            HAL_Delay(1000);
						Register=0;
						LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
						LCD_ShowString(32,0,(uint8_t *)"IC MODE",MAGENTA,BLACK,16,0);
						LCD_ShowString(32,16,(uint8_t *)"  ADD  ",MAGENTA,BLACK,16,0);
						LCD_ShowString(32,32,(uint8_t *)" DELETE",MAGENTA,BLACK,16,0);
        }
    }
    else if(Register==0 && Delete == 1)
    {
        // 删除逻辑 - 最多3张卡（删除时不改变cardNum）
        if((strstr((char *)ucArray1_ID,(char *)Card_Data) != NULL)
            ||(strstr((char *)ucArray2_ID,(char *)Card_Data) != NULL)
            ||(strstr((char *)ucArray3_ID,(char *)Card_Data) != NULL))
        {
            if(strstr((char *)ucArray1_ID,(char *)Card_Data) != NULL)//检测到相同ID
            {
                memset(ucArray1_ID, 0, sizeof(ucArray1_ID)); //全部写入0
                cardCounted[0] = 0;  // 重置计数标志
								Store_CardData();  // 保存到Flash
								LCD_ShowString(0,48,(uint8_t *)"Delete OK    ",BLUE,BLACK,16,0);
            }
            else if(strstr((char *)ucArray2_ID,(char *)Card_Data) != NULL)
            {
                memset(ucArray2_ID, 0, sizeof(ucArray2_ID)); //全部写入0
                cardCounted[1] = 0;  // 重置计数标志
								Store_CardData();  // 保存到Flash
                LCD_ShowString(0,48,(uint8_t *)"Delete OK    ",BLUE,BLACK,16,0);
            }
            else if(strstr((char *)ucArray3_ID,(char *)Card_Data) != NULL)
            {
                memset(ucArray3_ID, 0, sizeof(ucArray3_ID)); //全部写入0
                cardCounted[2] = 0;  // 重置计数标志
								Store_CardData();  // 保存到Flash
                LCD_ShowString(0,48,(uint8_t *)"Delete OK    ",BLUE,BLACK,16,0);
            }
            HAL_Delay(1000);
            Delete = 0;
            LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
            InitDisplay = 1;
						found = 0;
						LCD_ShowString(32,0,(uint8_t *)"IC MODE",MAGENTA,BLACK,16,0);
						LCD_ShowString(32,16,(uint8_t *)"  ADD  ",MAGENTA,BLACK,16,0);
						LCD_ShowString(32,32,(uint8_t *)" DELETE",MAGENTA,BLACK,16,0);
        }
        else
        {
						LCD_ShowString(0,48,(uint8_t *)"Delete Fail   ",BLUE,BLACK,16,0);
            HAL_Delay(1000);
						Delete=0;
						LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
						LCD_ShowString(32,0,(uint8_t *)"IC MODE",MAGENTA,BLACK,16,0);
						LCD_ShowString(32,16,(uint8_t *)"  ADD  ",MAGENTA,BLACK,16,0);
						LCD_ShowString(32,32,(uint8_t *)" DELETE",MAGENTA,BLACK,16,0);
        }
    }
	}
    if(setn == 0 && Register==0 && Delete == 0)
    {
        int cardIndex = -1;
        
        // 检查是否为已注册卡片
        if(strstr((char *)ucArray1_ID,(char *)Card_Data) != NULL)
        {
            found = 1;
            cardIndex = 0;
        }
        else if(strstr((char *)ucArray2_ID,(char *)Card_Data) != NULL)
        {
            found = 1;
            cardIndex = 1;
        }
        else if(strstr((char *)ucArray3_ID,(char *)Card_Data) != NULL)
        {
            found = 1;
            cardIndex = 2;
        }
        
        // 刷卡处理逻辑
        if(found)
        {
					ICpass = 1;
					LCD_ShowString(0,16,(uint8_t *)"      open      ",MAGENTA,BLACK,16,0);
        }
        else
        {
					BEEP_DOING();
					LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
					ICpass = 0;
					LCD_ShowString(0,48,(uint8_t *)"Card Unreg!",BLUE,BLACK,16,0);
					HAL_Delay(2000);
					LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
					LCD_ShowString(0,16,(uint8_t *)"password:       ",MAGENTA,BLACK,16,0);
        }
        
        InitDisplay = 1;
    }
}

uint8_t Write_Card_Data[16]={0};

void test_RC522(void)
{
    RC522_Init();
    while(1)
    {
        RC522_Start(0,readID,Write_Card_Data);
    }	
}