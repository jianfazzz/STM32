#include "main.h"
#include "tcs3200.h"


TCS3200_HandleTypeDef tcs;

typedef struct {
    ColorType type;
    const char* name;
    float mean_r, mean_g, mean_b; // 均值
    float std_r, std_g, std_b;    // 标准差（根据数据波动设置）
} ColorModel;

//static const ColorModel color_models[] = {
//    // 类型     名称       R均值    G均值    B均值    R标准差 G标准差 B标准差
//    {COLOR_WHITE,  "White",  0.388f, 0.296f, 0.316f, 0.02f, 0.02f, 0.02f},
//    {COLOR_RED,    "Red",    0.626f, 0.166f, 0.207f, 0.03f, 0.02f, 0.02f},
//    {COLOR_ORANGE, "Orange", 0.592f, 0.212f, 0.196f, 0.02f, 0.01f, 0.01f},
//    {COLOR_YELLOW, "Yellow", 0.465f, 0.317f, 0.217f, 0.01f, 0.01f, 0.01f},
//    {COLOR_GREEN,  "Green",  0.244f, 0.503f, 0.254f, 0.02f, 0.03f, 0.02f},
//    {COLOR_CYAN,   "Cyan",   0.263f, 0.389f, 0.348f, 0.02f, 0.02f, 0.02f},
//    {COLOR_BLUE,   "Blue",   0.227f, 0.303f, 0.469f, 0.02f, 0.02f, 0.03f},
//    {COLOR_PURPLE, "Purple", 0.371f, 0.226f, 0.403f, 0.02f, 0.02f, 0.03f},
//    {COLOR_PINK,   "Pink",   0.479f, 0.235f, 0.286f, 0.01f, 0.01f, 0.02f},
//    {COLOR_BLACK,  "Black",  0.344f, 0.310f, 0.346f, 0.03f, 0.03f, 0.03f}
//};

static const ColorModel color_models[] = {
    // 类型     名称       R比例    G比例    B比例    最小值  最大值  R标准差 G标准差 B标准差
    {COLOR_WHITE,  "White",  0.388f, 0.296f, 0.316f,  0.02f, 0.02f, 0.02f},
    {COLOR_RED,    "Red",    0.626f, 0.166f, 0.207f,  0.03f, 0.02f, 0.02f},
    {COLOR_ORANGE, "Orange", 0.592f, 0.212f, 0.196f,  0.02f, 0.01f, 0.01f},
    {COLOR_YELLOW, "Yellow", 0.465f, 0.317f, 0.217f,  0.01f, 0.01f, 0.01f},
    {COLOR_GREEN,  "Green",  0.244f, 0.503f, 0.254f,  0.02f, 0.03f, 0.02f},
    {COLOR_CYAN,   "Cyan",   0.263f, 0.389f, 0.348f,  0.02f, 0.02f, 0.02f},
    {COLOR_BLUE,   "Blue",   0.227f, 0.303f, 0.469f,  0.02f, 0.02f, 0.03f},
    {COLOR_PURPLE, "Purple", 0.371f, 0.226f, 0.403f,  0.02f, 0.02f, 0.03f},
    {COLOR_PINK,   "Pink",   0.479f, 0.235f, 0.286f,  0.01f, 0.01f, 0.02f},
    {COLOR_BLACK,  "Black",  0.344f, 0.310f, 0.346f,  0.03f, 0.03f, 0.03f}
};

/* GPIO初始化 */
static void TCS3200_GPIO_Init(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    TCS3200_S0_CLK_EN();
    TCS3200_S1_CLK_EN();
    TCS3200_S2_CLK_EN();
    TCS3200_S3_CLK_EN();
    
    GPIO_InitStruct.Pin = TCS3200_S0_PIN | TCS3200_S1_PIN | TCS3200_S2_PIN | TCS3200_S3_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    
    HAL_GPIO_Init(TCS3200_S0_PORT, &GPIO_InitStruct);
    HAL_GPIO_Init(TCS3200_S1_PORT, &GPIO_InitStruct);
    HAL_GPIO_Init(TCS3200_S2_PORT, &GPIO_InitStruct);
    HAL_GPIO_Init(TCS3200_S3_PORT, &GPIO_InitStruct);
}

/* 测量频率（保留您的原始实现） */
static uint32_t MeasureFrequency(uint32_t timeout_ms) {
    uint32_t start_count=0, end_count=0;
    
    // 读取初始计数
    __disable_irq();
    start_count = tcs.pulse_count;
    __enable_irq();
    
    // 延时
    HAL_Delay(timeout_ms);
    
    // 再次读取计数
    __disable_irq();
    end_count = tcs.pulse_count;
    __enable_irq();
    
    // 计算频率
	if((end_count - start_count)>0)
	{
		 return end_count - start_count;
	}else{
		return 0;
	} 
}

/* 初始化（仅修改频率设置为100%） */
void TCS3200_Init(TCS3200_HandleTypeDef* htcs) {
    TCS3200_GPIO_Init();
    HAL_GPIO_WritePin(TCS3200_S0_PORT, TCS3200_S0_PIN, GPIO_PIN_SET);
    HAL_GPIO_WritePin(TCS3200_S1_PORT, TCS3200_S1_PIN, GPIO_PIN_SET);
    htcs->is_calibrated = 0;
}

uint32_t r_sum1 = 0, g_sum1 = 0, b_sum1 = 0;
uint8_t TCS3200_CalibrateWhite(TCS3200_HandleTypeDef* htcs) {
    uint32_t r_sum = 0, g_sum = 0, b_sum = 0;
    
    // 延长采样时间以提高准确性
    for (uint8_t i = 0; i < 3; i++) {
        SetChanneR(); r_sum += MeasureFrequency(75);
        SetChanneG(); g_sum += MeasureFrequency(100);
        SetChanneB(); b_sum += MeasureFrequency(100);
        HAL_Delay(50);
    }
    
    r_sum1 = htcs->white_r = r_sum / 3;
    g_sum1 = htcs->white_g = g_sum / 3;
    b_sum1 = htcs->white_b = b_sum / 3;
    
    // 根据实际测量数据调整缩放系数
    // 假设白色的标准值分别为 557, 474, 561
    // 根据您的数据，可能需要调整这些值
    htcs->scale_r = 557.0f / htcs->white_r;
    htcs->scale_g = 474.0f / htcs->white_g;
    htcs->scale_b = 561.0f / htcs->white_b;
    
    htcs->is_calibrated = 1;
    return 1;
}



/* 颜色检测（兼容您的函数结构） */
ColorType TCS3200_DetectColor(TCS3200_HandleTypeDef* htcs) {
    if (!htcs->is_calibrated) return COLOR_UNKNOWN;

    // 采样并计算比例（保留您的缩放）
    uint32_t r = 0, g = 0, b = 0;
    for (uint8_t i = 0; i < 5; i++) {  // 增加采样次数
        SetChanneR(); r += MeasureFrequency(50);
        SetChanneG(); g += MeasureFrequency(50);
        SetChanneB(); b += MeasureFrequency(50);
    }
    r /= 5; g /= 5; b /= 5;

    float sum = r*htcs->scale_r + g*htcs->scale_g + b*htcs->scale_b + 0.0001f;
    float r_ratio = r*htcs->scale_r / sum;
    float g_ratio = g*htcs->scale_g / sum;
    float b_ratio = b*htcs->scale_b / sum;

    // 距离分类
    float min_dist = 1e6;
    ColorType best = COLOR_UNKNOWN;
    for (uint8_t i = 0; i < sizeof(color_models)/sizeof(ColorModel); i++) {
        float dR = (r_ratio - color_models[i].mean_r) / color_models[i].std_r;
        float dG = (g_ratio - color_models[i].mean_g) / color_models[i].std_g;
        float dB = (b_ratio - color_models[i].mean_b) / color_models[i].std_b;
        float dist = dR*dR + dG*dG + dB*dB;
        if (dist < min_dist) {
            min_dist = dist;
            best = color_models[i].type;
        }
    }
		// 后处理：防止黄色误判为红色
		if (best == COLOR_RED) {
				// 当 g_ratio 较大且 r_ratio 不太极端时，判为黄色
				if (g_ratio > 0.28f && r_ratio < 0.55f && b_ratio < 0.25f) {
						best = COLOR_YELLOW;
				}
		}		
    return best;
}


uint8_t TCS3200_IsCalibrated(TCS3200_HandleTypeDef* htcs) {
    return htcs->is_calibrated;
}

const char* TCS3200_GetColorName(ColorType color) {
    for(uint8_t i=0; i<sizeof(color_models)/sizeof(color_models[0]); i++) {
        if(color_models[i].type == color) return color_models[i].name;
    }
    return "Unknown";
}


void SetChanneR(void) {
    HAL_GPIO_WritePin(TCS3200_S2_PORT, TCS3200_S2_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(TCS3200_S3_PORT, TCS3200_S3_PIN, GPIO_PIN_RESET);
    HAL_Delay(10);  
}

void SetChanneG(void) {
    HAL_GPIO_WritePin(TCS3200_S2_PORT, TCS3200_S2_PIN, GPIO_PIN_SET);
    HAL_GPIO_WritePin(TCS3200_S3_PORT, TCS3200_S3_PIN, GPIO_PIN_SET);
    HAL_Delay(10);
}

void SetChanneB(void) {
    HAL_GPIO_WritePin(TCS3200_S2_PORT, TCS3200_S2_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(TCS3200_S3_PORT, TCS3200_S3_PIN, GPIO_PIN_SET);
    HAL_Delay(10);
}

void Show_Detected_Color(ColorType color) {
//    BEEP_TEST(); // 检测提示音
    
    const char* color_names[] = {
        [COLOR_WHITE]  = "1:White",
        [COLOR_RED]    = "2:Red",
        [COLOR_ORANGE] = "3:Orange",
        [COLOR_YELLOW] = "4:Yellow",
        [COLOR_GREEN]  = "5:Green",
        [COLOR_CYAN]   = "6:Cyan",
        [COLOR_BLUE]   = "7:Blue",
        [COLOR_PURPLE] = "8:Purple",
        [COLOR_PINK]   = "9:Pink",
        [COLOR_BLACK]  = "10:Black"
    };
    
    if (color >= COLOR_WHITE && color <= COLOR_BLACK) {
//      LCD_Write_String(0, 0, (u8 *)color_names[color]);
    } else {
//        LCD_Write_String(0, 0, (u8 *)"Unknown Color");
    }
}




void testtc3200(void)
{	
		GPIO_EXTI_Init();//中断初始化
		TCS3200_Init(&tcs);
		TCS3200_CalibrateWhite(&tcs);
	while(1)
	{
			// 检测颜色（接口不变）
			ColorType color = TCS3200_DetectColor(&tcs);
			Serial_Printf(" %s\r\n", TCS3200_GetColorName(color));	
	}
}	