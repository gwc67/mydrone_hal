#include "led_true.h"
#include "driver_registry.h"
#include "mesc.h"

struct led_pwm_ws2815 led_test;
struct led_base *g_led_test;
DEFINE_DMA_BUF_STATIC(uint16_t, dma_buf_test, 24 * WS2812_NUM_LEDS + 2);
static const uint16_t channels[4] = {
	TIM_CHANNEL_1,
	TIM_CHANNEL_2,
	TIM_CHANNEL_3,
	TIM_CHANNEL_4,
};


void led_board_init(void)
{
	led_pwm_ws2815_init(&led_test, &htim3, 
			channels, ARRAY_SIZE(channels),
			dma_buf_test, ARRAY_SIZE(dma_buf_test), "led_test1");
	g_led_test = &led_test.base;
}

DRIVER_INIT_1(led_board_init);

