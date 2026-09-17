#include "dht11.h"
#include "main.h"  // 确保有精确延时函数

/* 全局设备实例 */
DHT11_DeviceTypeDef dht11_dev1,dht11_dev2,dht11_dev3;

/*-----------------------------------------------*/
static void Dev1_DataHi(void) 
{
    HAL_GPIO_WritePin(DHT11_DEV1_GPIO_PORT, DHT11_DEV1_GPIO_PIN, GPIO_PIN_SET);
}

static void Dev1_DataLo(void) 
{
    HAL_GPIO_WritePin(DHT11_DEV1_GPIO_PORT, DHT11_DEV1_GPIO_PIN, GPIO_PIN_RESET);
}

static uint8_t Dev1_DataIn(void) 
{
    return HAL_GPIO_ReadPin(DHT11_DEV1_GPIO_PORT, DHT11_DEV1_GPIO_PIN);
}
///*-----------------------------------------------*/
//static void Dev2_DataHi(void) 
//{
//    HAL_GPIO_WritePin(DHT11_DEV2_GPIO_PORT, DHT11_DEV2_GPIO_PIN, GPIO_PIN_SET);
//}

//static void Dev2_DataLo(void) 
//{
//    HAL_GPIO_WritePin(DHT11_DEV2_GPIO_PORT, DHT11_DEV2_GPIO_PIN, GPIO_PIN_RESET);
//}

//static uint8_t Dev2_DataIn(void) 
//{
//    return HAL_GPIO_ReadPin(DHT11_DEV2_GPIO_PORT, DHT11_DEV2_GPIO_PIN);
//}
///*-----------------------------------------------*/
//static void Dev3_DataHi(void) 
//{
//    HAL_GPIO_WritePin(DHT11_DEV3_GPIO_PORT, DHT11_DEV3_GPIO_PIN, GPIO_PIN_SET);
//}

//static void Dev3_DataLo(void) 
//{
//    HAL_GPIO_WritePin(DHT11_DEV3_GPIO_PORT, DHT11_DEV3_GPIO_PIN, GPIO_PIN_RESET);
//}

//static uint8_t Dev3_DataIn(void) 
//{
//    return HAL_GPIO_ReadPin(DHT11_DEV3_GPIO_PORT, DHT11_DEV3_GPIO_PIN);
//}

/*-----------------------------------------------*/
static void DHT11_Reset(DHT11_DeviceTypeDef *dev) 
{
    dev->dataLo();
    delay_ms(20);   // 至少18ms低电平
    dev->dataHi();
    delay_us(30);   // 20-40us高电平
}

static uint8_t DHT11_Check(DHT11_DeviceTypeDef *dev)
{
    uint8_t retry = 0;
    
    // 等待80us低电平响应
    while (dev->dataIn() && retry < 100) {
        retry++;
        delay_us(1);
    }
    if (retry >= 100) return 1;
    
    retry = 0;
    // 等待80us高电平
    while (!dev->dataIn() && retry < 100) {
        retry++;
        delay_us(1);
    }
    return retry >= 100;
}

static uint8_t DHT11_ReadBit(DHT11_DeviceTypeDef *dev)
{
    uint8_t retry = 0;
    
    while (dev->dataIn() && retry < 100) {
        retry++;
        delay_us(1);
    }
    
    retry = 0;
    while (!dev->dataIn() && retry < 100) {
        retry++;
        delay_us(1);
    }
    
    delay_us(40);  // 关键延时
    return dev->dataIn();
}

static uint8_t DHT11_ReadByte(DHT11_DeviceTypeDef *dev)
{
    uint8_t i, data = 0;
    for (i = 0; i < 8; i++) {
        data <<= 1;
        data |= DHT11_ReadBit(dev);
    }
    return data;
}


void DHT11_GlobalInit(void)
{
    GPIO_InitTypeDef GPIO_InitStruct
   	= {
				.Mode = GPIO_MODE_OUTPUT_OD,
        .Pull = GPIO_PULLUP,
        .Speed = GPIO_SPEED_FREQ_MEDIUM
      };
    
    
    DHT11_DEV1_CLK_ENABLE();
		GPIO_InitStruct.Pin = DHT11_DEV1_GPIO_PIN;
    HAL_GPIO_Init(DHT11_DEV1_GPIO_PORT, &GPIO_InitStruct);
    
    dht11_dev1.dataHi = Dev1_DataHi;
    dht11_dev1.dataLo = Dev1_DataLo;
    dht11_dev1.dataIn = Dev1_DataIn;
    
    
    dht11_dev1.dataHi();
			
		    
//    DHT11_DEV2_CLK_ENABLE();
//		GPIO_InitStruct.Pin = DHT11_DEV2_GPIO_PIN;	
//    HAL_GPIO_Init(DHT11_DEV2_GPIO_PORT, &GPIO_InitStruct);
//    
//    dht11_dev2.dataHi = Dev2_DataHi;
//    dht11_dev2.dataLo = Dev2_DataLo;
//    dht11_dev2.dataIn = Dev2_DataIn;
//    
//    
//    dht11_dev2.dataHi();	
//	

//    DHT11_DEV3_CLK_ENABLE();
//		GPIO_InitStruct.Pin = DHT11_DEV3_GPIO_PIN;	
//    HAL_GPIO_Init(DHT11_DEV3_GPIO_PORT, &GPIO_InitStruct);
//    
//    dht11_dev3.dataHi = Dev3_DataHi;
//    dht11_dev3.dataLo = Dev3_DataLo;
//    dht11_dev3.dataIn = Dev3_DataIn;
//    
//    
//    dht11_dev3.dataHi();	
			
}

uint8_t DHT11_Init(DHT11_DeviceTypeDef *dev)
{
    if (dev == NULL) return 1;
    DHT11_Reset(dev);
    return DHT11_Check(dev);
}

uint8_t DHT11_ReadData(DHT11_DeviceTypeDef *dev, uint8_t *temp, uint8_t *humi)
{
    uint8_t buf[5], i;
    
    if (dev == NULL || temp == NULL || humi == NULL) return 2;
    
    DHT11_Reset(dev);
    
    if (DHT11_Check(dev) == 0) {
        for (i = 0; i < 5; i++) {
            buf[i] = DHT11_ReadByte(dev);
        }
        
        /* 校验和检查 */
        if ((buf[0] + buf[1] + buf[2] + buf[3]) == buf[4]) {
            *humi = buf[0];
            *temp = buf[2];
            return 0;
        }
    }
    return 1;
}



//测试
//#define MAX_DATA_POINTS 10
//uint8_t temp1_values[MAX_DATA_POINTS];
//uint8_t humi1_values[MAX_DATA_POINTS];
//uint8_t temp2_values[MAX_DATA_POINTS];
//uint8_t humi2_values[MAX_DATA_POINTS];
//uint8_t temp3_values[MAX_DATA_POINTS];
//uint8_t humi3_values[MAX_DATA_POINTS];
//uint8_t data_index = 0;

//void DHT11_Test(void) 
//{
//    /* 初始化所有设备 */
//    DHT11_GlobalInit();
//    
//    /* 检查设备初始化状态 */
//    uint8_t dev1_ready = (DHT11_Init(&dht11_dev1) == 0);
//    uint8_t dev2_ready = (DHT11_Init(&dht11_dev2) == 0);
//    uint8_t dev3_ready = (DHT11_Init(&dht11_dev3) == 0);
//    
//    if(dev1_ready || dev2_ready || dev3_ready) {
//        while (1) {
//            /* 设备1读取 */
//            if(dev1_ready) {
//                if(DHT11_ReadData(&dht11_dev1, &temp1_values[data_index], 
//                                 &humi1_values[data_index]) == 0) {              
//                }
//            }
//            
//            /* 设备2读取 */
//            if(dev2_ready) {
//                if(DHT11_ReadData(&dht11_dev2, &temp2_values[data_index],
//                                 &humi2_values[data_index]) == 0) {
//                
//                }
//            }
//            
//            /* 设备3读取 */
//            if(dev3_ready) {
//                if(DHT11_ReadData(&dht11_dev3, &temp3_values[data_index],
//                                 &humi3_values[data_index]) == 0) {
//                 
//                }
//            }
//            
//            /* 统一更新索引 */
//            data_index = (data_index + 1) % MAX_DATA_POINTS;
//            
//            HAL_Delay(2000); // 2秒采样间隔
//        }
//    } else {
//        while(1); // 卡住提示错误
//    }
//}

//void DHT11_Test(void) 
//{
//    DHT11_GlobalInit();
//    
//    if (DHT11_Init(&dht11_dev1) == 0) {
//        while (1) {
//            if (DHT11_ReadData(&dht11_dev1, &temp1_values[data_index], 
//                              &humi1_values[data_index]) == 0) {
//                data_index = (data_index + 1) % 10;
//            }
//												
//            HAL_Delay(2000);
//        }
//    }
//}
