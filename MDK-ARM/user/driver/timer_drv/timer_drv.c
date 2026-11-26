#include "timer_drv.h"
#include "driver_registry.h"
#include "FreeRTOS.h"
#include "semphr.h"
#include "timers.h"
#include "main.h"
#include "tim.h"
TaskHandle_t xTimerEventTaskHandle = NULL;

static void s_timer_callback(TimerHandle_t xTimer)
{
  	uint32_t ulbitMask = (uint32_t)pvTimerGetTimerID(xTimer);
	if (xTimerEventTaskHandle != NULL)
		xTaskNotify(xTimerEventTaskHandle, ulbitMask, eSetBits);
	
  
}

void syster_timer_init(void)
{
	TimerHandle_t xtimer10ms = xTimerCreate("timer10ms",pdMS_TO_TICKS(10),pdTRUE,(void*)NOTIFY_BIT_10MS,s_timer_callback);
	TimerHandle_t xtimer20ms = xTimerCreate("timer20ms",pdMS_TO_TICKS(20),pdTRUE,(void*)NOTIFY_BIT_20MS,s_timer_callback);
	TimerHandle_t xtimer100ms = xTimerCreate("timer100ms",pdMS_TO_TICKS(100),pdTRUE,(void*)NOTIFY_BIT_100MS,s_timer_callback);
	TimerHandle_t xtimer500ms = xTimerCreate("timer500ms",pdMS_TO_TICKS(500),pdTRUE,(void*)NOTIFY_BIT_500MS,s_timer_callback);
	TimerHandle_t xtimer1000ms = xTimerCreate("timer1000ms",pdMS_TO_TICKS(1000),pdTRUE,(void*)NOTIFY_BIT_1000MS,s_timer_callback);

  	if (xtimer1000ms != NULL || xtimer500ms != NULL) {
		xTimerStart(xtimer10ms, 0);
		xTimerStart(xtimer20ms, 0);
		xTimerStart(xtimer100ms, 0);
		xTimerStart(xtimer500ms, 0);
		xTimerStart(xtimer1000ms, 0);
 	 }
}
DRIVER_INIT_4(syster_timer_init);

void handware_timer_init(void)
{
    HAL_TIM_Base_Start_IT(&htim16);
}
DRIVER_INIT_1(handware_timer_init);


void soft_timer_start(struct soft_timer *timer, uint32_t timeout_ms)
{
	// 如果定时器已经在运行，直接返回，绝不覆盖！
	if (timer->is_active)
		return; 

	timer->start_tick = xTaskGetTickCount();
	timer->timeout_ms = timeout_ms;
	timer->is_active = true;
}

bool soft_timer_is_expired(struct soft_timer *timer)
{
    	if (!timer->is_active) 
    		return false;

	if ((xTaskGetTickCount() - timer->start_tick) >= timer->timeout_ms) {
		timer->is_active = false;
		return true;
	}
	return false;
}


