#include "main.h"
#include "noile.h"

//uint16_t  CUR_DNF = 410;         //Digital Noise Floor
Array noi={{0},0};

float noi_mapADCtoPercent(uint16_t adcValue) {
    // 根据实际实验数据修改这些数组
		const uint16_t adcPoints[] = { 0, 1500, 1800, 2000, 2300, 2500, 2800, 3100, 3500, 3800, 4095 };
		const float percentPoints[] = { 0, 8, 20, 30, 40, 50, 60, 70, 80, 90, 100 };
    const int numPoints = sizeof(adcPoints)/sizeof(adcPoints[0]);

    // 边界处理
    if (adcValue <= adcPoints[0]) return percentPoints[0];
    if (adcValue >= adcPoints[numPoints-1]) return percentPoints[numPoints-1];

    // 查找所在的区间
    for (int i = 0; i < numPoints-1; i++) {
        if (adcValue <= adcPoints[i+1]) {
            // 线性插值
            float ratio = (float)(adcValue - adcPoints[i]) / (adcPoints[i+1] - adcPoints[i]);
            return percentPoints[i] + ratio * (percentPoints[i+1] - percentPoints[i]);
        }
    }
    return 100.0f; // 不会执行到这里
}
float Get_noise_level(void) {
    uint16_t rawAdc = Get_ADC_B1();         // 读取原始 ADC
    uint16_t filteredAdc = (uint16_t)Wavefiltering1((float)rawAdc, &noi, 50); // 滤波
    return noi_mapADCtoPercent(filteredAdc);          // 转为百分比
}


