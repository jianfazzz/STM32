#ifndef __LCD144S_H
#define __LCD144S_H
#include "main.h"

#define LCD_CTRLA    GPIOA
#define LCD_CTRLC    GPIOC

#define LCD_SCL      GPIO_PIN_7
#define LCD_SDA      GPIO_PIN_6
#define LCD_RST      GPIO_PIN_5
#define LCD_RS       GPIO_PIN_15
#define LCD_CS       GPIO_PIN_14

#define LCD_SCL_SET   LCD_CTRLA->BSRR=LCD_SCL
#define LCD_SDA_SET   LCD_CTRLA->BSRR=LCD_SDA
#define LCD_RST_SET   LCD_CTRLA->BSRR=LCD_RST
#define LCD_RS_SET    LCD_CTRLC->BSRR=LCD_RS
#define LCD_CS_SET    LCD_CTRLC->BSRR=LCD_CS

#define LCD_SCL_CLR   LCD_CTRLA->BRR=LCD_SCL
#define LCD_SDA_CLR   LCD_CTRLA->BRR=LCD_SDA
#define LCD_RST_CLR   LCD_CTRLA->BRR=LCD_RST
#define LCD_RS_CLR    LCD_CTRLC->BRR=LCD_RS
#define LCD_CS_CLR    LCD_CTRLC->BRR=LCD_CS

#define USE_HORIZONTAL 1

#if USE_HORIZONTAL==0||USE_HORIZONTAL==1
#define LCD_W  132
#define LCD_H  160
#else
#define LCD_W  160
#define LCD_H  132
#endif

#define WHITE          0xFFFF
#define BLACK          0x0000
#define BLUE           0x001F
#define RED            0xF800
#define GREEN          0x07E0
#define LIGHTBLUE         0x07E0
#define YELLOW         0xFFE0
#define CYAN           0x7FFF
#define MAGENTA        0xF81F
#define BROWN          0XBC40
#define GRAY           0X8430
#define GRAY0          0xEF7D
#define GRAY1          0x8410
#define GRAY2          0x4208

void LCD_GPIO_Init(void);
void LCD_Init(void);
void LCD_WriteCmd(uint8_t dat);
void LCD_WriteDat8(uint8_t dat);
void LCD_WriteDat(uint16_t dat);
void LCD_SetRegion(uint16_t x_start,uint16_t y_start,uint16_t x_end,uint16_t y_end);
void LCD_SetXY(uint16_t x,uint16_t y);
void LCD_DrawPoint(uint16_t x,uint16_t y,uint16_t color);
void LCD_Clear(uint16_t Color);
void LCD_ShowChar(uint16_t x,uint16_t y,uint8_t num,uint16_t fc,uint16_t bc,uint8_t sizey,uint8_t mode);
void LCD_ShowString(uint16_t x,uint16_t y,const uint8_t *p,uint16_t fc,uint16_t bc,uint8_t sizey,uint8_t mode);
void LCD_ShowIntNum(uint16_t x,uint16_t y,uint16_t num,uint8_t len,uint16_t fc,uint16_t bc,uint8_t sizey);
uint32_t mypow(uint8_t m,uint8_t n);

#define LCD_Address_Set LCD_SetRegion

void LCD_ShowChinese(uint16_t x,uint16_t y,uint8_t *s,uint16_t fc,uint16_t bc,uint8_t sizey,uint8_t mode);
void LCD_ShowChinese16x16(uint16_t x,uint16_t y,uint8_t *s,uint16_t fc,uint16_t bc,uint8_t mode);
void LCD_ShowChinese24x24(uint16_t x,uint16_t y,uint8_t *s,uint16_t fc,uint16_t bc,uint8_t mode);
void LCD_ShowChinese32x32(uint16_t x,uint16_t y,uint8_t *s,uint16_t fc,uint16_t bc,uint8_t mode);
void LCD_ShowFloatNum(uint16_t x, uint16_t y, float num,
                      uint8_t int_len, uint8_t frac_len,
                      uint16_t fc, uint16_t bc, uint8_t sizey);
void LCD_ShowPicture(uint16_t x,uint16_t y,uint16_t length,uint16_t width,const uint8_t pic[]);
void LCD_test(void);
void LCD_PicShow(void);
#endif
