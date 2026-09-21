#include "main.h"
#include "air780.h"


#if (USART1_AIR)
    #define AIR780_BUF         U1Buffer
    #define AIR780_CNT         UART1_Rx_cnt
    #define AIR780_BUFF_SIZE   USART_REC_LEN
    #define AIR780_SEND(data, len)  USART1_send((unsigned char *)data, len)
#elif(USART2_AIR)
    #define AIR780_BUF         U2Buffer
    #define AIR780_CNT         UART2_Rx_cnt
    #define AIR780_BUFF_SIZE   USART_REC_LEN
    #define AIR780_SEND(data, len)  USART2_send((unsigned char *)data, len)
#else
    #error "Please define AIR780_UART as USART1 or USART2!"
		#error "Please define AIR780_UART as USART1 or USART2!"
#endif

uint8_t customEnd[] = {0x00, 0x00};
char phoneNumber[] = "15555555555";		//替换成目标手机号
uint16_t AIR780E_cntPre = 0;
u8 dx = 0;


unsigned long  Time_Cont = 0;       //定时器计数器

//==========================================================
//	函数名称：	initair780
//	函数功能：	初始化AIR780
//	入口参数：	无
//	返回参数：	无
//	说明：		
//==========================================================
void initair780(void)
{
	if(AIR780_sendCommand("AT\r\n", "OK\r\n", 3000, 10) == Success);
	else errorLog(1);	
	

	if (AIR780_sendCommand("AT&F\r\n", "OK\r\n", 3000, 10) == Success);
	else errorLog(1);

	if (AIR780_sendCommand("AT+CSQ\r\n", "OK\r\n", 3000, 10) == Success);
	else errorLog(1);
	HAL_Delay(100);

	if (AIR_sendCommandReceive2Keyword("AT+CPIN?\r\n", "READY","OK\r\n" ,3000, 10) == Success);
	else errorLog(1);
	HAL_Delay(100);

	if (AIR780_sendCommand("AT+COPS?\r\n", "OK\r\n", 3000, 10) == Success);
	else errorLog(1);
	HAL_Delay(100);

	if (AIR_sendCommandReceive2Keyword("AT+CREG?\r\n", ",1","OK\r\n", 3000, 10) == Success);	//本地SIM卡
	else if(AIR_sendCommandReceive2Keyword("AT+CREG?\r\n", ",5", "OK\r\n",3000, 10) == Success	);//漫游SIM卡
	else	errorLog(3);

	if (AIR780_sendCommand("AT+CMGF=1\r\n", "OK\r\n", 3000, 10) == Success);
	else errorLog(5);
	HAL_Delay(10);

	if (AIR780_sendCommand("AT+CSCS?\r\n", "OK\r\n", 3000, 10) == Success);
	else errorLog(5);
	HAL_Delay(10);
#if(CHINA_Send)
	if (AIR780_sendCommand("AT+CSMP=17,167,0,8\r\n", "OK\r\n", 3000, 10) == Success);
#elif(ENGLISH_Send)
	if (AIR780_sendCommand("AT+CSMP=17,167,0,0\r\n", "OK\r\n", 3000, 10) == Success);
#else
		#error "Please define AIR780_SEND as CHINA or ENGLISH!"
		#error "Please define AIR780_SEND as CHINA or ENGLISH!"
#endif
	else errorLog(6);
	HAL_Delay(10);
}

//==========================================================
//	函数名称：	Sys_Soft_Reset
//	函数功能：	stm32系统软件复位
//	入口参数：	无
//	返回参数：	无
//	说明：		  给SCB寄存器的AIRCR位写入特定值软件初始化
//==========================================================
void Sys_Soft_Reset(void)
{  
    SCB->AIRCR =0X05FA0000|(uint32_t)0x04;      
}

void errorLog(int num)
{
	Serial_Printf("ERROR%d\r\n",num);
//	while (1)
//	{
		if (AIR780_sendCommand("AT\r\n", "OK\r\n", 100, 10) == Success)
		{
			Sys_Soft_Reset();
		}
		HAL_Delay(200);
//	}
}

unsigned int AIR780_sendCommand(char *Command, char *Response, unsigned long Timeout, unsigned char Retry)
{
	unsigned char n;
	EPS_CLR_Buf();
	for (n = 0; n < Retry; n++)
	{
		AIR780_SEND(Command, strlen(Command)); 
		
		Time_Cont = 0;
		while (Time_Cont < Timeout)
		{
			HAL_Delay(100);
			Time_Cont += 100;
			if (strstr((const char*)AIR780_BUF, (const char*)Response) != NULL)
			{				
				EPS_CLR_Buf();
				return Success;
			}
			
		}
		Time_Cont = 0;
	}

		EPS_CLR_Buf();
		return Failure;
}


unsigned int AIR_sendCommandReceive2Keyword(char *Command, char *Response, char *Response2, unsigned long Timeout, unsigned char Retry)
{
	unsigned char n;
	EPS_CLR_Buf();
	for (n = 0; n < Retry; n++)
	{
		AIR780_SEND(Command, strlen(Command)); 

		
		Time_Cont = 0;
		while (Time_Cont < Timeout)
		{
			HAL_Delay(100);
			Time_Cont += 100;
			if (strstr((const char*)AIR780_BUF, (const char*)Response) != NULL  && strstr((const char*)AIR780_BUF, (const char*)Response2) != NULL)
			{				
				EPS_CLR_Buf();
				return Success;
			}
			
		}
		Time_Cont = 0;
	}

	EPS_CLR_Buf();
	return Failure;
}


void EPS_CLR_Buf(void)                           // 串口缓存清理
{
	memset(AIR780_BUF, 0, AIR780_BUFF_SIZE);      //清空
  AIR780_CNT = 0;                    
}



void sendMessage(char *number,char *msg,uint16_t len)
{
	char send_buf[40] = {0};
	memset(send_buf, 0, 40);    //清空
	strcpy(send_buf, "AT+CMGS=\"");
	strcat(send_buf, number);
	strcat(send_buf, "\"\r\n");
	if (AIR780_sendCommand(send_buf, ">", 3000, 10) == Success);
	else errorLog(7);
	HAL_Delay(100);
	if (AIR780_sendCommandHex(msg, 3000, 10,len) == Success);
	else errorLog(8);
	memset(send_buf, 0, 40);    //清空
	send_buf[0] = 0x1a;
	send_buf[1] = '\0';
	if (AIR780_sendCommand(send_buf, "OK\r\n", 10000, 30) == Success);
	else errorLog(9);
}

unsigned int AIR780_sendCommandHex(char *Command, unsigned long Timeout, unsigned char Retry,uint16_t Len)
{
	unsigned char n;
	unsigned char dat = 0,dat1 = 0,dat_hex = 0;
	
	EPS_CLR_Buf();
	
	for (n = 0; n < Retry; n++)
	{
		char send_buff[500] = {0};
		memset(send_buff, 0, 500);    //清空 
			
		for(int i = 0 ; i < Len ;i++)
		{
			
			if(i%2==0)
			{
				dat = nibble2c(Command[i]);	//获取奇数位的数据
			}
				
			if(i%2==1)
			{
				dat1 = nibble2c(Command[i]);	//获取偶数位的数据

				dat_hex = hex2c(dat,dat1);	//汇总成一个HEX数据	

				send_buff[i/2]=dat_hex;	//拼接到send_buf，等待发送
			}
					
		}

		AIR780_SEND((uint8_t *)send_buff, Len/2);
		Time_Cont = 0;
		while (Time_Cont < Timeout)
		{
			HAL_Delay(100);
			Time_Cont += 100;
			if (strstr((const char*)AIR780_BUF, (const char*)send_buff) != NULL)
			{				

				EPS_CLR_Buf();
				return Success;
			}
			
		}
		Time_Cont = 0;
	}

	EPS_CLR_Buf();
	return Failure;
}

unsigned char nibble2c(unsigned char c)
{
   if ((c>='0') && (c<='9'))
      return c-'0' ;
   if ((c>='A') && (c<='F'))
      return c+10-'A' ;
   if ((c>='a') && (c<='a'))
      return c+10-'a' ;
   return 0 ;
}

unsigned char hex2c(unsigned char c1, unsigned char c2)
{
   if((int)c1>= 0)
     return c1*16 + c2 ;
   return 0 ;
}
/***************************************************************/
DynamicUnicodeMessage msg;//定义全局变量，开辟存储单元
void AIR780E_senddata(void) 
{  
  
    initMessage(&msg);
    
    uint16_t keyBuf[MAX_KEY_LEN];
    uint16_t valueBuf[MAX_VALUE_LEN];
	  uint16_t sym[MAX_VALUE_LEN];


			hexStrToUnicode(adxText, keyBuf);
			addField1(&msg, keyBuf);

		hexStrToUnicode(KEY_LONGITUDE, keyBuf);
		floatToUnicode(longitude, 6 ,valueBuf);
		addField(&msg, keyBuf, valueBuf);
		hexStrToUnicode(KEY_LATITUDE, keyBuf);
		floatToUnicode(latitude, 6 ,valueBuf);
		addField(&msg, keyBuf, valueBuf);
	
//    // 添加纬度字段
//    hexStrToUnicode(KEY_LONGITUDE, keyBuf);
//    floatToUnicode(108.7786542f, 7, valueBuf);
//		addField(&msg, keyBuf, valueBuf);
//	
//    // 添加纬度字段
//    hexStrToUnicode(KEY_LATITUDE, keyBuf);
//    floatToUnicode(23.7786543f, 7, valueBuf);
//		addField(&msg, keyBuf, valueBuf);

//	  // 添加粉尘字段
//    hexStrToUnicode(KEY_DUST, keyBuf);
//    floatToUnicode(17.7f, 1, valueBuf);
//		addField(&msg, keyBuf, valueBuf);
//	
//    // 添加温度字段
//    hexStrToUnicode(KEY_TEMPERATURE, keyBuf);
//    floatToUnicode(25.5f, 1, valueBuf);
//		addField(&msg, keyBuf, valueBuf);
		
//		// 添加心率字段
//		hexStrToUnicode(KEY_HRAVG, keyBuf);
//		numberToUnicode(hrAvg, valueBuf);
//		addField(&msg, keyBuf, valueBuf);
//		
//		// 添加血氧字段
//		hexStrToUnicode(KEY_SPO, keyBuf);
//		numberToUnicode(spo2Avg, valueBuf);
//		addField(&msg, keyBuf, valueBuf);
		
//		// 添加体温字段
//		hexStrToUnicode(KEY_TEMPERATURE, keyBuf);
//		numberToUnicode(temperature, valueBuf);
//		addField(&msg, keyBuf, valueBuf);
//		// 添加湿度字段
//		hexStrToUnicode(KEY_HUMIDITY, keyBuf);
//		numberToUnicode(hum, valueBuf);
//		addField(&msg, keyBuf, valueBuf);
//		// 添加烟雾字段
//		hexStrToUnicode(KEY_SMOKE, keyBuf);
//		numberToUnicode(smoke, valueBuf);
//		addField(&msg, keyBuf, valueBuf);
    
    // 拼接消息
    if(assembleMessage(&msg) != SUCCESS)
		{
      return;
    }
    
    // 发送短信（替换为实际号码）
		  sendUnicodeSMS(phoneNumber, msg.finalBuffer,"0000");	
}

void initMessage(DynamicUnicodeMessage* msg) {
    if (msg == NULL) {
        while(1); // 触发调试断点
    }

    msg->fieldCount = 0;
    
    // 手动清零所有字段
    for (int i = 0; i < MAX_FIELDS; i++) {
        for (int j = 0; j < MAX_KEY_LEN; j++) {
            msg->dynamicFields[i].key[j] = 0;
        }
        for (int j = 0; j < MAX_VALUE_LEN; j++) {
            msg->dynamicFields[i].value[j] = 0;
        }
    }
    
    for (int i = 0; i < (MAX_KEY_LEN + MAX_VALUE_LEN) * MAX_FIELDS; i++) {
        msg->finalBuffer[i] = 0;
    }
}
/**
 * 设置纯文本前缀（新增函数）
 * @param text Unicode编码的文本，以0结尾
 */
void setMessagePrefix(DynamicUnicodeMessage* msg, const uint16_t* text) {
    uint32_t i = 0;
    while(i < 15 && text[i] != 0) { // 最多15个字符+1个结束符
        msg->prefix[i] = text[i];
        i++;
    }
    msg->prefix[i] = 0; // 确保以0结尾
}
/**
 * 将Hex字符串转换为Unicode数组
 */
void hexStrToUnicode(const char* hexStr, uint16_t* unicodeOut) 
{
    char temp[5] = {0};
    for(size_t i = 0, j = 0; i < strlen(hexStr); i += 4, j++) {
        strncpy(temp, hexStr + i, 4);
        unicodeOut[j] = (uint16_t)strtoul(temp, NULL, 16);
    }
    unicodeOut[strlen(hexStr)/4] = 0;
}

/**
 * 浮点数转Unicode字符串
 */
void floatToUnicode(float num, int precision, uint16_t* unicodeOut)
{
    char format[10];
    snprintf(format, sizeof(format), "%%.%df", precision);
    char temp[20];
    snprintf(temp, sizeof(temp), format, num);
    for(int i = 0; temp[i]; i++) {
        unicodeOut[i] = (uint16_t)temp[i];
    }
    unicodeOut[strlen(temp)] = 0;
}

/**
 * 整数转Unicode字符串
 */
void numberToUnicode(int number, uint16_t* unicodeOut) 
{
    char temp[20];
    snprintf(temp, sizeof(temp), "%d", number);
    for(int i = 0; temp[i]; i++) {
        unicodeOut[i] = (uint16_t)temp[i];
    }
    unicodeOut[strlen(temp)] = 0;
}
/**
 * 添加字段到消息
 * @return SUCCESS/FAILURE
 */
int addField1(DynamicUnicodeMessage* msg, const uint16_t* fieldKey) 
{
    if(msg->fieldCount >= MAX_FIELDS) return FAILURE;
    
    // 拷贝字段名
    uint32_t i = 0;
    while(i < MAX_KEY_LEN-1 && fieldKey[i] != 0) {
        msg->dynamicFields[msg->fieldCount].key[i] = fieldKey[i];
        i++;
    }
    msg->dynamicFields[msg->fieldCount].key[i] = 0;    
    msg->fieldCount++;
    return SUCCESS;
}

int addField(DynamicUnicodeMessage* msg, const uint16_t* fieldKey, const uint16_t* fieldValue) 
{
    if(msg->fieldCount >= MAX_FIELDS) 
        return FAILURE;

    // 拷贝字段名
    uint32_t i = 0;
    while(i < MAX_KEY_LEN-1 && fieldKey[i] != 0) {
        msg->dynamicFields[msg->fieldCount].key[i] = fieldKey[i];
        i++;
    }
    msg->dynamicFields[msg->fieldCount].key[i] = 0; // 确保以0结尾

    // 拷贝字段值
    i = 0;
    while(i < MAX_VALUE_LEN-1 && fieldValue[i] != 0) {
        msg->dynamicFields[msg->fieldCount].value[i] = fieldValue[i];
        i++;
    }
    msg->dynamicFields[msg->fieldCount].value[i] = 0;

    // 更新总长度（键长度 + 值长度 + 分隔符等，按实际协议计算）
    msg->totalLength += (i + 1); // 示例：简单累加

    msg->fieldCount++;
    return SUCCESS;
}
int addField2(DynamicUnicodeMessage* msg, const uint16_t* fieldKey, const uint16_t* fieldValue, const uint16_t* fieldsym) 
{
    if(msg->fieldCount >= MAX_FIELDS) 
        return FAILURE;

    // 检查键/值是否为空
    if(fieldKey[0] == 0 || fieldValue[0] == 0|| fieldsym[0] == 0) 
        return FAILURE;

    // 拷贝字段名
    uint32_t i = 0;
    while(i < MAX_KEY_LEN-1 && fieldKey[i] != 0) {
        msg->dynamicFields[msg->fieldCount].key[i] = fieldKey[i];
        i++;
    }
    msg->dynamicFields[msg->fieldCount].key[i] = 0; // 确保以0结尾

    // 拷贝字段值
    i = 0;
    while(i < MAX_VALUE_LEN-1 && fieldValue[i] != 0) {
        msg->dynamicFields[msg->fieldCount].value[i] = fieldValue[i];
        i++;
    }
    msg->dynamicFields[msg->fieldCount].value[i] = 0;
		 i = 0;
    while(i < MAX_VALUE_LEN-1 && fieldsym[i] != 0) {
        msg->dynamicFields[msg->fieldCount].sym[i] = fieldsym[i];
        i++;
    }
    msg->dynamicFields[msg->fieldCount].sym[i] = 0;

    // 更新总长度（键长度 + 值长度 + 分隔符等，按实际协议计算）
    msg->totalLength += (i + 2); // 示例：简单累加

    msg->fieldCount++;
    return SUCCESS;
}
/**
 * 拼接所有字段为最终消息
 * @return SUCCESS/FAILURE（失败原因为消息过长）
 */
int assembleMessage(DynamicUnicodeMessage* msg) 
{
    uint16_t* p = msg->finalBuffer;
    int charCount = 0;
     
    // 1. 先添加前缀文本（新增部分）
    if(msg->prefix[0] != 0) {
        for(uint32_t i = 0; msg->prefix[i]; i++) {
            if(++charCount > MAX_SMS_LEN) return FAILURE;
            *p++ = msg->prefix[i];
        }
        
        // 添加分隔符
        if((charCount += 3) > MAX_SMS_LEN) return FAILURE;
        *p++ = ' '; *p++ = '|'; *p++ = ' ';
    }
	
    for(uint8_t f = 0; f < msg->fieldCount; f++) {
        // 添加字段名
        for(uint32_t i = 0; msg->dynamicFields[f].key[i]; i++) {
            if(++charCount > MAX_SMS_LEN) return FAILURE;
            *p++ = msg->dynamicFields[f].key[i];
        }       
        // 添加字段值
        for(uint32_t i = 0; msg->dynamicFields[f].value[i]; i++) {
            if(++charCount > MAX_SMS_LEN) return FAILURE;
            *p++ = msg->dynamicFields[f].value[i];
        }
				// 添加单位符号
				 for(uint32_t i = 0; msg->dynamicFields[f].sym[i]; i++) {
            if(++charCount > MAX_SMS_LEN) return FAILURE;
            *p++ = msg->dynamicFields[f].sym[i];
        }
        
        // 添加字段分隔符(最后一个字段不加)
        if(f < msg->fieldCount - 1) {
            if((charCount += 3) > MAX_SMS_LEN) return FAILURE;
            *p++ = ' '; *p++ = '|'; *p++ = ' ';
        }
    }
    *p = 0; // 终止符
    return SUCCESS;
}

/**
 * @brief 发送Unicode短信
 * @param number     目标手机号
 * @param unicodeMsg Unicode字符串（UTF-16，以0x0000结尾）
 * @param endMarker  自定义结束符（如 "FFFF"），NULL表示默认"0000"
 */
void sendUnicodeSMS(char* number, const uint16_t* unicodeMsg, const char* endMarker) 
{
//    #define MAX_UCS2_HEX_LEN 128  // 根据实际需要调整
//    #define MAX_SMS_LEN 64
    
    char hexString[MAX_UCS2_HEX_LEN * 2 + 5] = {0}; // 预留结束符空间
    int hexPos = 0;
    int charCount = 0;  // Unicode字符计数
    int i;
    const char* actualEnd;
    int finalLength = 0; // 新增：最终要发送的长度

    // 1. 设置默认结束符
    actualEnd = (endMarker != NULL) ? endMarker : "0000";

    // 2. Unicode转HEX字符串
    for (i = 0; unicodeMsg[i] && i < MAX_SMS_LEN; i++) {
        if (hexPos + 4 >= sizeof(hexString)) break;
        sprintf(&hexString[hexPos], "%04X", unicodeMsg[i]);
        hexPos += 4;
        charCount++;
    }

    // 3. 添加结束符并记录最终长度
    if (hexPos + strlen(actualEnd) < sizeof(hexString)) {
        strcpy(&hexString[hexPos], actualEnd);
        finalLength = hexPos + (int)strlen(actualEnd); // 计算总长度
    } else {
        finalLength = hexPos; // 安全回退
    }

    
     sendMessage(number, hexString, finalLength); // 修改后的sendMessage接口

}


uint16_t ARO,BRO,CRO;
void AIR780_Receivedata(void) 
{
		  if(AIR780_WaitRecive() == REV_OK)
		{
			if(ReceiveData("cx") != NULL)
			{
				ARO++;
			}
			else if(ReceiveData("open") != NULL)
			{
				BRO++;
			}	
			else if(ReceiveData("close") != NULL)
			{
				CRO++;
			}	
			EPS_CLR_Buf();//清除缓存
		}
}	



_Bool AIR780_WaitRecive(void)
{
	if(AIR780_CNT == 0) 							//如果接收计数为0 则说明没有处于接收数据中，所以直接跳出，结束函数
		return REV_WAIT;
		
	if(AIR780_CNT == AIR780E_cntPre)				//如果上一次的值和这次相同，则说明接收完毕
	{
		AIR780_CNT = 0;							//清0接收计数
			
		return REV_OK;								//返回接收完成标志
	}
		
	AIR780E_cntPre = AIR780_CNT;					//置为相同
	
	return REV_WAIT;								//返回接收未完成标志
}

u16 ReceiveData(const char *name)
{
//	char *str1 = 0, i;
//	int setValue = 0;
//	char setvalue[3] = {0};
	if(strstr((char *)AIR780_BUF,name)!=NULL)
	{
//		BEEP = 1;
//		Delay_ms(50);
//		BEEP = 0;
		
		return 1;

	}
	return NULL;
}

void test_AIR780(void)
{
	initair780();//初始化
	while(1)
	{
		AIR780E_senddata();//发送
		AIR780_Receivedata();//接收
	}
	
}	