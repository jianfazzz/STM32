#include "main.h"
#include "MPU6050.h"
#include <math.h>  // 需包含数学

// 定义MPU6050的IIC硬件配置结构体变量
IIC_HardWareTypedef iicmpu6050;


//**************************************
// 初始化MPU6050传感器
// 功能：配置MPU6050的工作模式、采样率、量程等参数
//**************************************
void InitMPU6050(void)
{
	// 延时10ms，确保传感器上电稳定
	delay_ms(10);  
	// 写入复位指令，重置MPU6050（地址0xD0，电源管理寄存器1，复位值）
	IIC_Write_Device_Byte(0xD0, MPU_60X0_PWR_MGMT_1_REG_ADDR, MPU_60X0_RESET_REG_VALU, iicmpu6050);   
	// 复位后延时50ms等待稳定
	delay_ms(50); 
	// 配置电源管理寄存器1（如唤醒、时钟源选择等）
	IIC_Write_Device_Byte(0xD0, MPU_60X0_PWR_MGMT_1_REG_ADDR, MPU_60X0_PWR_MGMT_1_REG_VALU, iicmpu6050);  
	// 配置用户控制寄存器（如FIFO、I2C主模式等）
	IIC_Write_Device_Byte(0xD0, MPU_60X0_USER_CTRL_REG_ADDR, MPU_60X0_USER_CTRL_REG_VALU, iicmpu6050);  
	// 配置采样率分频寄存器（控制输出数据速率）
	IIC_Write_Device_Byte(0xD0, MPU_60X0_SMPLRT_DIV_REG_ADDR, MPU_60X0_SMPLRT_DIV_REG_VALU, iicmpu6050);  
	// 配置配置寄存器（如低通滤波参数）
	IIC_Write_Device_Byte(0xD0, MPU_60X0_CONFIG_REG_ADDR, MPU_60X0_CONFIG_REG_VALU, iicmpu6050);  
	// 配置陀螺仪量程寄存器
	IIC_Write_Device_Byte(0xD0, MPU_60X0_GYRO_CONFIG_REG_ADDR, MPU_60X0_GYRO_CONFIG_REG_VALU, iicmpu6050);  
	// 配置加速度计量程寄存器
	IIC_Write_Device_Byte(0xD0, MPU_60X0_ACCEL_CONFIG_REG_ADDR, MPU_60X0_ACCEL_CONFIG_REG_VALU, iicmpu6050);  
	// 配置FIFO使能寄存器（选择需要存入FIFO的数据）
	IIC_Write_Device_Byte(0xD0, MPU_60X0_FIFO_EN_REG_ADDR, MPU_60X0_FIFO_EN_REG_VALU, iicmpu6050);  
}


//**************************************  
// 合成16位数据（从传感器读取高低8位并组合）
// 参数：REG_Address - 数据寄存器的高位地址
// 返回值：组合后的16位数据
//**************************************  
int16_t GetData(u8 REG_Address)  
{  
    uint8_t Value[2];  // 存储读取到的高低位数据
    // 读取高位数据（地址：REG_Address）
    IIC_Read_Device_Byte_Len(0xD0, REG_Address, &Value[0], iicmpu6050);  
    // 读取低位数据（地址：REG_Address+1）
    IIC_Read_Device_Byte_Len(0xD0, REG_Address+1, &Value[1], iicmpu6050);  
    // 组合高低位数据（高位左移8位+低位）
    return (Value[0]<<8) + Value[1];   
}  


// 定义存储传感器数据的变量
int16_t acc_x, acc_y, acc_z;
int16_t gy_x, gy_y, gy_z;
uint8_t mpuFlag = 0;
// 在原有变量定义附近添加步数计数器
uint32_t stepNum = 0;   // 新增：步数计数器

// 测试倾斜判断（增加步数检测）
void test_MPU6050_Tilt(void) {
    static u32 last_read_time = 0;
    static uint8_t initialized = 0;
    static uint8_t error_count = 0;
    static uint8_t last_tilt_state = 0;   // 新增：上次倾斜状态（0:水平，1:倾斜）
    
    // 初始化MPU6050（只执行一次）
    if(!initialized) {
        InitMPU6050();
        initialized = 1;
        last_read_time = HAL_GetTick();
        return;
    }
    
    // 非阻塞延时控制，每500ms读取一次
    if(HAL_GetTick() - last_read_time < 500) {
        return;
    }
    
    // 添加超时保护
    if(error_count > 10) {
        // 多次错误后跳过MPU6050检测
        mpuFlag = 0;
        last_read_time = HAL_GetTick();
        return;
    }

    float ax, ay, az;
    float roll, pitch;
    #define TILT_THRESHOLD 70.0f

    // 读取加速度原始数据
    int16_t acc_x = GetData(ACCEL_XOUT_H);
    int16_t acc_y = GetData(ACCEL_YOUT_H);
    int16_t acc_z = GetData(ACCEL_ZOUT_H);

    // 检查数据是否有效
    if(acc_x == 0 && acc_y == 0 && acc_z == 0) {
        error_count++;
        last_read_time = HAL_GetTick();
        return;
    }
    
    error_count = 0;

    // 转换为g
    ax = (float)acc_x / 16384.0f;
    ay = (float)acc_y / 16384.0f;
    az = (float)acc_z / 16384.0f;

    // 计算倾斜角度
    roll = atan2(ay, az) * 180.0f / M_PI;
    pitch = atan2(-ax, sqrt(ay*ay + az*az)) * 180.0f / M_PI;

    // 判断当前倾斜状态
    uint8_t current_tilt = (fabs(roll) > TILT_THRESHOLD || fabs(pitch) > TILT_THRESHOLD) ? 1 : 0;
    mpuFlag = current_tilt;

    // 步数检测：上升沿触发（从未倾斜变为倾斜）
    if (current_tilt == 1 && last_tilt_state == 0) {
        stepNum++;   // 步数加1
        // 可选：添加串口打印步数
        // Serial_Printf("Step count: %lu\n", stepNum);
    }
    last_tilt_state = current_tilt;

    last_read_time = HAL_GetTick();
}

