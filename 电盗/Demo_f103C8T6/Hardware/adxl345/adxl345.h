#ifndef __ADXL345_H
#define __ADXL345_H
#include "main.h"

#define	SlaveAddress   0xA6	  //定义器件在IIC总线中的从地址,根据ALT  ADDRESS地址引脚不同修改


// LCD控制引脚定义
#define IICADXL345_GPIO_PORT            	   GPIOB
#define IICADXL345_GPIO_SDA                  GPIO_PIN_5
#define IICADXL345_GPIO_PORT            	   GPIOB
#define IICADXL345_GPIO_SCL                  GPIO_PIN_6





void Init_ADXL345(void);
void test_adxl345(void);
void ADXL345_Get_Angle(float *x_angle, float *y_angle, float *z_angle);
void ADXL345_Read_Average(float *x, float *y, float *z, uint8_t times);
void ADXL345_Read_Data(short *x, short *y, short *z, IIC_HardWareTypedef device);
#endif

