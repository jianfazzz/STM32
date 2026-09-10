#ifndef __WINDDIR_H__
#define __WINDDIR_H__

#include "main.h"

/* 方向编号（与您原代码一致） */
#define DIR_NORTH       1
#define DIR_NORTHEAST   2
#define DIR_EAST        3
#define DIR_SOUTHEAST   4
#define DIR_SOUTH       5
#define DIR_SOUTHWEST   6
#define DIR_WEST        7
#define DIR_NORTHWEST   8


#define TH_NORTH_EAST      225
#define TH_EAST_SOUTHEAST  700
#define TH_SOUTHEAST_SOUTH 1175
#define TH_SOUTH_SOUTHWEST 1625
#define TH_SOUTHWEST_WEST  2200
#define TH_WEST_NORTHWEST  2775
#define TH_NORTHWEST_NORTH 3250
#define TH_NORTH_WRAP      3798   

/* 外部函数声明 */
void Getwind_direction(void);
uint8_t Direction_determination(uint16_t adc_value);

#endif

