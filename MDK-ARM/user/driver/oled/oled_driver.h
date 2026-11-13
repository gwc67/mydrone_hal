#ifndef __OLED_DRIVER_H
#define __OLED_DRIVER_H

#include "main.h"

/*参数宏定义*********************/

/*FontSize参数取值*/
/*此参数值不仅用于判断，而且用于计算横向字符偏移，默认值为字体像素宽度*/
#define OLED_8X16				8
#define OLED_6X8				6

/*IsFilled参数数值*/
#define OLED_UNFILLED			0
#define OLED_FILLED				1

enum{
    DEC_1_PLACES = 1,
    DEC_2_PLACES,
    DEC_3_PLACES,
    DEC_4_PLACES,
    DEC_5_PLACES,
    DEC_6_PLACES,
};


void oled_update(void);
void oled_update_area(int16_t X, int16_t Y, uint8_t Width, uint8_t Height);

/*显存控制函数*/
void oled_clear(void);
void oled_clear_area(int16_t X, int16_t Y, uint8_t Width, uint8_t Height);
void oled_reverse(void);
void oled_reverse_area(int16_t X, int16_t Y, uint8_t Width, uint8_t Height);

/*显示函数*/
void oled_show_char(int16_t X, int16_t Y, char Char, uint8_t FontSize);
void oled_show_str(int16_t X, int16_t Y,const char *String, uint8_t FontSize);
void oled_show_num(int16_t X, int16_t Y, uint32_t Number, uint8_t Length, uint8_t FontSize);
void oled_show_signed_num(int16_t X, int16_t Y, int32_t Number, uint8_t Length, uint8_t FontSize);
void OLED_ShowHexNum(int16_t X, int16_t Y, uint32_t Number, uint8_t Length, uint8_t FontSize);
void OLED_ShowBinNum(int16_t X, int16_t Y, uint32_t Number, uint8_t Length, uint8_t FontSize);
void OLED_ShowFloatNum(int16_t X, int16_t Y, double Number, uint8_t IntLength, uint8_t FraLength, uint8_t FontSize);
void OLED_ShowChinese(int16_t X, int16_t Y, char *Chinese);
void OLED_ShowImage(int16_t X, int16_t Y, uint8_t Width, uint8_t Height, const uint8_t *Image);
void OLED_Printf(int16_t X, int16_t Y, uint8_t FontSize, char *format, ...);

/*绘图函数*/
void OLED_DrawPoint(int16_t X, int16_t Y);
uint8_t OLED_GetPoint(int16_t X, int16_t Y);
void OLED_DrawLine(int16_t X0, int16_t Y0, int16_t X1, int16_t Y1);
void OLED_DrawRectangle(int16_t X, int16_t Y, uint8_t Width, uint8_t Height, uint8_t IsFilled);
void OLED_DrawTriangle(int16_t X0, int16_t Y0, int16_t X1, int16_t Y1, int16_t X2, int16_t Y2, uint8_t IsFilled);
void OLED_DrawCircle(int16_t X, int16_t Y, uint8_t Radius, uint8_t IsFilled);
void OLED_DrawEllipse(int16_t X, int16_t Y, uint8_t A, uint8_t B, uint8_t IsFilled);
void OLED_DrawArc(int16_t X, int16_t Y, uint8_t Radius, int16_t StartAngle, int16_t EndAngle, uint8_t IsFilled);

void oled_print_float(int16_t x, int16_t y, 
                      const char *str1, float data, 
                      uint8_t decimal_places, const char *str2, 
                      uint8_t font_size);

void oled_print_int(int16_t x, int16_t y, 
                    const char *str1, int32_t data, 
                    const char *str2, uint8_t font_size);

void oled_print_str(int16_t x, int16_t y, 
		const char *str1, const char *str2,
		const char *str3, uint8_t font_size);
#endif /* _OLED_DRIVER__H */