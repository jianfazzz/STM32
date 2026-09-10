#include "ds18b20.h"
#include "main.h"
/*输出的值除以10得到0.1的值*/

void OutConfig(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	
 __HAL_RCC_GPIOA_CLK_ENABLE();

		GPIO_InitStruct.Pin = BS18B20_GPIO_DATA;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_PULLUP;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
		HAL_GPIO_Init(BS18B20_GPIO_PORT, &GPIO_InitStruct);
}


void InConfig(void)
{
		GPIO_InitTypeDef GPIO_InitStruct = {0};
	
		GPIO_InitStruct.Pin = BS18B20_GPIO_DATA;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
		HAL_GPIO_Init(BS18B20_GPIO_PORT, &GPIO_InitStruct);
		
}

//复位DS18B20
	void DS18B20_Rst(void)	   
{                 
//OutConfig();   //设置为输出
	OutConfig();
	DS18B20_DQ_OUT(Lo);
	delay_us(750);      //拉低750us
	DS18B20_DQ_OUT(Hi);
	delay_us(10);       //15US
}

//等待DS18B20的回应
//返回1:未检测到DS18B20的存在
//返回0:存在
u8 DS18B20_Check(void) 	   
{   
	u8 retry=0;

	InConfig();
    while (DS18B20_DQ_IN&&retry<200)
	{
		retry++;
		delay_us(1);
	};	 
	if(retry>=200)return 1;
	else retry=0;
    while (!DS18B20_DQ_IN&&retry<240)
	{
		retry++;
		delay_us(1);
	};
	if(retry>=240)return 1;	    
	return 0;
}

//从DS18B20读取一个位
//返回值：1/0
u8 DS18B20_Read_Bit(void) 
{
	u8 data;
//	DS18B20_IO_OUT();   //设置为输出
	OutConfig();
	DS18B20_DQ_OUT(Lo); 
	delay_us(2);
	DS18B20_DQ_OUT(Hi); 
//	DS18B20_IO_IN();    //设置为输入
	InConfig();
	delay_us(5);
	if(DS18B20_DQ_IN)data=1;
	else data=0;	 
	delay_us(50);           
	return data;
}

//从DS18B20读取一个字节
//返回值：读到的数据
u8 DS18B20_Read_Byte(void)   
{        
	u8 i,j,dat;
	dat=0;
	for (i=1;i<=8;i++) 
	{
        j=DS18B20_Read_Bit();
        dat=(j<<7)|(dat>>1);
    }						    
	return dat;
}

//写一个字节到DS18B20
//dat：要写入的字节
void DS18B20_Write_Byte(u8 dat)     
 {             
    u8 j;
    u8 testb;
//  DS18B20_IO_OUT();     //设置为输出
	  OutConfig();
    for (j=1;j<=8;j++) 
	{
        testb=dat&0x01;
        dat=dat>>1;
        if(testb)       // 写1
        {
					
            DS18B20_DQ_OUT(Lo); 
            delay_us(2);                            
            DS18B20_DQ_OUT(Hi); 
            delay_us(60);             
        }
        else            //写0
        {
            DS18B20_DQ_OUT(Lo); 
            delay_us(60);             
            DS18B20_DQ_OUT(Hi); 
            delay_us(2);                          
        }
    }
}
 
//开始温度转换
void DS18B20_Start(void)
{   						               
    DS18B20_Rst();	   
    DS18B20_Check();	 
    DS18B20_Write_Byte(0xcc);// skip rom
    DS18B20_Write_Byte(0x44);// convert
}

//初始化DS18B20的IO口 DQ 同时检测DS的存在
//返回1:不存在
//返回0:存在    	 
u8 DS18B20_Init(void)
{
	GPIO_InitTypeDef GPIO_Initure;
    __HAL_RCC_GPIOA_CLK_ENABLE();			//开启GPIOA时钟
	
    GPIO_Initure.Pin=BS18B20_GPIO_DATA;      //PA0
    GPIO_Initure.Mode=GPIO_MODE_OUTPUT_OD;  //推挽输出
    GPIO_Initure.Pull=GPIO_PULLUP;          //上拉
    GPIO_Initure.Speed=GPIO_SPEED_FREQ_HIGH;//高速
    HAL_GPIO_Init(BS18B20_GPIO_PORT,&GPIO_Initure);     //初始化
 
	DS18B20_Rst();
	return DS18B20_Check();
}

//从ds18b20得到温度值
//精度：0.1C
//返回值：温度值 （-550~1250） 
double textemp;
uint8_t Gao_H;
uint8_t DIN_L;
short DS18B20_Get_Temp(void)
{
    u8 temp;
    u8 TL,TH;
    short tem;
    DS18B20_Start();           // 开始转换 (发送0x44)
    delay_ms(750);             // 等待转换完成 (12位分辨率最长750ms)
    
    DS18B20_Rst();
    DS18B20_Check();	 
    DS18B20_Write_Byte(0xcc);   // skip rom
    DS18B20_Write_Byte(0xbe);   // convert	    
   DIN_L = TL=DS18B20_Read_Byte();     // LSB   
   Gao_H = TH=DS18B20_Read_Byte();     // MSB   
    if(TH>7)
    {
        TH=~TH;
        TL=~TL; 
        temp=0;				//温度为负  
    }else temp=1;			//温度为正	  	  
    tem=TH; 					//获得高八位
    tem<<=8;    
    tem+=TL;					//获得底八位
		textemp= tem;
    tem=(double)tem*0.625;//转换   
		
	if(temp)return tem; //返回温度值
	else return -tem;    
}

//		/*温度上电85，替换ds18b20.c*/
//	  uint8_t	temperature = DS18B20_Get_Temp()/10;
//	  sprintf(display,"T:%02d",temperature);
//		OLED_ShowStr(0, 0,(uint8_t *)display, 2,0);
//		OLED_ShowCentigrade(32,0);	
