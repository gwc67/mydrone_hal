#ifndef __LED_TRUE_H
#define __LED_TRUE_H

#include "led_base.h"
#include "tim.h"

struct led_gpio {
	struct led_base base ;
	GPIO_TypeDef* gpio_port;
	GPIO_PinState gpio_active;
	uint16_t      gpio_pin;
};

struct led_pwm_ws2815 {
	struct led_base base ;
	uint16_t *dma_buf;
	const uint16_t* channels;
	TIM_HandleTypeDef *tim_handle;
	uint16_t buf_len;
	bool is_active;
	uint8_t channel_num;
};

int led_gpio_init(struct led_gpio *me, GPIO_TypeDef* gpio_port,
		uint16_t gpio_pin, GPIO_PinState gpio_active,
		const char* name);
int led_pwm_ws2815_init(struct led_pwm_ws2815 *me, TIM_HandleTypeDef *tim_handle,
			const uint16_t* channels, uint8_t channel_num,
			uint16_t *dma_buf,uint16_t buf_len,
			const char* name);

#endif /* _LED_TRUE__H */