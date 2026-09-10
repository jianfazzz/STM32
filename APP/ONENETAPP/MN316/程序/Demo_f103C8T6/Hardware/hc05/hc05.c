#include "main.h"
#include "hc05.h"


unsigned short HC05_Rx1CounterPre = 0;

u16 timeCount1 = 0;
bool usart_send_flag=0;


void UsartSendReceiveData(void)   //串口发送接收数据
{
	char SEND_BUF[200];
	int  setValue=0;
	
	timeCount1 ++; 
	if(timeCount1 >= 5)
	{
		timeCount1 = 0;
		usart_send_flag = 1;
	}
	
	if(HC05_WaitRecive() == REV_OK)
	{
//		setValue = ReceiveData___("tdsMax:");
//		if(setValue != NULL)
//		{
//			tdsMax = setValue;
//		}
//		setValue = ReceiveData___("phMax:");
//		if(setValue != NULL)
//		{
//			phMax = (float)setValue/10;
//		}
//		setValue = ReceiveData___("phMin:");
//		if(setValue != NULL)
//		{
//			phMin = (float)setValue/10;
//		}
	
		HC056_Clear();//清除缓存
	}

	/* 蓝牙发送数据 */
	if(usart_send_flag==1)
	{
		usart_send_flag = 0;
		
		sprintf(SEND_BUF,"temp%d.%d.%d.%d             "
		,num1,num2,num3,num4);
		
		HC05_SEND((u8 *)SEND_BUF,strlen(SEND_BUF));
		HC056_Clear();//清除缓存
	}
}

//==========================================================
//	函数名称：	HC05_Init
//
//	函数功能：	初始化HC05蓝牙模块
//
//	入口参数：	无
//
//	返回参数：	无
//
//	说明：		
//==========================================================
void HC05_Init(void)
{
	
}

//==========================================================
//	函数名称：	HC056_Clear
//
//	函数功能：	清空缓存
//
//	入口参数：	无
//
//	返回参数：	无
//
//	说明：	
//==========================================================
void HC056_Clear(void)
{
	memset(HC05_BUF, 0, sizeof(HC05_BUF));
	HC05_RxCounter = 0;
}
//==========================================================
//	函数名称：	HC05_WaitRecive
//
//	函数功能：	等待接收完成
//
//	入口参数：	无
//
//	返回参数：	REV_OK-接收完成		REV_WAIT-接收超时未完成
//
//	说明：		循环调用检测是否接收完成
//==========================================================
_Bool HC05_WaitRecive(void)
{
	if(HC05_RxCounter == 0) 							//如果接收计数为0 则说明没有处于接收数据中，所以直接跳出，结束函数
		return REV_WAIT;
		
	if(HC05_RxCounter == HC05_Rx1CounterPre)				//如果上一次的值和这次相同，则说明接收完毕
	{
		HC05_RxCounter = 0;							//清0接收计数
			
		return REV_OK;								//返回接收完成标志
	}
		
	HC05_Rx1CounterPre = HC05_RxCounter;					//置为相同
	
	return REV_WAIT;								//返回接收未完成标志
}
//==========================================================
//	函数名称：	ReceiveData___
//
//	函数功能：	处理WiFi端接收到的数据
//
//	入口参数：	无
//
//	返回参数：	接收到的数据值
//
//	说明：name：发送端键值
//==========================================================
u16 ReceiveData___(const char *name)
{
	char *str1 = 0, i;
	int setValue = 0;
	char setvalue[3] = {0};
	if(strstr((char *)HC05_BUF,name)!=NULL)
	{
#if(0)		
		BEEP(Hi);
		delay_ms(50);
		BEEP(Lo);
#endif		
//		BEEP_DOING();
		str1 = strstr((char *)HC05_BUF,name);
		while (*str1 != ':')
		{
			str1 = str1 + 1;
			delay_ms(10);
		}
		str1 = str1 + 1;
		i = 0;
		while (*str1 >= '0' && *str1 <= '9')
		{
			setvalue[i] = *str1;
			i++;
			str1++;
			if (*str1 == '\r')
				break;
			delay_ms(10);
		}
		setvalue[i] = '\0'; // 加上结尾符
		setValue = atoi(setvalue);
		if (setValue >= 0 && setValue <= 999)
		{
			return setValue;
		}
		return NULL;
	}
	return NULL;
}

