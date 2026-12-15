#include "main.h"
#include "lcd144s.h"
#include "lcdfont.h"
 #include "pic.h"
 
void LCD_GPIO_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
 
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOC_CLK_ENABLE();
 
	GPIO_InitStructure.Pin = LCD_SCL | LCD_SDA | LCD_RST;
	GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_HIGH;
	GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStructure);
 
	GPIO_InitStructure.Pin = LCD_RS | LCD_CS;
	GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_HIGH;
	GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
	HAL_GPIO_Init(GPIOC, &GPIO_InitStructure);
 
	LCD_SCL_SET;
	LCD_SDA_SET;
	LCD_RST_SET;
	LCD_RS_SET;
	LCD_CS_SET;
}
 
static void LCD_SPI_Write(uint8_t Data)
{
	uint8_t i;
	for(i=8;i>0;i--)
	{
		if(Data&0x80) LCD_SDA_SET;
		else LCD_SDA_CLR;
		LCD_SCL_CLR;
		LCD_SCL_SET;
		Data<<=1;
	}
}
 
void LCD_WriteCmd(uint8_t dat)
{
	LCD_CS_CLR;
	LCD_RS_CLR;
	LCD_SPI_Write(dat);
	LCD_CS_SET;
}
 
void LCD_WriteDat8(uint8_t dat)
{
	LCD_CS_CLR;
	LCD_RS_SET;
	LCD_SPI_Write(dat);
	LCD_CS_SET;
}
 
void LCD_WriteDat(uint16_t dat)
{
	LCD_CS_CLR;
	LCD_RS_SET;
	LCD_SPI_Write(dat>>8);
	LCD_SPI_Write(dat);
	LCD_CS_SET;
}
 
void LCD_SetRegion(uint16_t x_start,uint16_t y_start,uint16_t x_end,uint16_t y_end)
{
	LCD_WriteCmd(0x2a);
	LCD_WriteDat8(0x00);
	LCD_WriteDat8(x_start);
	LCD_WriteDat8(0x00);
	LCD_WriteDat8(x_end+2);
 
	LCD_WriteCmd(0x2b);
	LCD_WriteDat8(0x00);
	LCD_WriteDat8(y_start);
	LCD_WriteDat8(0x00);
	LCD_WriteDat8(y_end+1);
 
	LCD_WriteCmd(0x2c);
}
 
void LCD_SetXY(uint16_t x,uint16_t y)
{
	LCD_SetRegion(x,y,x,y);
}
 
void LCD_DrawPoint(uint16_t x,uint16_t y,uint16_t color)
{
	LCD_SetRegion(x,y,x+1,y+1);
	LCD_WriteDat(color);
}
 
void LCD_Clear(uint16_t Color)
{
	uint16_t i,m;
	LCD_SetRegion(0,0,LCD_W-1,LCD_H-1);
	LCD_WriteCmd(0x2C);
	for(i=0;i<LCD_W;i++)
		for(m=0;m<LCD_H;m++)
		{
			LCD_WriteDat(Color);
		}
}
 
void LCD_Init(void)
{
	LCD_GPIO_Init();
 
	LCD_RST_CLR;
	delay_ms(100);
	LCD_RST_SET;
	delay_ms(100);
 
	LCD_WriteCmd(0x11);
	delay_ms(120);
 
	LCD_WriteCmd(0xB1);
	LCD_WriteDat8(0x01);
	LCD_WriteDat8(0x2C);
	LCD_WriteDat8(0x2D);
 
	LCD_WriteCmd(0xB2);
	LCD_WriteDat8(0x01);
	LCD_WriteDat8(0x2C);
	LCD_WriteDat8(0x2D);
 
	LCD_WriteCmd(0xB3);
	LCD_WriteDat8(0x01);
	LCD_WriteDat8(0x2C);
	LCD_WriteDat8(0x2D);
	LCD_WriteDat8(0x01);
	LCD_WriteDat8(0x2C);
	LCD_WriteDat8(0x2D);
 
	LCD_WriteCmd(0xB4);
	LCD_WriteDat8(0x07);
 
	LCD_WriteCmd(0xC0);
	LCD_WriteDat8(0xA2);
	LCD_WriteDat8(0x02);
	LCD_WriteDat8(0x84);
	LCD_WriteCmd(0xC1);
	LCD_WriteDat8(0xC5);
 
	LCD_WriteCmd(0xC2);
	LCD_WriteDat8(0x0A);
	LCD_WriteDat8(0x00);
 
	LCD_WriteCmd(0xC3);
	LCD_WriteDat8(0x8A);
	LCD_WriteDat8(0x2A);
	LCD_WriteCmd(0xC4);
	LCD_WriteDat8(0x8A);
	LCD_WriteDat8(0xEE);
 
	LCD_WriteCmd(0xC5);
	LCD_WriteDat8(0x0E);
 
	LCD_WriteCmd(0x36);
	if(USE_HORIZONTAL==0)LCD_WriteDat8(0x00);
	else if(USE_HORIZONTAL==1)LCD_WriteDat8(0xC0);
	else if(USE_HORIZONTAL==2)LCD_WriteDat8(0x70);
	else LCD_WriteDat8(0xA0);
 
	LCD_WriteCmd(0xe0);
	LCD_WriteDat8(0x0f);
	LCD_WriteDat8(0x1a);
	LCD_WriteDat8(0x0f);
	LCD_WriteDat8(0x18);
	LCD_WriteDat8(0x2f);
	LCD_WriteDat8(0x28);
	LCD_WriteDat8(0x20);
	LCD_WriteDat8(0x22);
	LCD_WriteDat8(0x1f);
	LCD_WriteDat8(0x1b);
	LCD_WriteDat8(0x23);
	LCD_WriteDat8(0x37);
	LCD_WriteDat8(0x60);
	LCD_WriteDat8(0x07);
	LCD_WriteDat8(0x02);
	LCD_WriteDat8(0x10);
 
	LCD_WriteCmd(0xe1);
	LCD_WriteDat8(0x0f);
	LCD_WriteDat8(0x1b);
	LCD_WriteDat8(0x0f);
	LCD_WriteDat8(0x17);
	LCD_WriteDat8(0x33);
	LCD_WriteDat8(0x2c);
	LCD_WriteDat8(0x29);
	LCD_WriteDat8(0x2e);
	LCD_WriteDat8(0x30);
	LCD_WriteDat8(0x30);
	LCD_WriteDat8(0x39);
	LCD_WriteDat8(0x3f);
	LCD_WriteDat8(0x00);
	LCD_WriteDat8(0x07);
	LCD_WriteDat8(0x03);
	LCD_WriteDat8(0x10);
 
	LCD_WriteCmd(0x2a);
	LCD_WriteDat8(0x00);
	LCD_WriteDat8(0x00);
	LCD_WriteDat8(0x00);
	LCD_WriteDat8(0x7f);
 
	LCD_WriteCmd(0x2b);
	LCD_WriteDat8(0x00);
	LCD_WriteDat8(0x00);
	LCD_WriteDat8(0x00);
	LCD_WriteDat8(0x9f);
 
	LCD_WriteCmd(0xF0);
	LCD_WriteDat8(0x01);
	LCD_WriteCmd(0xF6);
	LCD_WriteDat8(0x00);
 
	LCD_WriteCmd(0x3A);
	LCD_WriteDat8(0x05);
 
	LCD_WriteCmd(0x29);
}
 
void LCD_ShowChar(uint16_t x,uint16_t y,uint8_t num,uint16_t fc,uint16_t bc,uint8_t sizey,uint8_t mode)
{
	uint8_t temp,sizex,t,m=0;
	uint16_t i,TypefaceNum;
	(void)mode;
	sizex=sizey/2;
	TypefaceNum=(sizex/8+((sizex%8)?1:0))*sizey;
	num=num-' ';
	LCD_SetRegion(x+2,y,x+sizex-1,y+sizey-1);
	for(i=0;i<TypefaceNum;i++)
	{
		if(sizey==16)temp=ascii_1608[num][i];
		else if(sizey==32)temp=ascii_3216[num][i];
		else return;
		for(t=0;t<8;t++)
		{
			if(temp&(0x01<<t))LCD_WriteDat(fc);
			else LCD_WriteDat(bc);
			m++;
			if(m%sizex==0)
			{
				m=0;
				break;
			}
		}
	}
}
 
void LCD_ShowString(uint16_t x,uint16_t y,const uint8_t *p,uint16_t fc,uint16_t bc,uint8_t sizey,uint8_t mode)
{
	while(*p!='\0')
	{
		LCD_ShowChar(x,y,*p,fc,bc,sizey,mode);
		x+=sizey/2;
		p++;
	}
}
 
uint32_t mypow(uint8_t m,uint8_t n)
{
	uint32_t result=1;
	while(n--)result*=m;
	return result;
}
 
void LCD_ShowIntNum(uint16_t x,uint16_t y,uint16_t num,uint8_t len,uint16_t fc,uint16_t bc,uint8_t sizey)
{
	uint8_t t,temp;
	uint8_t enshow=0;
	uint8_t sizex=sizey/2;
	for(t=0;t<len;t++)
	{
		temp=(num/mypow(10,len-t-1))%10;
		if(enshow==0&&t<(len-1))
		{
			if(temp==0)
			{
				LCD_ShowChar(x+t*sizex,y,' ',fc,bc,sizey,0);
				continue;
			}else enshow=1;
		}
		LCD_ShowChar(x+t*sizex,y,temp+48,fc,bc,sizey,0);
	}
}
 
void LCD_Fill(uint16_t xsta,uint16_t ysta,uint16_t xend,uint16_t yend,uint16_t color)
{
	uint16_t i,j;
	LCD_SetRegion(xsta,ysta,xend-1,yend-1);
	for(i=ysta;i<yend;i++)
	{
		for(j=xsta;j<xend;j++)
		{
			LCD_WriteDat(color);
		}
	}
}
 
void LCD_DrawLine(uint16_t x1,uint16_t y1,uint16_t x2,uint16_t y2,uint16_t color)
{
	uint16_t t;
	int xerr=0,yerr=0,delta_x,delta_y,distance;
	int incx,incy,uRow,uCol;
	delta_x=x2-x1;
	delta_y=y2-y1;
	uRow=x1;
	uCol=y1;
	if(delta_x>0)incx=1;
	else if (delta_x==0)incx=0;
	else {incx=-1;delta_x=-delta_x;}
	if(delta_y>0)incy=1;
	else if (delta_y==0)incy=0;
	else {incy=-1;delta_y=-delta_y;}
	if(delta_x>delta_y)distance=delta_x;
	else distance=delta_y;
	for(t=0;t<distance+1;t++)
	{
		LCD_DrawPoint(uRow,uCol,color);
		xerr+=delta_x;
		yerr+=delta_y;
		if(xerr>distance)
		{
			xerr-=distance;
			uRow+=incx;
		}
		if(yerr>distance)
		{
			yerr-=distance;
			uCol+=incy;
		}
	}
}
 
void LCD_DrawRectangle(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2,uint16_t color)
{
	LCD_DrawLine(x1,y1,x2,y1,color);
	LCD_DrawLine(x1,y1,x1,y2,color);
	LCD_DrawLine(x1,y2,x2,y2,color);
	LCD_DrawLine(x2,y1,x2,y2,color);
}
 
void Draw_Circle(uint16_t x0,uint16_t y0,uint8_t r,uint16_t color)
{
	int a,b;
	a=0;b=r;
	while(a<=b)
	{
		LCD_DrawPoint(x0-b,y0-a,color);
		LCD_DrawPoint(x0+b,y0-a,color);
		LCD_DrawPoint(x0-a,y0+b,color);
		LCD_DrawPoint(x0-a,y0-b,color);
		LCD_DrawPoint(x0+b,y0+a,color);
		LCD_DrawPoint(x0+a,y0-b,color);
		LCD_DrawPoint(x0+a,y0+b,color);
		LCD_DrawPoint(x0-b,y0+a,color);
		a++;
		if((a*a+b*b)>(r*r))
		{
			b--;
		}
	}
}
 
void LCD_ShowChinese16x16(uint16_t x, uint16_t y, uint8_t *s, uint16_t fc, uint16_t bc, uint8_t mode)
{
    uint16_t i, j, k;
    uint16_t num = sizeof(tfont16) / sizeof(typFNT_GB16);
    for (k = 0; k < num; k++) {
        if ((tfont16[k].Index[0] == *(s)) && (tfont16[k].Index[1] == *(s + 1))) {
            // 注意：起始列 x+2，结束列 x+15（内部会自动 +2，宽度正确）
            LCD_SetRegion(x + 2, y, x + 15, y + 15);
            LCD_WriteCmd(0x2C);  // 开始写GRAM

            for (i = 0; i < 16; i++) {
                for (j = 0; j < 8; j++) {
                    if (tfont16[k].Msk[i * 2] & (0x01 << j))   // 若用逆向
                        LCD_WriteDat(fc);
                    else
                        LCD_WriteDat(bc);
                }
                for (j = 0; j < 8; j++) {
                    if (tfont16[k].Msk[i * 2 + 1] & (0x01 << j))
                        LCD_WriteDat(fc);
                    else
                        LCD_WriteDat(bc);
                }
            }
            return;
        }
    }
}
 
void LCD_ShowChinese24x24(uint16_t x,uint16_t y,uint8_t *s,uint16_t fc,uint16_t bc,uint8_t mode)
{
	uint16_t i,j,k;
	uint16_t num = sizeof(tfont24)/sizeof(typFNT_GB24);
	for(k=0;k<num;k++)
	{
		if((tfont24[k].Index[0]==*(s))&&(tfont24[k].Index[1]==*(s+1)))
		{
			for(i=0;i<24;i++)
			{
				for(j=0;j<8;j++)
				{
					if(tfont24[k].Msk[i*3]&(0x80<<j))
						LCD_DrawPoint(x+j,y+i,fc);
					else if(mode==0)
						LCD_DrawPoint(x+j,y+i,bc);
				}
				for(j=0;j<8;j++)
				{
					if(tfont24[k].Msk[i*3+1]&(0x80<<j))
						LCD_DrawPoint(x+j+8,y+i,fc);
					else if(mode==0)
						LCD_DrawPoint(x+j+8,y+i,bc);
				}
				for(j=0;j<8;j++)
				{
					if(tfont24[k].Msk[i*3+2]&(0x80<<j))
						LCD_DrawPoint(x+j+16,y+i,fc);
					else if(mode==0)
						LCD_DrawPoint(x+j+16,y+i,bc);
				}
			}
			return;
		}
	}
}
 
void LCD_ShowChinese32x32(uint16_t x,uint16_t y,uint8_t *s,uint16_t fc,uint16_t bc,uint8_t mode)
{
	uint16_t i,j,k;
	uint16_t num = sizeof(tfont32)/sizeof(typFNT_GB32);
	for(k=0;k<num;k++)
	{
		if((tfont32[k].Index[0]==*(s))&&(tfont32[k].Index[1]==*(s+1)))
		{
			for(i=0;i<32;i++)
			{
				for(j=0;j<8;j++)
				{
					if(tfont32[k].Msk[i*4]&(0x80<<j))
						LCD_DrawPoint(x+j,y+i,fc);
					else if(mode==0)
						LCD_DrawPoint(x+j,y+i,bc);
				}
				for(j=0;j<8;j++)
				{
					if(tfont32[k].Msk[i*4+1]&(0x80<<j))
						LCD_DrawPoint(x+j+8,y+i,fc);
					else if(mode==0)
						LCD_DrawPoint(x+j+8,y+i,bc);
				}
				for(j=0;j<8;j++)
				{
					if(tfont32[k].Msk[i*4+2]&(0x80<<j))
						LCD_DrawPoint(x+j+16,y+i,fc);
					else if(mode==0)
						LCD_DrawPoint(x+j+16,y+i,bc);
				}
				for(j=0;j<8;j++)
				{
					if(tfont32[k].Msk[i*4+3]&(0x80>>j))
						LCD_DrawPoint(x+j+24,y+i,fc);
					else if(mode==0)
						LCD_DrawPoint(x+j+24,y+i,bc);
				}
			}
			return;
		}
	}
}
 
void LCD_ShowChinese(uint16_t x,uint16_t y,uint8_t *s,uint16_t fc,uint16_t bc,uint8_t sizey,uint8_t mode)
{
	uint8_t step;
	if(sizey==16) step=16;
	else if(sizey==24) step=24;
	else if(sizey==32) step=32;
	else return;
 
	while(*s)
	{
		if(*s < 0x80)
		{
			LCD_ShowChar(x,y,*s,fc,bc,16,mode);
			x += 8;
			s++;
		}
		else
		{
			if(sizey==16)
				LCD_ShowChinese16x16(x,y,s,fc,bc,mode);
			else if(sizey==24)
				LCD_ShowChinese24x24(x,y,s,fc,bc,mode);
			else if(sizey==32)
				LCD_ShowChinese32x32(x,y,s,fc,bc,mode);
			x += step;
			s += 2;
		}
	}
}
 

/**
 * @brief  显示浮点数（手动拆分，无需 stdio.h，兼容 Proteus）
 * @param  x        : 起始横坐标
 * @param  y        : 起始纵坐标
 * @param  num      : 浮点数
 * @param  int_len  : 整数显示位数（若为负数，符号位占一位，请预留）
 * @param  frac_len : 小数显示位数（例如 2 表示显示两位小数）
 * @param  fc       : 字体颜色
 * @param  bc       : 背景颜色
 * @param  sizey    : 字体高度 (16/24/32)
 */
void LCD_ShowFloatNum(uint16_t x, uint16_t y, float num, uint8_t int_len, 
                      uint8_t frac_len, uint16_t fc, uint16_t bc, uint8_t sizey)
{
    uint8_t sizex = sizey / 2;
    int32_t int_part;          // 整数部分（32位以防溢出）
    uint32_t frac_part = 0;
    uint32_t frac_mult = 1;
    uint8_t i;
    uint8_t is_negative = 0;
    uint32_t temp;

    // --- 1. 处理负数 ---
    if (num < 0) {
        is_negative = 1;
        num = -num;
    }

    // --- 2. 分离整数与小数（带四舍五入）---
    int_part = (int32_t)num;
    for (i = 0; i < frac_len; i++) frac_mult *= 10;   // 计算倍数，如 frac_len=2 -> 100
    frac_part = (uint32_t)((num - int_part) * frac_mult + 0.5f);

    // 处理进位（如 1.999 -> 四舍五入后变 2.000）
    if (frac_part >= frac_mult) {
        int_part += 1;
        frac_part = 0;
    }

    // --- 3. 显示符号 ---
    if (is_negative) {
        LCD_ShowChar(x, y, '-', fc, bc, sizey, 0);
        x += sizex;
        if (int_len > 0) int_len--;   // 符号占一位，整数宽度减一
    }

    // --- 4. 显示整数部分（不足位补空格）---
    LCD_ShowIntNum(x, y, (uint16_t)int_part, int_len, fc, bc, sizey);
    x += sizex * int_len;

    // --- 5. 显示小数点 ---
    LCD_ShowChar(x, y, '.', fc, bc, sizey, 0);
    x += sizex;

    // --- 6. 显示小数部分（高位自动补零，固定长度）---
    if (frac_len > 0) {
        temp = frac_mult / 10;
        for (i = 0; i < frac_len; i++) {
            uint8_t digit = (frac_part / temp) % 10;
            LCD_ShowChar(x, y, '0' + digit, fc, bc, sizey, 0);
            x += sizex;
            temp /= 10;
        }
    }
}
//// 显示 3.14，整数占3位（含符号），小数2位，字体16
//LCD_ShowFloatNum(0, 0, 3.14, 3, 2, RED, BLACK, 16);
//// 输出: "  3.14"  (前面补两个空格)

//// 显示 -0.5，整数占2位，小数1位
//LCD_ShowFloatNum(0, 20, -0.5, 2, 1, RED, BLACK, 16);
//// 输出: "-0.5"
 
void LCD_SetWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1) {
    LCD_WriteCmd(0x2A);
    LCD_WriteDat8(0x00); LCD_WriteDat8(x0);
    LCD_WriteDat8(0x00); LCD_WriteDat8(x1);
    LCD_WriteCmd(0x2B);
    LCD_WriteDat8(0x00); LCD_WriteDat8(y0);
    LCD_WriteDat8(0x00); LCD_WriteDat8(y1);
    LCD_WriteCmd(0x2C);
}

void LCD_ShowPicture(uint16_t x, uint16_t y, uint16_t length, uint16_t width, const uint8_t pic[]) {
    uint16_t i, j, k = 0;
    LCD_SetWindow(x, y, x + length - 1, y + width - 1);  // 无偏移
    // 行优先：外层高度，内层宽度（与 LCD_Fill 一致）
    for (i = 0; i < width; i++) {
        for (j = 0; j < length; j++) {
            LCD_WriteDat8(pic[k * 2]);      // 高字节
            LCD_WriteDat8(pic[k * 2 + 1]);  // 低字节
            k++;
        }
    }
}
 
void LCD_test(void)
{
}
// /******************************************************************************
//      函数说明：显示图片
//      入口数据：x,y起点坐标
//                length 图片长度
//                width  图片宽度
//                pic[]  图片数组    
//      返回值：  无
//******************************************************************************/
//void LCD_ShowPicture(u16 x,u16 y,u16 length,u16 width,const u8 pic[])
//{
//	u16 i,j,k=0;
//	LCD_Address_Set(x,y,x+length-1,y+width-1);
//	for(i=0;i<length;i++)
//	{
//		for(j=0;j<width;j++)
//		{
//			LCD_WriteDat8(pic[k*2]);
//			LCD_WriteDat8(pic[k*2+1]);
//			k++;
//		}
//	}			
//}
//显示图片
void LCD_PicShow(void)
{
		if(clockState)
	{
		LCD_ShowPicture(32,48,64,64,gImage_open);//open
	}else{
		LCD_ShowPicture(32,48,64,64,gImage_close);//open
	}
			

}

void LCD_rc522(void)
{

}
