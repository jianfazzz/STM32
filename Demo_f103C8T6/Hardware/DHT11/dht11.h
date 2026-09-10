#ifndef _DHT11_H_
#define _DHT11_H_

#include "main.h"


typedef struct {
    void 		(*dataHi)(void);
    void 		(*dataLo)(void);
    uint8_t (*dataIn)(void);
} DHT11_DeviceTypeDef;


#define DHT11_DEV1_GPIO_PORT     GPIOB
#define DHT11_DEV1_GPIO_PIN      GPIO_PIN_11
#define DHT11_DEV1_CLK_ENABLE()  __HAL_RCC_GPIOB_CLK_ENABLE()

//#define DHT11_DEV2_GPIO_PORT     GPIOB
//#define DHT11_DEV2_GPIO_PIN      GPIO_PIN_14
//#define DHT11_DEV2_CLK_ENABLE()  __HAL_RCC_GPIOC_CLK_ENABLE()

//#define DHT11_DEV3_GPIO_PORT     GPIOC
//#define DHT11_DEV3_GPIO_PIN      GPIO_PIN_15
//#define DHT11_DEV3_CLK_ENABLE()  __HAL_RCC_GPIOC_CLK_ENABLE()


void DHT11_GlobalInit(void);
uint8_t DHT11_Init(DHT11_DeviceTypeDef *dev);
uint8_t DHT11_ReadData(DHT11_DeviceTypeDef *dev, uint8_t *temp, uint8_t *humi);
void DHT11_Test(void);


extern DHT11_DeviceTypeDef dht11_dev1;
#endif