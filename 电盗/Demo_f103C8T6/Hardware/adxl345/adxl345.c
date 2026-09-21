#include "main.h"
#include "adxl345.h"
IIC_HardWareTypedef iicadxl345;



/**
  * @brief  读取ADXL345原始数据（优化版）
  * @param  x,y,z: 输出的三轴数据
  * @param  device: I2C硬件设备
  * @retval None
  */
void ADXL345_Read_Data(short *x, short *y, short *z, IIC_HardWareTypedef device)
{
    uint8_t buf[6];   
    // 单次读取6字节数据(XYZ各2字节)
    IIC_Read_Device_2Byte_Len(SlaveAddress, 0x32, 6, buf, device);
    // 合成数据(注意ADXL345输出是小端模式)
    *x = (short)((buf[1] << 8) | buf[0]);
    *y = (short)((buf[3] << 8) | buf[2]);
    *z = (short)((buf[5] << 8) | buf[4]);
}

/**
  * @brief  多次采样取平均值
  * @param  x,y,z: 输出的三轴平均值
  * @param  times: 采样次数
  * @param  device: I2C硬件设备
  * @retval None
  */
void ADXL345_Read_Average(float *x, float *y, float *z, uint8_t times)
{
    short tx, ty, tz;
    float sumX = 0, sumY = 0, sumZ = 0;
    
    if(times == 0) times = 1; // 防止除零错误
    
    for(uint8_t i = 0; i < times; i++){
        ADXL345_Read_Data(&tx, &ty, &tz, iicadxl345);
        sumX += tx;
        sumY += ty;
        sumZ += tz;
        if(i != times-1) delay_ms(5); // 最后一次不需要延时
    }
    
    // 转换为重力加速度单位(假设范围设置为±2g，灵敏度为256 LSB/g)
    *x = sumX / (times * 256.0f);
    *y = sumY / (times * 256.0f);
    *z = sumZ / (times * 256.0f);
}

/**
  * @brief  计算三轴倾斜角度（优化版）
  * @param  x_angle,y_angle,z_angle: 输出的三轴角度(度)
  * @param  device: I2C硬件设备
  * @retval None
  */
void ADXL345_Get_Angle(float *x_angle, float *y_angle, float *z_angle)
{
    float ax, ay, az;
    const float rad2deg = 57.2957795f; // 180/PI
    
    // 1. 获取平均值(10次采样)
    ADXL345_Read_Average(&ax, &ay, &az, 10);
    
    // 2. 安全处理(避免除零和无效值)
    if(fabs(az) < 0.1f) az = 0.1f; // 防止Z轴接近零时计算异常
    
    // 3. 优化后的角度计算公式(减少重复计算)
    float denomXY = sqrtf(ay*ay + az*az);
    float denomYZ = sqrtf(ax*ax + az*az);
    
    *x_angle = atanf(ax / denomXY) * rad2deg;
    *y_angle = atanf(ay / denomYZ) * rad2deg;
    *z_angle = atanf(sqrtf(ax*ax + ay*ay) / az) * rad2deg;
}

//初始化ADXL345，根据需要请参考pdf进行修改************************
void Init_ADXL345(void)
{

	 delay_ms(100);
   IIC_Write_Device_Byte(SlaveAddress,0x31,0x0B,iicadxl345);   //测量范围,正负16g，13位模式
   IIC_Write_Device_Byte(SlaveAddress,0x2C,0x08,iicadxl345);   //速率设定为12.5 参考pdf13页
   IIC_Write_Device_Byte(SlaveAddress,0x2D,0x08,iicadxl345);   //选择电源模式   参考pdf24页
   IIC_Write_Device_Byte(SlaveAddress,0x2E,0x80,iicadxl345);   //使能 DATA_READY 中断
   IIC_Write_Device_Byte(SlaveAddress,0x1E,0x00,iicadxl345);   //X 偏移量 根据测试传感器的状态写入pdf29页
   IIC_Write_Device_Byte(SlaveAddress,0x1F,0x00,iicadxl345);   //Y 偏移量 根据测试传感器的状态写入pdf29页
   IIC_Write_Device_Byte(SlaveAddress,0x20,0x05,iicadxl345);   //Z 偏移量 根据测试传感器的状态写入pdf29页
}
float x_ang, y_ang, z_ang;
void test_adxl345(void)
{
	ADXL345_Get_Angle(&x_ang, &y_ang, &z_ang);
}	
