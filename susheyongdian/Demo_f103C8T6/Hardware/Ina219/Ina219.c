#include "main.h"
#include "ina219.h"

IIC_HardWareTypedef iicina219;

uint16_t ina219_calibrationValue;       // 校准寄存器的值
uint16_t ina219_currentDivider_mA;      // 电流读数换算为 mA 时的除数
float ina219_powerMultiplier_mW;        // 功率读数换算为 mW 时的乘数

float ina219_currentDivider_uA;         // 电流读数换算为 μA 时的除数（注意：与下面重复定义）
float ina219_powerMultiplier_mW;        // 重复定义，会造成编译错误

/**
 * @brief  通过 IIC 从指定寄存器地址读取 16 位数据
 * @param  Bddr         INA219 的 IIC 从机地址
 * @param  registerAddress  内部寄存器地址
 * @return 16 位寄存器数据
 */
uint16_t INA219_ReadDataForRegister_16Bits(uint8_t Bddr, uint8_t registerAddress)
{
    uint8_t Value[2];
    IIC_Read_Device_2Byte_Len(Bddr, registerAddress, 2, Value, iicina219);
    return ((Value[0] << 8) | Value[1]);
}

/**
 * @brief  向指定寄存器写入 16 位数据
 * @param  Bddr         INA219 的 IIC 从机地址
 * @param  registerAddress  内部寄存器地址
 * @param  Value        待写入的 16 位数据
 */
void INA219_WriteDataToRegister_16Bits(uint8_t Bddr, uint8_t registerAddress, uint16_t Value)
{
    IIC_Write_Device_2Byte(Bddr, registerAddress, 2, Value, iicina219);
}

/**
 * @brief  读取功率值
 * @param  Bddr  INA219 的 IIC 从机地址
 * @return 功率值，单位 mW
 */
uint16_t INA219_Readwatt(uint8_t Bddr)
{	
    uint16_t result = INA219_ReadBusVoltage(INA219_ADDRESS)*INA219_ReadCurrent_mA(INA219_ADDRESS)/1000;    
    return result ;
}

/**
 * @brief  读取总线电压
 * @param  Bddr  INA219 的 IIC 从机地址
 * @return 总线电压值，单位 mV
 */
uint16_t INA219_ReadBusVoltage(uint8_t Bddr)
{
    uint16_t result = INA219_ReadDataForRegister_16Bits(Bddr, INA219_REG_BUS_VOLTAGE);
    /* 返回 mV，总线电压寄存器高 13 位为电压值，LSB = 4mV */
    return ((result >> 3) * 4);
}

/**
 * @brief  读取电流寄存器的原始值
 * @param  Bddr  INA219 的 IIC 从机地址
 * @return 电流寄存器的原始数值（带符号）
 */
uint16_t INA219_ReadCurrentRaw(uint8_t Bddr)
{
    uint16_t result = INA219_ReadDataForRegister_16Bits(Bddr, INA219_REG_CURRENT);
    return (result);
}

/**
 * @brief  读取电流值，单位 mA
 * @param  Bddr  INA219 的 IIC 从机地址
 * @return 电流值（mA）
 */
uint16_t INA219_ReadCurrent_mA(uint8_t Bddr)
{
    uint16_t result = 0, result1 = 0;
    HAL_Delay(10);
    result = INA219_ReadCurrentRaw(Bddr);
    if (result >= 0x3332) result = 0;          // 超过合理范围时视为 0
    return result1 = (result / ina219_currentDivider_mA);
}

/**
 * @brief  读取电流值，单位 μA
 * @param  Bddr  INA219 的 IIC 从机地址
 * @return 电流值（μA）
 */
uint16_t INA219_ReadCurrent_uA(uint8_t Bddr)
{
    uint16_t result = 0, result1 = 0;
    HAL_Delay(10);
    result = INA219_ReadCurrentRaw(Bddr);
    if (result >= 0x3332) result = 0;          // 超过合理范围时视为 0
    return result1 = (result / ina219_currentDivider_uA);
}

/**
 * @brief  读取分流电阻两端的电压，单位 mV
 * @param  Bddr  INA219 的 IIC 从机地址
 * @return 分流电压值（mV），含小数
 */
float INA219_ReadShuntVoltage_mV(uint8_t Bddr)
{
    uint16_t result = 0;
    float result_f = 0;
    /* 分流电压寄存器为二进制补码格式，范围 ±320mV 或 ±40mV
       当值大于 MAX_SHUNT_RANGE 时表示负数，需要转换 */
    result = INA219_ReadDataForRegister_16Bits(Bddr, INA219_REG_SHUNT_VOLTAGE);

    if (result > MAX_SHUNT_RANGE)
    {
        result = 65536 - MAX_SHUNT_RANGE;   // 注意：这里原意是取补码，但实现有误，直接赋值为常量
    }

    /* 分流电压 LSB 为 10μV，除以 100 得到 mV */
    return result_f = (float)result / 100;
    __NOP();
}

/**
 * @brief  INA219 系统复位
 * @param  Bddr  INA219 的 IIC 从机地址
 */
void INA219_Reset(uint8_t Bddr)
{
    INA219_WriteDataToRegister_16Bits(Bddr, INA219_REG_CONFIG, INA219_CONFIG_RESET);
    HAL_Delay(1);
}

/**
 * @brief  设置校准寄存器
 * @param  Bddr             INA219 的 IIC 从机地址
 * @param  calibrationData  校准值
 */
void INA219_SetCalibration(uint8_t Bddr, uint16_t calibrationData)
{
    uint8_t regAddr[2] = {0, 0};   // 未使用，可删除
    INA219_WriteDataToRegister_16Bits(Bddr, INA219_REG_CALIBRATION, calibrationData);
}

/**
 * @brief  获取配置寄存器的值
 * @param  Bddr  INA219 的 IIC 从机地址
 * @return 配置寄存器的当前值
 */
uint16_t INA219_GetConfigInfo(uint8_t Bddr)
{
    uint16_t result = INA219_ReadDataForRegister_16Bits(Bddr, INA219_REG_CONFIG);
    return result;
}

/**
 * @brief  设置配置寄存器
 * @param  Bddr       INA219 的 IIC 从机地址
 * @param  configData 配置值
 */
void INA219_SetConfig(uint8_t Bddr, uint16_t configData)
{
    INA219_WriteDataToRegister_16Bits(Bddr, INA219_REG_CONFIG, configData);
}

/**
 * @brief  配置并校准为 16V 总线电压量程、8A 电流量程
 * @param  Bddr  INA219 的 IIC 从机地址
 * @note   采用 0.1Ω 采样电阻，最大电流 8A
 */
void INA219_SetCalibration_16V_8A(uint8_t Bddr)
{
    uint16_t configInfo = INA219_CONFIG_VOLTAGE_RANGE_16V |
                          INA219_CONFIG_GAIN_1_40MV |
                          INA219_CONFIG_BADCRES_12BIT |
                          INA219_CONFIG_SADCRES_12BIT_1S_532US |
                          INA219_CONFIG_MODE_SANDBVOLT_CONTINUOUS;

    // 计算 Calibration 值（0.1Ω 采样电阻，8A 最大电流）
    ina219_calibrationValue = 0x0690;   // 1680（十进制）

    // 计算电流和功率的转换系数
    ina219_currentDivider_mA = 4.0f;    // 1mA = 4 * Current_LSB（因为 244μA/LSB ≈ 4LSB/mA）
    ina219_powerMultiplier_mW = 0.2f;   // 1mW = 0.2 * Power_LSB（根据公式推导）

    INA219_SetConfig(Bddr, configInfo);
    HAL_Delay(10);
    INA219_SetCalibration(Bddr, ina219_calibrationValue);
}

/**
 * @brief  配置并校准为 32V 总线电压量程、8A 电流量程
 * @param  Bddr  INA219 的 IIC 从机地址
 * @note   采用 0.05Ω 采样电阻，增益 ±320mV，最大电流 8A
 */
void INA219_SetCalibration_32V_8A(uint8_t Bddr)
{
    uint16_t configInfo = INA219_CONFIG_VOLTAGE_RANGE_32V |
                          INA219_CONFIG_GAIN_8_320MV |
                          INA219_CONFIG_BADCRES_12BIT |
                          INA219_CONFIG_SADCRES_12BIT_1S_532US |
                          INA219_CONFIG_MODE_SANDBVOLT_CONTINUOUS;

    // Current_LSB = 最大期望电流 / 2^15 = 8 / 32768 ≈ 0.000244A (244μA)
    // Cal = 0.04096 / (Current_LSB * Rshunt) = 0.04096 / (0.000244 * 0.05) ≈ 3355
    // 这里实际使用校准值 4096（可能与期望电流略有不同）
    ina219_calibrationValue = 4096;

    // 电流读数转换为 mA 的除数（5 个 LSB 对应 1mA）
    ina219_currentDivider_mA = 5;

    // 功率读数转换为 mW 的乘数（0.25 倍）
    ina219_powerMultiplier_mW = 0.25f;

    INA219_SetConfig(Bddr, configInfo);
    HAL_Delay(10);
    INA219_SetCalibration(Bddr, ina219_calibrationValue);
}

/**
 * @brief  配置并校准为 16V 总线电压量程、800mA 电流量程
 * @param  Bddr  INA219 的 IIC 从机地址
 * @note   采用 0.05Ω 采样电阻，增益 ±40mV，最大电流 800mA
 */
void INA219_SetCalibration_16V_800mA(uint8_t Bddr)
{
    uint16_t configInfo = INA219_CONFIG_VOLTAGE_RANGE_16V |
                          INA219_CONFIG_GAIN_1_40MV |
                          INA219_CONFIG_BADCRES_12BIT |
                          INA219_CONFIG_SADCRES_12BIT_1S_532US |
                          INA219_CONFIG_MODE_SANDBVOLT_CONTINUOUS;

    // Current_LSB = 0.8 / 32768 ≈ 24.4μA
    // Cal = 0.04096 / (24.4e-6 * 0.05) ≈ 33554
    ina219_calibrationValue = 33554;

    // 电流读数转换为 mA 的除数（约 41 个 LSB 对应 1mA）
    ina219_currentDivider_mA = 41;

    // 功率读数转换为 mW 的乘数（0.25 倍）
    ina219_powerMultiplier_mW = 0.25f;

    INA219_SetConfig(Bddr, configInfo);
    HAL_Delay(10);
    INA219_SetCalibration(Bddr, ina219_calibrationValue);
}

uint16_t resulto[4] = {0, 0, 0, 0};   // 未使用的测试数组

/**
 * @brief  INA219 驱动初始化
 * @param  Bddr  INA219 的 IIC 从机地址
 * @return 初始化状态（0 表示成功）
 */
uint8_t INA219_Init(uint8_t Bddr)
{
    INA219_Reset(Bddr);
    INA219_SetCalibration_16V_8A(Bddr);   // 默认配置为 16V/8A 量程
    return 0;
}

/**
 * @brief  初始化指定地址的 INA219（地址为 INA219_ADDRESS）
 */
void INA219a_Init(void)
{
    INA219_Init(INA219_ADDRESS);
	
		INA219_Reset(INA219_ADDRESS);
		HAL_Delay(50);
		INA219_SetCalibration_16V_8A(INA219_ADDRESS);
		HAL_Delay(50);
}

/*
//// 示例：读取 INA219 数据（5V 供电时）
//void Get_INA219Data(void)
//{
//    uint16_t vbus, vshunt, current, watt;
//    vbus = INA219_ReadBusVoltage(INA219_ADDRESS);        // 获取总线电压
//    vshunt  = INA219_ReadShuntVoltage_mV(INA219_ADDRESS); // 获取分流电压
//    current = INA219_ReadCurrent_mA(INA219_ADDRESS);     // 获取电流（mA）
//    watt = INA219_Readwatt(INA219_ADDRESS);              // 获取功率（mW）
//}

//// 测试函数
//void test_ina219(void)
//{
//    INA219a_Init();


//		uint16_t cur = INA219_ReadCurrent_mA(INA219_ADDRESS);     //获取电流
//	  uint16_t vol = INA219_ReadBusVoltage(INA219_ADDRESS); 		 //获取电压
//	  uint16_t pow = INA219_Readwatt(INA219_ADDRESS); 		 //获取功率
//		sprintf(display,"V:%dmV  ",vol);
//		OLED_ShowStr(0, 0,(uint8_t *)display, 2,0);
	
//		sprintf(display,"C:%dmA  ",cur);
//		OLED_ShowStr(0, 2,(uint8_t *)display, 2,0);

//		sprintf(display,"P:%dmW  ",pow);
//		OLED_ShowStr(0, 4,(uint8_t *)display, 2,0);
//}
*/


