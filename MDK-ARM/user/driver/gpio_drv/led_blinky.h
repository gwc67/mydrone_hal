#ifndef __LED_BLINKY_H
#define __LED_BLINKY_H

#include <stdint.h>
#include "leds.h"
#include "main.h"   

enum led_blinky_prio{
	LED_BLINK_PRIO_IDLE   	= 0,
	LED_BLINK_PRIO_LOW   	= 1,
	LED_BLINK_PRIO_NORMAL  = 10,
	LED_BLINK_PRIO_HIGH    = 50,
	LED_BLINK_PRIO_CRIT    = 255,
};


int led_blinky_stop(struct led_base* base);
int led_blinky_start(struct led_base *base, uint8_t times,
		uint16_t interval_ms, enum led_blinky_prio priority);

static inline int led_start_blinky_with_color(uint32_t color,uint8_t times,
		uint16_t interval_ms, enum led_blinky_prio priority) 
{
	led_set_color(g_led_ws2812, color);		/* 同步set_color */
	return led_blinky_start(g_led_ws2812, times, interval_ms, priority);
}

static inline void beep_short(void) 
{
	led_blinky_start(g_buzzer, 1, 300, LED_BLINK_PRIO_HIGH);
}

static inline void beep_short_2(void) 
{
	led_blinky_start(g_buzzer, 1, 500, LED_BLINK_PRIO_HIGH);
}
#endif /* _GPIO_DRV__H */