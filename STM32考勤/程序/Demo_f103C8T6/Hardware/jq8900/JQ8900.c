#include "main.h"
#include "JQ8900.h"
 

/* 通信协议指令定义 */
#define CMD_CLEAR        0x0A
#define CMD_END          0x0B
#define CMD_PLAY         0x11
#define CMD_STOP         0x13



/**
  * @brief  模块初始化
  */
void JQ8900_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    __HAL_AFIO_REMAP_SWJ_NOJTAG(); //禁用JTAG
    JQ8900_RCC_CLK_ENABLE();
    
    GPIO_InitStruct.Pin = JQ8900_GPIO_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(JQ8900_GPIO_PORT, &GPIO_InitStruct);
    JQ8900_DQ_OUT(Hi);
}

/**
  * @brief  发送单字节数据
  * @param  data: 要发送的数据
  */
void SendData(uint8_t data)
{
    uint8_t i;
    
    JQ8900_DQ_OUT(Hi);
    delay_us(100);
    JQ8900_DQ_OUT(Lo);
    delay_ms(3);
    
    for(i=0; i<8; i++)
    {
        JQ8900_DQ_OUT(Hi);
        if(data & 0x01) {
            delay_us(1500);
            JQ8900_DQ_OUT(Lo);
            delay_us(500);
        } else {
            delay_us(500);
            JQ8900_DQ_OUT(Lo);
            delay_us(1500);
        }
        data >>= 1;
    }
    
    JQ8900_DQ_OUT(Hi);
}

/**
  * @brief  播放指定曲目
  * @param  trackNum: 曲目编号(1-255)
  */
void JQ8900PlayTrackNum(uint8_t trackNum)
{
    SendData(CMD_CLEAR);
    if(trackNum > 9) {
        SendData(trackNum/10);
        SendData(trackNum%10);
    } else {
        SendData(trackNum);
    }
    SendData(CMD_END);
}

/**
  * @brief  停止播放
  */
void JQ8900PlayStop(void)
{
    SendData(CMD_CLEAR);
    SendData(CMD_STOP);
}

/**
  * @brief  继续播放
  */
void JQ8900Play(void)
{
    SendData(CMD_CLEAR);
    SendData(CMD_PLAY);
}

/**
  * @brief  播放单位词（十/百/千）
  */
static void PlayUnit(uint16_t unit)
{
    switch(unit) {
        case 10:    JQ8900PlayTrackNum(TRACK_TEN);  delay_ms(120);break;
        case 100:   JQ8900PlayTrackNum(TRACK_HUNDRED); delay_ms(120); break;
        case 1000:  JQ8900PlayTrackNum(TRACK_THOUSAND);  delay_ms(120);break;
    }
    delay_ms(400);  // 单位词后较长间隔
}
#if(0)
/**
  * @brief  播放单个数字（0-9）
  */
static void PlayDigit(uint8_t digit)
{
    if(digit <= 9) {
        JQ8900PlayTrackNum(TRACK_0 + digit);
        delay_ms(300);  // 数字间基础间隔
    }
}


/**
  * @brief  播放整数部分（0-9999）
  */

static void PlayIntegerPart(uint32_t num)
{
    uint8_t digits[4] = {0}; // [千,百,十,个]
    uint8_t needZero = 0;
    
    // 数字分解
    digits[0] = num / 1000; num %= 1000;
    digits[1] = num / 100;  num %= 100;
    digits[2] = num / 10;   num %= 10;
    digits[3] = num;

    // 调试打印（正式发布时可删除）
    // printf("Digits: %d-%d-%d-%d\n", digits[0],digits[1],digits[2],digits[3]);

    // 千位处理
    if(digits[0] > 0) {
        PlayDigit(digits[0]);
        PlayUnit(1000);
        needZero = (digits[1] == 0 && (digits[2] > 0 || digits[3] > 0));
    }

    // 百位处理（关键修改）
    if(digits[1] > 0) {
        if(needZero) {
            PlayDigit(0);
            needZero = 0;
        }
        PlayDigit(digits[1]);
        PlayUnit(100);
        // 新增规则：百位后十位为0且个位非零时补零
        if(digits[2] == 0 && digits[3] > 0) {
            needZero = 1;
        }
    } else if(digits[0] > 0) {
        // 千位后直接接十位/个位时补零（如2001）
        if(digits[2] > 0 || digits[3] > 0) {
            needZero = 1;
        }
    }

    // 十位处理（终极规则）
    if(digits[2] > 0) {
        if(needZero) {
            PlayDigit(0);
            needZero = 0;
        }
        // 仅当不是"一十"开头时播放数字
        if(!(digits[2] == 1 && digits[0] == 0 && digits[1] == 0)) {
            PlayDigit(digits[2]);
        }
        // 需要播放"十"的三种情况：
        // 1. 数字>=20 2. 有更高位数字 3. 是个位数
        if(digits[2] > 1 || digits[0] > 0 || digits[1] > 0) {
            PlayUnit(10);
        }
    } else if(digits[0] > 0 || digits[1] > 0) {
        // 处理如2101的十位零
        if(digits[3] > 0) {
            PlayDigit(0); // 强制补零
        }
    }

    // 个位处理
    if(digits[3] > 0) {
        PlayDigit(digits[3]);
    }

}

/**
  * @brief  播放小数部分
  */
static void PlayDecimalPart(uint16_t decimal)
{
    JQ8900PlayTrackNum(TRACK_DOT);  // "点"
    delay_ms(400);
    PlayDigit(decimal / 10);        // 十分位
    PlayDigit(decimal % 10);        // 百分位
}

/**
  * @brief  主播报接口（支持0-9999.99）
  */
void JQ8900PlayNumber(float number)
{
    uint32_t integer = (uint32_t)number;
    uint16_t decimal = (uint16_t)((number - integer) * 100 + 0.5f);  // 四舍五入
    
    // 整数部分
    if(integer > 0 || decimal == 0) 
		{
        if(integer >= 10000) {
            PlayDigit(0);  // 超限处理
        } else {
            PlayIntegerPart(integer);
        }
    } else {
        PlayDigit(0);  // 单独处理0
    }
    
    // 小数部分
    if(decimal > 0) {
        PlayDecimalPart(decimal);
    }
}
#endif

#if(1)//优化读音部分
/**
  * @brief  播放单个数字（带"两"规则）
  * @param  digit: 数字(0-9)
  * @param  isHundredOrThousand: 是否在百位或千位
  */
static void PlayDigit(uint8_t digit, bool isHundredOrThousand)
{
    if(digit > 9) return;
    
    // 特殊规则：百位/千位的2读作"两"
    if(digit == 2 && isHundredOrThousand) {
        JQ8900PlayTrackNum(TRACK_2x); // 16号曲目"两"
    } else {
        JQ8900PlayTrackNum(TRACK_0 + digit);
    }
    delay_ms(390);
}


/**
  * @brief  播放整数部分（0-9999）
  */

static void PlayIntegerPart(uint32_t num)
{
    uint8_t digits[4] = {0}; // [千,百,十,个]
    uint8_t needZero = 0;
    
    // 步骤1：分解数字
    digits[0] = num / 1000; num %= 1000;
    digits[1] = num / 100;  num %= 100;
    digits[2] = num / 10;   num %= 10;
    digits[3] = num;


    // 步骤2：千位处理
    if(digits[0] > 0) {
        PlayDigit(digits[0], true);  // true表示在千位/百位
        PlayUnit(1000);
        needZero = (digits[1] == 0 && (digits[2] > 0 || digits[3] > 0));
    }

    // 步骤3：百位处理
    if(digits[1] > 0) {
        if(needZero) {
            PlayDigit(0, false);
            needZero = 0;
        }
        PlayDigit(digits[1], true);  // true表示在千位/百位
        PlayUnit(100);
        // 标记百位后需要补零的情况
        if(digits[2] == 0 && digits[3] > 0) {
            needZero = 1;
        }
    } else if(digits[0] > 0 && (digits[2] > 0 || digits[3] > 0)) {
        needZero = 1; // 处理千位后直接接十位/个位
    }

    // 步骤4：十位处理（特殊规则）
    if(digits[2] > 0) {
        if(needZero) {
            PlayDigit(0, false);
            needZero = 0;
        }
        // 规则1：12→"十二"（不读"一十二"）
        if(!(digits[2] == 1 && digits[0] == 0 && digits[1] == 0)) {
            PlayDigit(digits[2], false);
        }
        // 规则2：20以上或更高位有时才加"十"
        if(digits[2] > 1 || (digits[0] > 0 || digits[1] > 0)) {
            PlayUnit(10);
        }
    } else if((digits[0] > 0 || digits[1] > 0) && digits[3] > 0) {
        PlayDigit(0, false); // 强制补零
    }

    // 步骤5：个位处理
    if(digits[3] > 0 || needZero) {
        PlayDigit(digits[3], false);
			    delay_ms(400);
    }

}

/**
  * @brief  播放小数部分
  */
static void PlayDecimalPart(uint16_t decimal)
{
    JQ8900PlayTrackNum(TRACK_DOT);  // "点"
    delay_ms(400);
    PlayDigit(decimal / 10, false);  // 十分位（false表示非百位/千位）
    PlayDigit(decimal % 10, false);  // 百分位
}

/**
  * @brief  主播报接口（支持0-9999.99）
  */
void JQ8900PlayNumber(float number)
{
    uint32_t integer = (uint32_t)number;
    uint16_t decimal = (uint16_t)((number - integer) * 100 + 0.5f);  // 四舍五入
    
    // 整数部分
    if(integer > 0 || decimal == 0) 
    {
        if(integer >= 10000) {
            PlayDigit(0, false);  // 超限处理（false表示非百位/千位）
        } else {
            PlayIntegerPart(integer);
        }
    } else {
        PlayDigit(0, false);  // 单独处理0
    }
    
    // 小数部分
    if(decimal > 0) {
        PlayDecimalPart(decimal);
    }
}
#endif

void test_JQ8900(void)
{
	JQ8900_Init();
	JQ8900PlayNumber(2217);
}	