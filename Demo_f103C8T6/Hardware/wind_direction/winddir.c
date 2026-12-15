#include "winddir.h"

uint8_t Direction_determination(uint16_t adc)
{
    if (adc <= TH_NORTH_EAST)
        return DIR_NORTH;
    else if (adc <= TH_EAST_SOUTHEAST)
        return DIR_NORTHEAST;
    else if (adc <= TH_SOUTHEAST_SOUTH)
        return DIR_EAST;
    else if (adc <= TH_SOUTH_SOUTHWEST)
        return DIR_SOUTHEAST;
    else if (adc <= TH_SOUTHWEST_WEST)
        return DIR_SOUTH;
    else if (adc <= TH_WEST_NORTHWEST)
        return DIR_SOUTHWEST;
    else if (adc <= TH_NORTHWEST_NORTH)
        return DIR_WEST;
    else if (adc <= TH_NORTH_WRAP)
        return DIR_NORTHWEST;
    else
        return DIR_NORTH;   
}


void Getwind_direction(void)
{
    uint16_t adc = Get_ADC_B1();              
    uint8_t  dir = Direction_determination(adc); 

    uint8_t i;
    if (dir == DIR_NORTH) {
//        OLED_ShowCN(96, 4, 12, 0);
//        OLED_ShowStr(112, 4, (uint8_t *)"  ", 2, 0);
				OLED_ShowStr(0,4,(uint8_t *)"NORTH    ",2,0);
    }
    else if (dir == DIR_NORTHEAST) {
//        for(i=0; i<2; i++) OLED_ShowCN(i*16+96, 4, i+11, 0); // 11,12
				OLED_ShowStr(0,4,(uint8_t *)"NORTHEAST",2,0);
    }
    else if (dir == DIR_EAST) {
//        OLED_ShowCN(96, 4, 13, 0);
//        OLED_ShowStr(112, 4, (uint8_t *)"  ", 2, 0);
				OLED_ShowStr(0,4,(uint8_t *)"EAST     ",2,0);	
    }
    else if (dir == DIR_SOUTHEAST) {
//        for(i=0; i<2; i++) OLED_ShowCN(i*16+96, 4, i+13, 0); // 13,14
				OLED_ShowStr(0,4,(uint8_t *)"SOUTHEAST",2,0);	
    }
    else if (dir == DIR_SOUTH) {
//        OLED_ShowCN(96, 4, 14, 0);
//        OLED_ShowStr(112, 4, (uint8_t *)"  ", 2, 0);
				OLED_ShowStr(0,4,(uint8_t *)"SOUTH     ",2,0);	
    }
    else if (dir == DIR_SOUTHWEST) {
//        for(i=0; i<2; i++) OLED_ShowCN(i*16+96, 4, i+15, 0); // 15,16
				OLED_ShowStr(0,4,(uint8_t *)"SOUTHWEST",2,0);	
    }
    else if (dir == DIR_WEST) {
//        OLED_ShowCN(96, 4, 15, 0);
//        OLED_ShowStr(112, 4, (uint8_t *)"  ", 2, 0);
				OLED_ShowStr(0,4,(uint8_t *)"WEST      ",2,0);		
    }
    else if (dir == DIR_NORTHWEST) {
//        for(i=0; i<2; i++) OLED_ShowCN(i*16+96, 4, i+17, 0); // 17,18
				OLED_ShowStr(0,4,(uint8_t *)"NORTHWEST",2,0);		
    }
    else {
        // Ä¬ÈÏ±±
//        OLED_ShowCN(96, 4, 12, 0);
//        OLED_ShowStr(112, 4, (uint8_t *)"  ", 2, 0);
				OLED_ShowStr(0,4,(uint8_t *)"BEI       ",2,0);		
    }
}

