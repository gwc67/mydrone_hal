#ifndef __LED_BASE_H
#define __LED_BASE_H

#include "main.h"


/* 
 * 颜色定义 (WS2812 GRB 格式)
 * 格式: 0x00GGRRBB (G=Green, R=Red, B=Blue)
 */
#define LED_COLOR_BLACK     0x000000UL          /* 黑色 */
#define LED_COLOR_WHITE     0xFFFFFFUL          /* 白色 */
#define LED_COLOR_RED       0x00FF00UL          /* 红色 (原RGB: 0xFF0000) */
#define LED_COLOR_GREEN     0xFF0000UL          /* 绿色 (原RGB: 0x00FF00) */
#define LED_COLOR_BLUE      0x0000FFUL          /* 蓝色 */
#define LED_COLOR_YELLOW    0xFFFF00UL          /* 黄色 (原RGB: 0xFFFF00) */
#define LED_COLOR_CYAN      0xFF00FFUL          /* 青色 (原RGB: 0x00FFFF) */
#define LED_COLOR_MAGENTA   0x00FFFFUL          /* 紫色 (原RGB: 0xFF00FF) */
#define LED_COLOR_ORANGE    0x80FF00UL          /* 橙色 (原RGB: 0xFF8000) */

#define WS2812_NUM_LEDS 4 			/* 一个WS2812的灯带上面共有4个灯珠，共有4个灯带 */

typedef struct led_base led_base;

typedef struct {
    	int (*led_set_raw)(led_base* me, int32_t value);	/* 0低电平 1高电平 */
    	int (*led_set_active)(led_base* me, bool active);	/* 针对普通led */
	int (*led_set_color)(led_base* me, uint32_t color); /* 针对可调光的led系统 */
	int (*led_toggle)(led_base* me); /* 针对可调光的led系统 */
} led_ops_t;

struct led_base {
	const char* name;
   	const led_ops_t* ops;
};


int led_set_raw(led_base* me, int32_t value); 

int led_set_active(led_base* me, bool active); 

int led_set_color(led_base* me, uint32_t color); 

int led_toggle(led_base* me); 


#endif /* _LED_BASE__H */