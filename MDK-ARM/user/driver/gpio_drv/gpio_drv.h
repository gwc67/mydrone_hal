#ifndef __GPIO_DRV_H
#define __GPIO_DRV_H

#include <stdint.h>
#include "leds.h"
#include "main.h"   
struct blink_base{
    const char* name;
};



enum gpio_blink_prio{
	GPIO_BLINK_PRIO_IDLE   	= 0,
	GPIO_BLINK_PRIO_LOW   	= 1,
	GPIO_BLINK_PRIO_NORMAL  = 10,
	GPIO_BLINK_PRIO_HIGH    = 50,
	GPIO_BLINK_PRIO_CRIT    = 255,
};


int gpio_drv_blink_stop(struct led_base* base);
int gpio_drv_blink(struct led_base *base, uint8_t times,
		uint16_t interval_ms, enum gpio_blink_prio priority);


#endif /* _GPIO_DRV__H */