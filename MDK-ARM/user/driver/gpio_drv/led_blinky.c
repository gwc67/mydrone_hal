#include "led_blinky.h"
#include "event.h"
#include "driver_registry.h"
#include <stdint.h>
#include "mesc.h"
#include "FreeRTOS.h"
#include "timers.h"
#include "semphr.h"
#include "ano.h"

struct blinky_task {
	struct led_base* base ;
	TimerHandle_t blink_timer;
	enum led_blinky_prio blink_priority;    
	uint16_t blink_interval_ms;     /* 翻转间隔*/
	uint8_t blink_remainings;
	bool is_used;
};

#define MAX_BLINKY_TASKS 4
/* 分配任务池 */
static struct blinky_task blinky_pool[MAX_BLINKY_TASKS];

/* 根据 led_base 指针 ， 查找或者分配一共blinky_task */
static struct blinky_task *get_blinky_task(struct led_base *led)
{
	struct blinky_task *free_slot = NULL;

	for(int i = 0; i < MAX_BLINKY_TASKS; i++) {
		/* 1.返回同一个类型的led 闪烁任务 */
		if(blinky_pool[i].is_used && blinky_pool[i].base == led)
			return &blinky_pool[i];
		
		/* 2.记录录第一个空闲的槽位 */
		if(!blinky_pool[i].is_used && free_slot == NULL)
			free_slot = &blinky_pool[i];
	}

	CHECKIF(free_slot) {
		memset(free_slot, 0, sizeof(struct blinky_task));
		free_slot->base = led;
		free_slot->is_used = true;
	}

	return free_slot;
}



static void blinky_work_handler(TimerHandle_t xTimer)
{
    	struct blinky_task* me = (struct blinky_task*)pvTimerGetTimerID(xTimer);

	CHECKIF(me == NULL)
		return;
	
	me->blink_remainings--;

	if (me->blink_remainings > 0) {
		led_toggle(me->base);
		xTimerReset(xTimer,0);
	} else if (me->blink_remainings == 0 ){
		led_set_active(me->base, false);
	}
}

int led_blinky_start(struct led_base *base, uint8_t times,
		uint16_t interval_ms, enum led_blinky_prio priority)
{

	if (!base || times == 0 || interval_ms == 0)
		return -EINVAL;

	struct blinky_task *me = get_blinky_task(base);

	CHECKIF(!me)
		return -ENOMEM;
	
	/* 由于memset 导致 初始优先级必定为0，为了保持一致性，所有数值越大优先级越高 */
	if (me->blink_remainings > 0 && priority <= me->blink_priority)
		return -EBUSY;
	
	if (me->blink_timer != NULL) {

		xTimerChangePeriod(me->blink_timer, pdMS_TO_TICKS(interval_ms), 0);
		xTimerStop(me->blink_timer,0);
	}
	/* 
	* 一次“闪烁” = 亮 + 灭，需要 2 次翻转。
	* 所以总翻转次数 = times * 2。
	* 
	* 初始状态假设 LED 是灭的（由 gpio_output_init 的 mode 决定）。
	* 第一次翻转 → 亮。
	* 第二次翻转 → 灭。
	* ...
	*/

	me->blink_remainings = times * 2;
	me->blink_interval_ms = interval_ms;
	me->blink_priority = priority;

	led_toggle(me->base);
	
	xTimerStart(me->blink_timer,0);				/* 如果发现运行不了，需要在freertos_config里面调整其的软定时器的队列数量 */



     	return 0;

}

int led_blinky_stop(struct led_base* base)
{
    	struct blinky_task *me = get_blinky_task(base);

	CHECKIF(me->blink_timer) 
		xTimerStop(me->blink_timer,0);
	me->blink_remainings = 0;

	return 0;
}


///
/**
 * led_blink_bind - 为 LED 绑定闪烁控制器
 * @led: LED 基类指针
 * 
 * 返回值: 0 成功, 负值失败
 * 说明: 必须在系统初始化阶段调用，提前创建好软件定时器
 */
int led_blink_bind(struct led_base *led, const char* name)
{
	if (!led) 
		return -EINVAL;

	struct blinky_task *me = get_blinky_task(led); 
	if (!me) 
		return -ENOMEM;

	me->blink_timer = xTimerCreate(name, pdMS_TO_TICKS(1000),  // 默认周期，后续可改
				pdFALSE,(void*)me, blinky_work_handler);

	if (!me->blink_timer) {
		me->is_used = false; // 创建失败，释放槽位
		return -ENOMEM;
	}

    	return 0;
}

void led_blinky_init(void)
{
	led_blink_bind(g_led_ws2812, "ws2812_blinky");
	led_blink_bind(g_buzzer, "buzzer_blinky");
	led_blink_bind(g_lazzer, "lazzer_blinky");
}

DRIVER_INIT_2(led_blinky_init);