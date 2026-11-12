#include "key.h"
#include "event.h"
#include "FreeRTOS.h"
#include "timers.h"
#include "mesc.h"
#include "double_tree.h"
#include "driver_registry.h"

// 因为之后的key_id 需要传入，不可以完全使用
struct key_hw {
    GPIO_TypeDef *port;
    uint16_t      pin;
    bool          active_high;
};

static const struct key_hw key_map[KEY_CNT] = {
    [KEY_0]   = {.port = Key1_GPIO_Port,.pin = Key1_Pin,.active_high = true},
    [KEY_1]   = {.port = Key2_GPIO_Port,.pin = Key2_Pin,.active_high = false},  
    [KEY_2]   = {.port = Key3_GPIO_Port,.pin = Key3_Pin,.active_high = true}, 
    [KEY_3]   = {.port = Key4_GPIO_Port,.pin = Key4_Pin,.active_high = true},
};


enum {
    STATE_IDLE_em,
    STATE_WAIT_RELEASE_em,
    STATE_WAIT_DOUBLE_em,
    STATE_REPEAT_em,
};

struct key_runtime {
	uint32_t tick;
	uint16_t state;
	bool pressed;
	TimerHandle_t key_timer;
};

static struct key_runtime key_runtime[KEY_CNT];



static uint8_t key_get_id(uint16_t gpio_pin)
{
	for (int i = 0; i < ARRAY_SIZE(key_map); i++) {
		if(key_map[i].pin == gpio_pin)
			return i;
	}

	return 0;
}


static void key_debounce_cb(TimerHandle_t xTimer)
{
	uint32_t key_id = (uint32_t)pvTimerGetTimerID(xTimer);

	uint8_t current_level = HAL_GPIO_ReadPin(key_map[key_id].port,key_map[key_id].pin);

	if (current_level == key_map[key_id].active_high) 
		prio_queue_push(EVT_KEY_PRESS,EVT_PRIO_LOW,(void *)&key_map[key_id],0);
	
}



void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	uint8_t key_id = key_get_id(GPIO_Pin);

	BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    	xTimerResetFromISR(key_runtime[key_id].key_timer, &xHigherPriorityTaskWoken);
    	portYIELD_FROM_ISR(xHigherPriorityTaskWoken);

}


/*  =============================== key基本硬件初始化 ==========================  */
static int key_init(struct key_runtime* me, uint8_t key_id,const char *name)
{

	if(!me)
		return -EINVAL;
	
	me->key_timer = xTimerCreate(name, pdMS_TO_TICKS(20), 
				pdFALSE, (void *)(uintptr_t)key_id, 
				key_debounce_cb);
	configASSERT(me->key_timer != NULL);

	CHECKIF(me->key_timer == NULL)
		return -ENODEV;

	me->state = STATE_IDLE_em;
	
	return 0;
}

void key_board_init(void)
{
	int ret;
	ret = key_init(&key_runtime[KEY_0],KEY_0,"key_0");
	if (ret != 0)
		return;
	key_init(&key_runtime[KEY_1],KEY_1,"key_2");
	if (ret != 0)
		return;
	key_init(&key_runtime[KEY_2],KEY_2,"key_3");
	if (ret != 0)
		return;
	key_init(&key_runtime[KEY_3],KEY_3,"key_4");
}

DRIVER_INIT_1(key_board_init);



