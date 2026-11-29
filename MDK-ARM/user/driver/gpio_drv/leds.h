#ifndef __LEDS_H
#define __LEDS_H

#include "led_base.h"

extern struct led_base *g_led_ws2812;
extern struct led_base *g_led_blue;
extern struct led_base *g_led_green;
extern struct led_base *g_led_red;
extern struct led_base *g_buzzer;

#endif /* _LEDS__H */