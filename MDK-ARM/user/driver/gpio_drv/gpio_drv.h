#ifndef __GPIO_DRV_H
#define __GPIO_DRV_H

#include <stdint.h>
#include "main.h"   
struct gpio_base{
    const char* name;
};



enum gpio_blink_prio{
    GPIO_BLINK_PRIO_CRIT     = 0,
    GPIO_BLINK_PRIO_HIGH     = 10,
    GPIO_BLINK_PRIO_NORMAL   = 50,
    GPIO_BLINK_PRIO_LOW   = 100,
    GPIO_BLINK_PRIO_IDLE   = 255,
};


#define GPIO_DRV_ON     1
#define GPIO_DRV_OFF    0

extern struct gpio_base* g_led_blue;
extern struct gpio_base* g_led_green;
extern struct gpio_base* g_led_red;

int gpio_drv_toggle(struct gpio_base* base);
int gpio_drv_set(struct gpio_base* base,int value);
int gpio_drv_blink_stop(struct gpio_base* base);
int gpio_drv_blink(struct gpio_base* base,uint8_t times,uint16_t interval_ms,enum gpio_blink_prio priority);



#endif /* _GPIO_DRV__H */