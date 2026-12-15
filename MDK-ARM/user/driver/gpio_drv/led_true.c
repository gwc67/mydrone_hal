#include "led_true.h"
#include "mesc.h"
#include "ano.h"
/* ==================  普通 gpio 的 驱动函数 ============== */

/* 0低电平 1高电平 */
static int led_gpio_set_raw(struct led_base* base, int32_t value) {
	struct led_gpio *me = CONTAINER_OF(base, struct led_gpio, base);
	HAL_GPIO_WritePin(me->gpio_port, me->gpio_pin, ((value != 0)? GPIO_PIN_SET : GPIO_PIN_RESET));
	return 0;
}	
/* 翻转逻辑 */
static int led_gpio_toggle(struct led_base* base) {
	struct led_gpio *me = CONTAINER_OF(base, struct led_gpio, base);
	HAL_GPIO_TogglePin(me->gpio_port, me->gpio_pin);
	return 0;
}	

static int led_gpio_set_active(struct led_base* base, bool active ) {
	struct led_gpio *me = CONTAINER_OF(base, struct led_gpio, base);

	GPIO_PinState pin_state = active ? (GPIO_PinState)me->gpio_active : (GPIO_PinState)!me->gpio_active;
	
	HAL_GPIO_WritePin(me->gpio_port, me->gpio_pin,  pin_state);
	return 0;
}	

/* =============== led pwm 而且是 ws2815 的驱动函数 ============= */

#define WS2812_BIT_0       75      // 0码占空比
#define WS2812_BIT_1       185     // 1码占空比

DEFINE_DMA_BUF_STATIC(uint16_t, dma_buf_off, WS2812_NUM_LEDS * 24 + 2);

static int led_pwm_set_color(struct led_base* base, uint32_t color)
{

	struct led_pwm_ws2815 *me = CONTAINER_OF(base, struct led_pwm_ws2815, base);
	
	for(uint8_t j = 0; j < WS2812_NUM_LEDS; j ++) {
		// 将24位颜色数据转换为PWM占空比序列
		for (int i = 0; i < 24; i++) {
			// 从最高位(MSB)开始处理
			uint8_t index = i + j * 24;
			if(index >= me->buf_len)
				break;

			if (color & (1 << (23 - i)))
				me->dma_buf[index] = WS2812_BIT_1;
			else 
				me->dma_buf[index] = WS2812_BIT_0;
		}
	}
	
	if (24 * WS2812_NUM_LEDS < me->buf_len) 
        	me->dma_buf[24 * WS2812_NUM_LEDS] = 0; 
	
	// 启动DMA传输

	// me->is_active = true;
	
	// // for(int i = 0; i < me->channel_num; i++)
	// // 	HAL_TIM_PWM_Start_DMA(me->tim_handle, me->channels[i], (uint32_t*)me->dma_buf, me->buf_len);	
	return 0;
	
}

static int led_pwm_set_active(struct led_base* base, bool active ) {

	struct led_pwm_ws2815 *me = CONTAINER_OF(base, struct led_pwm_ws2815, base);
	uint16_t *current_dma_ptr = active ? me->dma_buf : dma_buf_off; 

	for(int i = 0; i < me->channel_num; i++)
		HAL_TIM_PWM_Start_DMA(me->tim_handle, me->channels[i], (uint32_t *)current_dma_ptr, me->buf_len);	

	return 0;
}	

static int led_pwm_toggle(struct led_base* base) {

	struct led_pwm_ws2815 *me = CONTAINER_OF(base, struct led_pwm_ws2815, base);
	
	me->is_active = !me->is_active;

	uint16_t *current_dma_ptr = me->is_active ? me->dma_buf : dma_buf_off;


	
	for(int i = 0; i < me->channel_num; i++) 
		HAL_TIM_PWM_Start_DMA(me->tim_handle, me->channels[i], (uint32_t *)current_dma_ptr, me->buf_len);	

	return 0;
}

static inline void ws2815_fill_off_buffer(uint16_t *buf, uint8_t led_num, uint16_t buf_len)
{
    	uint16_t data_len = 24 * led_num;
    
    	// 使用 for 循环安全地按 16位 宽度赋值
	for (uint16_t i = 0; i < data_len && i < buf_len; i++)
		buf[i] = WS2812_BIT_0;
    
    	// 追加复位脉冲
	if (data_len < buf_len)
		buf[data_len] = 0;
}


static const led_ops_t led_gpio_ops = {
	.led_set_active = led_gpio_set_active,
	.led_set_raw = 	led_gpio_set_raw,
	.led_toggle = led_gpio_toggle,
	.led_set_color = NULL,
};

static const led_ops_t led_pwm_ws2815_ops = {
	.led_set_active = led_pwm_set_active,
	.led_set_raw = 	NULL,
	.led_toggle = led_pwm_toggle,
	.led_set_color = led_pwm_set_color,
};


int led_gpio_init(struct led_gpio *me, GPIO_TypeDef* gpio_port,
		uint16_t gpio_pin, GPIO_PinState gpio_active,
		const char* name)
{
	if(!me || !gpio_port)
		return -EINVAL;
	me->gpio_port = gpio_port;
	me->gpio_pin = gpio_pin;
	me->gpio_active = gpio_active;
	me->base.ops = &led_gpio_ops;
	me->base.name = name;
	return 0;
}

int led_pwm_ws2815_init(struct led_pwm_ws2815 *me, TIM_HandleTypeDef *tim_handle,
			const uint16_t* channels, uint8_t channel_num,
			uint16_t *dma_buf,uint16_t buf_len,
			const char* name)
{
	if(!me || !dma_buf || !tim_handle)
		return -EINVAL;
	
	me->tim_handle = tim_handle;
	me->dma_buf = dma_buf;
	me->buf_len = buf_len;
	me->channels = channels;
	me->channel_num = channel_num;
	me->base.name = name;
	me->base.ops = &led_pwm_ws2815_ops;

	ws2815_fill_off_buffer(dma_buf_off, WS2812_NUM_LEDS, ARRAY_SIZE(dma_buf_off));
	
	return 0;
}