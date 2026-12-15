#include "main.h"	
#include "as608.h"


uint8_t AS608_RECEICE_BUFFER[24];//指纹数据存储数组

//FINGERPRINT通信协议定义
uint8_t AS608_Pack_Head[6] = {0xEF,0x01,0xFF,0xFF,0xFF,0xFF};  									//协议包头
uint8_t AS608_Get_Img[6] = {0x01,0x00,0x03,0x01,0x00,0x05};    									//获得指纹图像
uint8_t FP_Search[11]= {0x01,0x0,0x08,0x04,0x01,0x00,0x00,0x03,0xA1,0x0,0xB2}; 		//搜索指纹搜索范围0 - 929
uint8_t FP_Img_To_Buffer1[7]= {0x01,0x0,0x04,0x02,0x01,0x0,0x08}; 							//将图像放入到BUFFER1
uint8_t FP_Img_To_Buffer2[7]= {0x01,0x0,0x04,0x02,0x02,0x0,0x09}; 							//将图像放入到BUFFER2
uint8_t FP_Reg_Model[6]= {0x01,0x0,0x03,0x05,0x0,0x09}; 												//将BUFFER1跟BUFFER2合成特征模版
uint8_t FP_Delet_All_Model[6]= {0x01,0x0,0x03,0x0d,0x00,0x11}; 									//删除指纹模块里所有的模版
uint8_t FP_Save_Finger[9]= {0x01,0x00,0x06,0x06,0x01,0x00,0x0B,0x00,0x19}; 			//将BUFFER1中的特征码存放到指定的位置
uint8_t FP_Delete_Model[10]= {0x01,0x00,0x07,0x0C,0x0,0x0,0x0,0x1,0x0,0x0}; 		//删除指定的模版

	    
//读出感应状态（有指纹按下时，输出高电平）
void GPIO_Sta_Init(void)
{   
		GPIO_InitTypeDef GPIO_InitStruct;
	
		AS608_GPIO_CLK_ENABLE();//时钟开启

		GPIO_InitStruct.Pin = AS608_GPIO_PIN;
		GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
		GPIO_InitStruct.Pull = GPIO_PULLDOWN;
		HAL_GPIO_Init(AS608_GPIO_PORT, &GPIO_InitStruct);
	
} 

uint8_t uart_recv(uint8_t *bufs, unsigned short timeout)//接收数据
{
    uint8_t i;
		unsigned short	RX_TimeOut;

    RX_TimeOut = timeout;
		
    do
    {
        delay_ms(1);
        if(RX_TimeOut > 0)		//超时计数
        {
            if(--RX_TimeOut == 0)//等待时间到
            {
                uint8_t ret;

                ret = AS608_CNT;//获取字节数
                if(AS608_CNT > 0)
                {
									  delay_ms(1);
									
                    for(i=0; i<AS608_CNT; i++)
                    {
                        *bufs = AS608_BUF[i];
                        bufs ++;
                    }
                }
                AS608_CNT = 0;
                return ret;//返回字节数，并跳出while
            }
        }
    }
    while(1);
}
 
/*------------------ FINGERPRINT命令字 --------------------------*/
//接收反馈数据缓冲
uint8_t  AS608_Receive_Data(void)
{
	  memset(AS608_RECEICE_BUFFER,0,24);//清空数据
    return uart_recv(AS608_RECEICE_BUFFER,500);
}

void AS608_Cmd_Send_Pack_Head(void) //发送包头
{
    AS608_SEND(AS608_Pack_Head,6);
}

//FINGERPRINT_获得指纹图像命令判断接收到的确认码,等于0指纹获取成功
uint8_t AS608_Cmd_Get_Img(void)
{
    AS608_Cmd_Send_Pack_Head(); //发送通信协议包头
    AS608_SEND(AS608_Get_Img,6);
    if (AS608_Receive_Data() > 0)
    {
        return AS608_RECEICE_BUFFER[9];
    }
    else
    {
        return 0xFE;
    }
}

//讲图像转换成特征码存放在Buffer1中
uint8_t  FINGERPRINT_Cmd_Img_To_Buffer1(void)
{
    AS608_Cmd_Send_Pack_Head(); //发送通信协议包头
    AS608_SEND(FP_Img_To_Buffer1,7);//发送命令 将图像转换成 特征码 存放在 CHAR_buffer1
    if (AS608_Receive_Data() > 0)
    {
        return AS608_RECEICE_BUFFER[9];
    }
    else
    {
        return 0xFE;
    }
}

//将图像转换成特征码存放在Buffer2中
uint8_t  FINGERPRINT_Cmd_Img_To_Buffer2(void)
{
    AS608_Cmd_Send_Pack_Head(); //发送通信协议包头
    AS608_SEND(FP_Img_To_Buffer2,7);
    if (AS608_Receive_Data() > 0)
    {
        return AS608_RECEICE_BUFFER[9];
    }
    else
    {
        return 0xFE;
    }
}

//将BUFFER1 跟 BUFFER2 中的特征码合并成指纹模版
uint8_t FINGERPRINT_Cmd_Reg_Model(void)
{
    AS608_Cmd_Send_Pack_Head(); //发送通信协议包头
    AS608_SEND(FP_Reg_Model,6);
    if (AS608_Receive_Data() > 0)
    {
        return AS608_RECEICE_BUFFER[9];
    }
    else
    {
        return 0xFE;
    }
}

//删除指纹模块里的所有指纹模版
uint8_t FINGERPRINT_Cmd_Delete_All_Model(void)
{
    AS608_Cmd_Send_Pack_Head(); //发送通信协议包头
    AS608_SEND(FP_Delet_All_Model,6);
    if (AS608_Receive_Data() > 0)
    {
        return AS608_RECEICE_BUFFER[9];
    }
    else
    {
        return 0xFE;
    }
}

//删除指纹模块里的指定指纹模版
void FINGERPRINT_Cmd_Delete_Model(unsigned short uiID_temp)
{
    unsigned short uiSum_temp = 0;
    uint8_t i;

    FP_Delete_Model[4]=(uiID_temp&0xFF00)>>8;
    FP_Delete_Model[5]=(uiID_temp&0x00FF);

    for(i=0; i<8; i++)
        uiSum_temp = uiSum_temp + FP_Delete_Model[i];

    FP_Delete_Model[8]=(uiSum_temp&0xFF00)>>8;
    FP_Delete_Model[9]=uiSum_temp&0xFF;


    AS608_Cmd_Send_Pack_Head(); //发送通信协议包头
    AS608_SEND(FP_Delete_Model,10);
}

//搜索全部用户999枚
unsigned short FINGERPRINT_Cmd_Search_Finger(void)
{
    AS608_Cmd_Send_Pack_Head(); //发送通信协议包头
    AS608_SEND(FP_Search,11);
    if (AS608_Receive_Data() > 0 && AS608_RECEICE_BUFFER[9] == 0)
    {
        return (AS608_RECEICE_BUFFER[10]*256 + AS608_RECEICE_BUFFER[11]);
    }
    else
    {
        return 0xFFFE;
    }
}

uint8_t FINGERPRINT_Cmd_Save_Finger(unsigned short storeID)
{
    unsigned short temp = 0;
    uint8_t i;

    FP_Save_Finger[5] =(storeID&0xFF00)>>8;
    FP_Save_Finger[6] = (storeID&0x00FF);

    for(i=0; i<7; i++) //计算校验和
        temp = temp + FP_Save_Finger[i];

    FP_Save_Finger[7]=(temp & 0xFF00) >> 8; //存放校验数据
    FP_Save_Finger[8]= temp & 0xFF;

    AS608_Cmd_Send_Pack_Head(); //发送通信协议包头

    AS608_SEND(FP_Save_Finger,9);
    if (AS608_Receive_Data() > 0)
    {
        return AS608_RECEICE_BUFFER[9];
    }
    else
    {
        return 0xFE;
    }
}

//返回指纹ID 0xFFFE错误
unsigned short AS608_Find_Fingerprint(void)
{
    if(AS608_Cmd_Get_Img() == 0)
    {
        delay_ms(100);
        if (FINGERPRINT_Cmd_Img_To_Buffer1() == 0)
        {
            return FINGERPRINT_Cmd_Search_Finger();
        }
    }
    return 0xFFFE;
}

//指纹添加新用户
unsigned short AS608_Add_Fingerprint(unsigned short ID)
{
    if(AS608_Cmd_Get_Img() == 0)
    {
        //delay_ms(100);
        if (FINGERPRINT_Cmd_Img_To_Buffer1() == 0)
        {
            if(AS608_Cmd_Get_Img() == 0)
            {
                //delay_ms(100);
                if (FINGERPRINT_Cmd_Img_To_Buffer2() == 0)
                {
                    if (FINGERPRINT_Cmd_Reg_Model() == 0)
                    {
                        return FINGERPRINT_Cmd_Save_Finger(ID) ;
                    }
                }
            }
        }
    }
    return 0xFFFE;
}
//u8 test_x;
//u8 test_y;
//void finger_ctrl(void)
//{
//    u8 ret;
//    if(PS_Sta == 1)//感应到有手指按上去
//		{
//				if (RegFingerprint == 1)//指纹录入
//				{
//						ret = AS608_Add_Fingerprint(user_id);//指纹添加新用户
//						if (ret== 0)
//						{
//								user_id ++;
//								if (user_id > 9)//最多录9个指纹
//										user_id = 0;
//										test_x++;
////							 display_user_id();//显示
////								BuzzerRingsNum(1);//蜂鸣器响
//						}
//				}
//				if (RegFingerprint ==0)
//				{
//						unsigned short ret_userid = 0;

//						ret_userid = AS608_Find_Fingerprint();//扫描指纹
//						if (ret_userid != 0xFFFE)//说明识别到指纹
//						{
////							OLED_ShowStr(0,3,(u8 *)"OPEN",2,0);  //显示开锁
//								RELAY(Hi); 								//继电器开启
////							RELAY_TIME = 15; 					//继电器开启15秒
////							pass = 1;									//密码正确标志
////							BuzzerRingsNum(2);				//提示音,响两声
//							test_y++;
//						}else{
//								BEEP_DOING();
//						}
//				}
//		}
//}