#include "main.h"
#include "ATGM336H.h"

_SaveData Save_Data;
_MyData My_Data;

void errorLogGPS(int num)
{
	
//	while (1)
//	{
//	  	printf("ERROR%d\r\n",num);
//	}
}

void parseGpsBuffer(void)
{
	char *subString;
	char *subStringNext;
	char i = 0;
	if (Save_Data.isGetData)
	{
		Save_Data.isGetData = false;
		
		for (i = 0 ; i <= 7 ; i++)
		{
			if (i == 0)
			{
				if ((subString = strstr(Save_Data.GPS_Buffer, ",")) == NULL)
					errorLogGPS(1);	//解析错误
			}
			else
			{
				subString++;
				if ((subStringNext = strstr(subString, ",")) != NULL)
				{
					char usefullBuffer[2]; 
					switch(i)
					{
						case 1:memcpy(Save_Data.UTCTime, subString, subStringNext - subString);break;	//获取UTC时间
						case 2:memcpy(usefullBuffer, subString, subStringNext - subString);break;	//获取UTC时间
						case 3:memcpy(Save_Data.latitude, subString, subStringNext - subString);break;	//获取纬度信息
						case 4:memcpy(Save_Data.N_S, subString, subStringNext - subString);break;	//获取N/S
						case 5:memcpy(Save_Data.longitude, subString, subStringNext - subString);break;	//获取经度信息
						case 6:memcpy(Save_Data.E_W, subString, subStringNext - subString);break;	//获取E/W
						case 7:memcpy(Save_Data.velocity, subString, subStringNext - subString);break;	//获取速度信息

						default:break;
					}
					subString = subStringNext;
					Save_Data.isParseData = true;
					if(usefullBuffer[0] == 'A')
						Save_Data.isUsefull = true;
					else if(usefullBuffer[0] == 'V')
						Save_Data.isUsefull = false;
				}
			}
		}
	}
}

void GPS_Init(void)
{
	clrStruct();
}

void clrStruct(void)
{
	Save_Data.isGetData = false;
	Save_Data.isParseData = false;
	Save_Data.isUsefull = false;
	memset(Save_Data.GPS_Buffer, 0, GPS_Buffer_Length);      //清空
	memset(Save_Data.UTCTime, 0, UTCTime_Length);
	memset(Save_Data.latitude, 0, latitude_Length);
	memset(Save_Data.N_S, 0, N_S_Length);
	memset(Save_Data.longitude, 0, longitude_Length);
	memset(Save_Data.E_W, 0, E_W_Length);
	
}
float longitude,latitude,velocity;
void GetGpsData(void)
{

	u16 tempData;

	parseGpsBuffer();
	//获取时间
	if(strlen(Save_Data.UTCTime) >= 5)
	{
		My_Data.hour = atoi(Save_Data.UTCTime) / 10000;
		My_Data.minu = (atoi(Save_Data.UTCTime) / 100) % 100;
		My_Data.sec = atoi(Save_Data.UTCTime) % 100;
		
	}
//	if(Save_Data.isUsefull)
//	{
		//转换获取经度
		longitude = strtod(Save_Data.longitude,NULL);
		tempData = (u16)longitude / 100;
		My_Data.longitude = (float)tempData + (longitude - (float)tempData * 100) / 60;
		//转换获取纬度
		latitude = strtod(Save_Data.latitude,NULL);
		tempData = (u16)latitude / 100;
		My_Data.latitude = (float)tempData + (latitude - (float)tempData * 100) / 60;
		//获取速度:km/h
		velocity = strtod(Save_Data.velocity,NULL)*1.852;
		My_Data.velocity = velocity;
//	}
}

