#ifndef _AIR780_H_
#define _AIR780_H_

#include "main.h"

#define REV_OK 	  0
#define REV_WAIT  1

/*常量定义*/
#define MAX_FIELDS        10      // 最大字段数
#define MAX_KEY_LEN       16      // 字段名最大长度(Unicode字符数)
#define MAX_VALUE_LEN     32      // 字段值最大长度(Unicode字符数)
#define MAX_SMS_LEN       70      // UCS-2短信最大字符数(140字节)
#define MAX_UCS2_HEX_LEN  140     // 最大Hex长度(70字符*4)

#define SUCCESS          1
#define FAILURE          0

// 预定义中文关键词Unicode编码（去掉空格）
#define KEY_LONGITUDE   "7ECF5EA6"  // 纬度
#define KEY_LATITUDE    "7EAC5EA6"  // 纬度
#define KEY_TEMPERATURE "4F536E29"  // 体温
#define KEY_tempERATURE "6E295EA6003A"  //温度
#define KEY_HUMIDITY    "6E7F5EA6003A"  // 湿度
#define KEY_DENSITY     "5BC65EA6"  // 密度
#define KEY_DUST        "7C895C18"  // 粉尘
#define KEY_HRAVG       "5FC37387"  // 心率
#define KEY_SPO         "88406C27"  // 血氧
#define KEY_SMOKE       "70DF96FE003A"  // 烟雾
#define KEY_alcoholERATURE 			"91527CBE6D535EA6" // 酒精浓度								 
#define KEY_PPM 			"5F53524D4E8C6C27531678B36D535EA64E3AFF1A  " // 当前CO浓度为：
 
#define hravgText       "5FC373875F025E38"  // 心率异常！
#define spoText         "88406C275F025E38"  // 血氧异常！
#define tempText        "4F536E295F025E38"  // 体温异常！
#define TempText        "6E295EA65F025E380021"  // 温度异常！
#define humText        	"6E7F5EA65F025E380021"  // 湿度异常！
#define smokeText       "70DF96FE5F025E380021"  // 烟雾异常！
#define PPMText     	  "4E8C6C27531678B35F025E38 "  // CO2异常！

#define Boy							"76F24EBA64545012FF0C8BF76CE8610FFF01"	//摔倒，请注意！
#define hongwaiText     "6709964C751F4EBA002C8BF76CE8610F0021" //有陌生人请注意
#define fireText        "53D1751F706B707E" //发生火灾

#define alcoholText       "8BF752FF91529A7EFF01"  // 请勿酒驾！

#define qtText       "0025 "  // %
#define teText       "2103  "  // ℃
#define alText       "006D0067002F006D006C"  // mg/ml
#define PPBText      "006D0067002F006D005E0033"  // mg/m^3
//// 消息结构体
//typedef struct __attribute__((aligned(4))) {
//    struct {
//        uint16_t key[MAX_KEY_LEN] 		__attribute__((aligned(4)));
//        uint16_t value[MAX_VALUE_LEN] __attribute__((aligned(4)));
//    } dynamicFields[MAX_FIELDS];
//    uint8_t fieldCount;
//		
//		uint16_t totalLength;  // 新增：记录总长度（单位：uint16_t）
//    uint16_t finalBuffer[(MAX_KEY_LEN + MAX_VALUE_LEN) * MAX_FIELDS];
//} DynamicUnicodeMessage;

// 在结构体最后添加一个前缀缓冲区
typedef struct __attribute__((aligned(4))) {
    struct {
        uint16_t key[MAX_KEY_LEN]     __attribute__((aligned(4)));
        uint16_t value[MAX_VALUE_LEN] __attribute__((aligned(4)));
			  uint16_t sym[MAX_VALUE_LEN] __attribute__((aligned(4)));
    } dynamicFields[MAX_FIELDS];
    uint8_t fieldCount;
    
    uint16_t totalLength;
    uint16_t finalBuffer[(MAX_KEY_LEN + MAX_VALUE_LEN) * MAX_FIELDS];
    uint16_t prefix[16]; // 新增：纯文本前缀缓冲区（16个汉字足够）
} DynamicUnicodeMessage;

#define Success 1U
#define Failure 0U

#define	USART1_AIR      ON
#define	USART2_AIR      OFF




#define  CHINA_Send                      			ON 		//中文发送
#define  ENGLISH_Send                      		OFF   //英文发送






void initair780(void);
void Sys_Soft_Reset(void);
void errorLog(int num);

unsigned int AIR780_sendCommand(char *Command, char *Response, unsigned long Timeout, unsigned char Retry);
unsigned int AIR780_sendCommandHex(char *Command, unsigned long Timeout, unsigned char Retry,uint16_t Len);
unsigned int AIR_sendCommandReceive2Keyword(char *Command, char *Response, char *Response2, unsigned long Timeout, unsigned char Retry);
unsigned char nibble2c(unsigned char c);
unsigned char hex2c(unsigned char c1, unsigned char c2);
void EPS_CLR_Buf(void);  
void sendMessage(char *number,char *msg,uint16_t len);
// 核心功能
void AIR780E_senddata(void); 
void initMessage(DynamicUnicodeMessage* msg);
// 转换工具
void hexStrToUnicode(const char* hexStr, uint16_t* unicodeOut);
void floatToUnicode(float num, int precision, uint16_t* unicodeOut);
void numberToUnicode(int number, uint16_t* unicodeOut);
// 组合
int addField(DynamicUnicodeMessage* msg, const uint16_t* fieldKey, const uint16_t* fieldValue);//文字加数字
int addField1(DynamicUnicodeMessage* msg, const uint16_t* fieldKey);//纯文字
int addField2(DynamicUnicodeMessage* msg, const uint16_t* fieldKey, const uint16_t* fieldValue, const uint16_t* fieldsym);//文字加数字加单位
int assembleMessage(DynamicUnicodeMessage* msg);
void sendUnicodeSMS(char* number, const uint16_t* unicodeMsg, const char* endMarker);  
void setMessagePrefix(DynamicUnicodeMessage* msg, const uint16_t* text);
//接收
void AIR780_Receivedata(void);
_Bool AIR780_WaitRecive(void);

uint16_t ReceiveData(const char *name);

#endif









