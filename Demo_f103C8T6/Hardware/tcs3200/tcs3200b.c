#include "main.h"
#include "tcs3200.h"



TCS3200_HandleTypeDef tcs;

static void TCS3200_GPIO_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	
	// 启用时钟
	TCS3200_S0_CLK_EN();
	TCS3200_S1_CLK_EN();
	TCS3200_S2_CLK_EN();
	TCS3200_S3_CLK_EN();
	
	// 配置控制引脚
	GPIO_InitStruct.Pin = TCS3200_S0_PIN | TCS3200_S1_PIN | 
	TCS3200_S2_PIN | TCS3200_S3_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	
	HAL_GPIO_Init(TCS3200_S0_PORT, &GPIO_InitStruct);
	HAL_GPIO_Init(TCS3200_S1_PORT, &GPIO_InitStruct);
	HAL_GPIO_Init(TCS3200_S2_PORT, &GPIO_InitStruct);
	HAL_GPIO_Init(TCS3200_S3_PORT, &GPIO_InitStruct);
}

TCS3200_HandleTypeDef tcs;


//static const struct {
//    ColorType type;
//    const char* name;
//    uint16_t r, g, b;
//    float tolerance; // 各通道允许误差比例
//} colorDatabase[] = {
////    {COLOR_WHITE,  "White",  3420, 3344, 2848, 0.10f},
////    {COLOR_RED,    "Red",    2709, 2181, 1678, 0.15f},
////    {COLOR_ORANGE, "Orange", 2747, 2241, 1870, 0.15f},
////    {COLOR_YELLOW, "Yellow", 2835, 2506, 2352, 0.12f},
////    {COLOR_GREEN,  "Green",  1843, 2261, 2247, 0.12f},
////    {COLOR_CYAN,   "Cyan",   1849, 2448, 2123, 0.12f},
////    {COLOR_BLUE,   "Blue",   1786, 2722, 1958, 0.12f},
////    {COLOR_PURPLE, "Purple", 2091, 2535, 1753, 0.15f},
////    {COLOR_PINK,   "Pink",   2789, 2564, 2008, 0.15f},
////    {COLOR_BLACK,  "Black",  1608, 2009, 1571, 0.20f}

//};

static const struct {
    ColorType type;
    const char* name;
    uint16_t r, g, b;
    float r_tol, g_tol, b_tol; // 各通道独立容差
} colorDatabase[] = {
    // 类型     名称       R    G    B     R容差 G容差 B容差
    {COLOR_WHITE,  "White",  557, 474, 561, 0.08f, 0.10f, 0.08f},
    {COLOR_RED,    "Red",    469, 303, 386, 0.12f, 0.15f, 0.15f},
    {COLOR_ORANGE, "Orange", 524, 344, 404, 0.10f, 0.12f, 0.12f},
    {COLOR_YELLOW, "Yellow", 831, 642, 592, 0.07f, 0.08f, 0.10f},
    {COLOR_GREEN,  "Green",  347, 384, 420, 0.15f, 0.12f, 0.12f},
    {COLOR_CYAN,   "Cyan",   427, 540, 472, 0.12f, 0.08f, 0.10f},
    {COLOR_BLUE,   "Blue",   386, 447, 642, 0.15f, 0.12f, 0.07f},
    {COLOR_PURPLE, "Purple", 475, 377, 563, 0.12f, 0.15f, 0.10f},
    {COLOR_PINK,   "Pink",   655, 499, 615, 0.10f, 0.12f, 0.10f},
    {COLOR_BLACK,  "Black",  428, 415, 504, 0.20f, 0.20f, 0.20f}
};

//static const struct {
//    ColorType type;
//    const char* name;
//    float r, g, b;       // 使用浮点数存储标准值
//    float r_range;        // R通道允许波动范围
//    float g_range;        // G通道范围
//    float b_range;        // B通道范围
//} colorDatabase[] = {
//    // 类型     名称       R      G      B     R范围 G范围 B范围
//    {COLOR_WHITE,  "White",  557.0, 474.0, 561.0, 50.0, 50.0, 50.0},
//    {COLOR_RED,    "Red",    469.0, 303.0, 386.0, 40.0, 30.0, 40.0},
//    {COLOR_ORANGE, "Orange", 524.0, 344.0, 404.0, 35.0, 25.0, 35.0},
//    {COLOR_YELLOW, "Yellow", 831.0, 642.0, 592.0, 60.0, 50.0, 50.0},
//    {COLOR_GREEN,  "Green",  347.0, 384.0, 420.0, 30.0, 35.0, 35.0},
//    {COLOR_CYAN,   "Cyan",   427.0, 540.0, 472.0, 35.0, 45.0, 40.0},
//    {COLOR_BLUE,   "Blue",   386.0, 447.0, 642.0, 35.0, 40.0, 55.0},
//    {COLOR_PURPLE, "Purple", 475.0, 377.0, 563.0, 40.0, 35.0, 50.0},
//    {COLOR_PINK,   "Pink",   655.0, 499.0, 615.0, 55.0, 45.0, 50.0},
//    {COLOR_BLACK,  "Black",  428.0, 415.0, 504.0, 60.0, 60.0, 60.0}
//};

//typedef struct {
//    ColorType type;
//    const char* name;
//    float r_ratio;  // R/(R+G+B)
//    float g_ratio;  // G/(R+G+B)
//    float b_ratio;  // B/(R+G+B)
//    float tolerance; // 统一容差
//} ColorDatabase;

//static const ColorDatabase colorDB[] = {
//    // 类型     名称      R比例    G比例    B比例    容差
//    {COLOR_WHITE,  "White",  0.352f, 0.300f, 0.348f, 0.03f},
//    {COLOR_RED,    "Red",    0.405f, 0.262f, 0.333f, 0.05f},
//    {COLOR_ORANGE, "Orange", 0.412f, 0.270f, 0.318f, 0.04f},
//    {COLOR_YELLOW, "Yellow", 0.422f, 0.326f, 0.252f, 0.03f},
//    {COLOR_GREEN,  "Green",  0.301f, 0.333f, 0.366f, 0.04f},
//    {COLOR_CYAN,   "Cyan",   0.296f, 0.374f, 0.330f, 0.04f},
//    {COLOR_BLUE,   "Blue",   0.262f, 0.303f, 0.435f, 0.03f},
//    {COLOR_PURPLE, "Purple", 0.335f, 0.266f, 0.399f, 0.04f},
//    {COLOR_PINK,   "Pink",   0.370f, 0.282f, 0.348f, 0.04f},
//    {COLOR_BLACK,  "Black",  0.318f, 0.308f, 0.374f, 0.06f}
//};

/* 测量频率 */
static uint32_t MeasureFrequency(uint32_t timeout_ms) {
    uint32_t start_count, end_count;
    
    // 原子化读取（避免中断干扰）
    __disable_irq();
    start_count = tcs.pulse_count;
    __enable_irq();
    
    HAL_Delay(timeout_ms);  // 保持原有阻塞延时
    
    __disable_irq();
    end_count = tcs.pulse_count;
    __enable_irq();
    
    return end_count - start_count;
}

/* 初始化传感器 */
void TCS3200_Init(TCS3200_HandleTypeDef* htcs) {
    TCS3200_GPIO_Init();
    
    // 设置输出频率比例20%（S0=1, S1=0）100%（S0=1, S1=1）
    HAL_GPIO_WritePin(TCS3200_S0_PORT, TCS3200_S0_PIN, GPIO_PIN_SET);
    HAL_GPIO_WritePin(TCS3200_S1_PORT, TCS3200_S1_PIN, GPIO_PIN_SET);
    
    htcs->is_calibrated = 0;
}

uint32_t r_sum = 0, g_sum = 0, b_sum = 0;
uint8_t TCS3200_CalibrateWhite(TCS3200_HandleTypeDef* htcs) {

//    uint32_t r_sum = 0, g_sum = 0, b_sum = 0;
				SetChanneR(); 
			r_sum = MeasureFrequency(100);
        SetChanneG();
			g_sum = MeasureFrequency(100);
        SetChanneB();
			b_sum = MeasureFrequency(100);
       HAL_Delay(50);

    
    htcs->white_r = r_sum ;
    htcs->white_g = g_sum ;
    htcs->white_b = b_sum ;
    
    // 验证校准值是否合理
    htcs->is_calibrated = (htcs->white_r > 2500 && 
                          htcs->white_g > 2500 && 
                          htcs->white_b > 2500);
    
    return htcs->is_calibrated;
}
uint32_t r=0, g=0, b=0;
///* 颜色检测（直接查表匹配） */
//ColorType TCS3200_DetectColor(TCS3200_HandleTypeDef* htcs)
// {
//    if (!htcs->is_calibrated) return COLOR_UNKNOWN;

//    // 获取原始值
//    SetChanneR(); 
//	  r = MeasureFrequency(100);
//    SetChanneG(); 
//	  g = MeasureFrequency(100);
//    SetChanneB(); 
//	  b = MeasureFrequency(100);

//    // 直接查表匹配
//    for (uint8_t i = 0; i < sizeof(colorDatabase)/sizeof(colorDatabase[0]); i++) {
//        uint16_t expected_r = colorDatabase[i].r;
//        uint16_t expected_g = colorDatabase[i].g;
//        uint16_t expected_b = colorDatabase[i].b;
//        float tolerance = colorDatabase[i].tolerance;

//        if (abs(r - expected_r) < (expected_r * tolerance) &&
//            abs(g - expected_g) < (expected_g * tolerance) &&
//            abs(b - expected_b) < (expected_b * tolerance)) {
//            return colorDatabase[i].type;
//        }
//    }

//    return COLOR_UNKNOWN;
//}

ColorType TCS3200_DetectColor(TCS3200_HandleTypeDef* htcs) {
//    if (!htcs->is_calibrated) return COLOR_UNKNOWN;

    // 1. 获取原始值（增加采样次数）
    uint32_t r = 0, g = 0, b = 0;
    for (uint8_t i = 0; i < 3; i++) {
        SetChanneR(); 
			r += MeasureFrequency(50);
        SetChanneG();
			g += MeasureFrequency(50);
        SetChanneB();
			b += MeasureFrequency(50);
    }
    r /= 3; g /= 3; b /= 3;

    // 2. 动态归一化（基于白色基准）
    float r_norm = (float)r / htcs->white_r * 800.0f;
    float g_norm = (float)g / htcs->white_g * 800.0f;
    float b_norm = (float)b / htcs->white_b * 800.0f;

    // 3. 分阶段匹配
    ColorType bestMatch = COLOR_UNKNOWN;
    float minScore = FLT_MAX;

    for (uint8_t i = 0; i < sizeof(colorDatabase)/sizeof(colorDatabase[0]); i++) {
        // 计算各通道相似度（0-1.0，越接近1越相似）
        float r_sim = 1.0f - fabsf(r_norm - colorDatabase[i].r) / (colorDatabase[i].r * colorDatabase[i].r_tol);
        float g_sim = 1.0f - fabsf(g_norm - colorDatabase[i].g) / (colorDatabase[i].g * colorDatabase[i].g_tol);
        float b_sim = 1.0f - fabsf(b_norm - colorDatabase[i].b) / (colorDatabase[i].b * colorDatabase[i].b_tol);

        // 综合评分（加权计算）
        float score = (r_sim * 0.4f + g_sim * 0.3f + b_sim * 0.3f);

        if (score > 0.7f && score > minScore) {  // 合格阈值+择优
            minScore = score;
            bestMatch = colorDatabase[i].type;
        }
    }


     Serial_Printf("Raw: %d,%d,%d | Norm: %.1f,%.1f,%.1f | Match: %s(%.2f)\n",
            r, g, b, r_norm, g_norm, b_norm, 
            TCS3200_GetColorName(bestMatch), minScore);

    return (minScore > 0.7f) ? bestMatch : COLOR_UNKNOWN;
}

//ColorType TCS3200_DetectColor(TCS3200_HandleTypeDef* htcs) {
////    if (!htcs->is_calibrated) return COLOR_UNKNOWN;

//    // 1. 获取三通道值（多次采样）
//    uint32_t r = 0, g = 0, b = 0;
//    for (uint8_t i = 0; i < 3; i++) {
//        SetChanneR(); r += MeasureFrequency(50);
//        SetChanneG(); g += MeasureFrequency(50);
//        SetChanneB(); b += MeasureFrequency(50);
//    }
//    r /= 3; g /= 3; b /= 3;

//    // 2. 动态归一化（映射到您的数据范围）
//    float r_norm = (float)r / htcs->white_r * 557.0f;
//    float g_norm = (float)g / htcs->white_g * 474.0f;
//    float b_norm = (float)b / htcs->white_b * 561.0f;

//    // 3. 分阶段匹配
//    ColorType bestMatch = COLOR_UNKNOWN;
//    float minScore = 1000.0f;  // 初始化为大值

//    for (uint8_t i = 0; i < sizeof(colorDatabase)/sizeof(colorDatabase[0]); i++) {
//        // 计算各通道差异（绝对值）
//        float r_diff = fabsf(r_norm - colorDatabase[i].r);
//        float g_diff = fabsf(g_norm - colorDatabase[i].g);
//        float b_diff = fabsf(b_norm - colorDatabase[i].b);
//        
//        // 检查是否在允许范围内
//        if (r_diff > colorDatabase[i].r_range || 
//            g_diff > colorDatabase[i].g_range || 
//            b_diff > colorDatabase[i].b_range) {
//            continue;  // 超出范围则跳过
//        }
//        
//        // 计算综合差异度（越小越好）
//        float score = r_diff*0.4f + g_diff*0.3f + b_diff*0.3f;
//        
//        if (score < minScore) {
//            minScore = score;
//            bestMatch = colorDatabase[i].type;
//        }
//    }

//    // 4. 置信度检查（阈值可调）
//    if (minScore > 0.0f) {  // 差异度过大则认为未知
//        return COLOR_UNKNOWN;
//    }

//    // 调试输出（实际使用时建议保留）
//    Serial_Printf("Raw: %lu,%lu,%lu | Norm: %.1f,%.1f,%.1f | Match: %s(%.1f)\n",
//           r, g, b, r_norm, g_norm, b_norm, 
//           TCS3200_GetColorName(bestMatch), minScore);
//    
//    return bestMatch;
//}

//ColorType TCS3200_DetectColor(TCS3200_HandleTypeDef* htcs) {
//    if (!htcs->is_calibrated) return COLOR_UNKNOWN;

//    // 1. 滤波采样（兼容您原有的通道设置函数）
//    uint32_t r = FilteredRead(0); // 0对应SetChanneR()
//    uint32_t g = FilteredRead(1); // 1对应SetChanneG()
//    uint32_t b = FilteredRead(2); // 2对应SetChanneB()

//    // 2. 比例特征提取（关键算法）
//    float sum = r*htcs->scale_r + g*htcs->scale_g + b*htcs->scale_b + 0.001f;
//    float r_ratio = r*htcs->scale_r / sum;
//    float g_ratio = g*htcs->scale_g / sum;
//    float b_ratio = b*htcs->scale_b / sum;

//    // 3. 查表匹配（使用您原有的colorTable数组）
//    ColorType bestMatch = COLOR_UNKNOWN;
//    float minDist = INFINITY;
//    
//    for (uint8_t i = 0; i < sizeof(colorTable)/sizeof(colorTable[0]); i++) {
//        // 计算标准比例
//        float ref_sum = colorTable[i].r + colorTable[i].g + colorTable[i].b;
//        float ref_r = colorTable[i].r / ref_sum;
//        float ref_g = colorTable[i].g / ref_sum;
//        float ref_b = colorTable[i].b / ref_sum;
//        
//        // 计算欧式距离
//        float dist = sqrtf(powf(r_ratio-ref_r,2) + 
//                    sqrtf(powf(g_ratio-ref_g,2)) + 
//                    sqrtf(powf(b_ratio-ref_b,2));
//        
//        if (dist < minDist) {
//            minDist = dist;
//            bestMatch = colorTable[i].type;
//        }
//    }

//    // 4. 调试输出（建议保留）
//    Serial_Printf("比例: R=%.2f,G=%.2f,B=%.2f | 匹配: %s(%.2f)\r\n",
//                 r_ratio, g_ratio, b_ratio, 
//                 TCS3200_GetColorName(bestMatch), minDist);
//    
//    return (minDist < 0.1f) ? bestMatch : COLOR_UNKNOWN; // 阈值可调
//}

//// 滤波读取函数
//uint32_t FilteredRead(uint8_t channel) {
//    uint32_t sum = 0;
//    for (uint8_t i = 0; i < 3; i++) {
//        SetChannel(channel);
//        sum += MeasureFrequency(50);
//        HAL_Delay(5);
//    }
//    return sum / 3;
//}

/* 辅助函数 */
uint8_t TCS3200_IsCalibrated(TCS3200_HandleTypeDef* htcs) {
    return htcs->is_calibrated;
}

const char* TCS3200_GetColorName(ColorType color) 
{
    for(uint8_t i=0; i<sizeof(colorDatabase)/sizeof(colorDatabase[0]); i++) {
        if(colorDatabase[i].type == color) {
            return colorDatabase[i].name;
        }
    }
    return "Unknown";
}
uint8_t cl;
void testtc3200(void) 
{
	TCS3200_Init(&tcs);
	TCS3200_CalibrateWhite(&tcs);
	while(1)
	{
		ColorType color = TCS3200_DetectColor(&tcs);
		Serial_Printf("检测到: %s\r\n", TCS3200_GetColorName(color));
		HAL_Delay(500);
	}
}

void SetChanneR(void) 
{
	HAL_GPIO_WritePin(TCS3200_S2_PORT, TCS3200_S2_PIN, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(TCS3200_S3_PORT, TCS3200_S3_PIN, GPIO_PIN_RESET);
	HAL_Delay(2);  
}
		
		
 void SetChanneG(void)
{
	HAL_GPIO_WritePin(TCS3200_S2_PORT, TCS3200_S2_PIN, GPIO_PIN_SET);
	HAL_GPIO_WritePin(TCS3200_S3_PORT, TCS3200_S3_PIN, GPIO_PIN_SET);
	HAL_Delay(2);
}


void SetChanneB(void) 
{
	HAL_GPIO_WritePin(TCS3200_S2_PORT, TCS3200_S2_PIN, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(TCS3200_S3_PORT, TCS3200_S3_PIN, GPIO_PIN_SET);
	HAL_Delay(2);
}		