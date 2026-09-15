#ifndef __ATGM336H_H
#define __ATGM336H_H
#include "string.h"

void GPS_Init(void);
void parseGpsBuffer(void);
void clrStruct(void);
void GetGpsData(void);

//定义数组长度
#define GPS_Buffer_Length 				80
#define UTCTime_Length 						11
#define latitude_Length 					11
#define N_S_Length 								2
#define longitude_Length 					12
#define E_W_Length 								2 

typedef struct SaveData 
{
	char GPS_Buffer[GPS_Buffer_Length];
	char isGetData;											//是否获取到GPS数据
	char isParseData;										//是否解析完成
	char UTCTime[UTCTime_Length];				//UTC时间
	char latitude[latitude_Length];			//纬度
	char N_S[N_S_Length];								//N/S
	char longitude[longitude_Length];		//经度
	char E_W[E_W_Length];								//E/W
	char velocity[UTCTime_Length];			//速度
	char isUsefull;											//定位信息是否有效
} _SaveData;



typedef struct MyData 
{
	int hour;													//时间
	int minu;													//时间
	int sec;													//时间
	float latitude;										//纬度
	float longitude;									//经度
	float velocity;										//速度
} _MyData;




void errorLogGPS(int num);
void parseGpsBuffer(void);
void GPS_Init(void);
void clrStruct(void);
void GetGpsData(void);



extern _MyData My_Data;
extern _SaveData Save_Data;//GPS寄存器声明
#endif


