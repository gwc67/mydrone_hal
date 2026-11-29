#include "led_true.h"
#include "driver_registry.h"
#include "mesc.h"

/* ===============  彩色灯带 ws2812 初始化 ============== */
struct led_pwm_ws2815 led_ws2812;
struct led_base *g_led_ws2812;
DEFINE_DMA_BUF_STATIC(uint16_t, dma_buf_test, 24 * WS2812_NUM_LEDS + 2);
static const uint16_t channels[4] = {
	TIM_CHANNEL_1,
	TIM_CHANNEL_2,
	TIM_CHANNEL_3,
	TIM_CHANNEL_4,
};

/* =============== GPIO 灯 初始化 ================= */
static struct led_gpio s_led_blue;
static struct led_gpio s_led_green;
static struct led_gpio s_led_red;
static struct led_gpio buzzer;
static struct led_gpio lazzer;

struct led_base *g_led_blue;
struct led_base *g_led_green;
struct led_base *g_led_red;
struct led_base *g_buzzer;
struct led_base *g_lazzer;




void led_board_init(void)
{
	int ret = led_pwm_ws2815_init(&led_ws2812, &htim3, 
			channels, ARRAY_SIZE(channels),
			dma_buf_test, ARRAY_SIZE(dma_buf_test), "led_test1");
	g_led_ws2812 = &led_ws2812.base;

	if(ret != 0)
		return;	

	ret = led_gpio_init(&s_led_blue, LED_B_GPIO_Port, LED_B_Pin, GPIO_PIN_SET, "led_blue");
    	g_led_blue = &s_led_blue.base;
	if(ret != 0)
		return;
	ret = led_gpio_init(&s_led_green, LED_G_GPIO_Port, LED_G_Pin, GPIO_PIN_SET, "led_white");
	g_led_green = &s_led_green.base;
	if(ret != 0)
		return;

	ret = led_gpio_init(&s_led_red, LED_R_GPIO_Port, LED_R_Pin, GPIO_PIN_SET, "led_red");
	g_led_red = &s_led_red.base;
	if(ret != 0)
		return;
	ret = led_gpio_init(&buzzer, GPIOB, GPIO_PIN_9, GPIO_PIN_SET, "buzzer");
	g_buzzer = &buzzer.base;
	if(ret != 0)
		return;

	ret = led_gpio_init(&lazzer, Lazer_GPIO_Port, Lazer_Pin, GPIO_PIN_SET, "lazzer");
	g_lazzer = &lazzer.base;
	if(ret != 0)
		return;
		
	
}

DRIVER_INIT_1(led_board_init);

