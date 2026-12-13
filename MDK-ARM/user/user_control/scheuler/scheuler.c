#include "scheuler.h"
#include "FreeRTOS.h"
#include "semphr.h"
#include "usart.h"
#include "cmsis_os2.h"
#include "ring_buffer.h"
#include "uarts.h"
#include "driver_registry.h"
#include "mesc.h"
#include "task.h"
#include "timers.h"
#include "event.h"
#include "double_tree.h"
#include "ano.h"
#include "led_blinky.h"
#include "timer_drv/timer_drv.h"
#include "ano_device_lx.h"
#include "oled\oled_driver.h"
#include "value_to_str.h"
#include "uart_drv.h"
#include "menu.h"
#include "lx_sensor.h"
#include "sbus.h"
#include "ano_device_jesnano.h"
#include "ano_device_anoof.h"
#include "data_monitor.h"
#include "mydrone_hal_simulink.h"

extern QueueHandle_t      uart_tx_queue ;
extern QueueHandle_t      uart_rx_queue ;
extern QueueHandle_t      ano_tx_queue;
extern osThreadId_t 	task_1ms_nameHandle;
extern TaskHandle_t	xTimerEventTaskHandle;

//解决soft_timer下不易使用pq_push的问题
//tasknotify 比 消息队列开销更下
void task_timer_event(void *argument)
{
  	ulTaskNotifyTake(pdTRUE,portMAX_DELAY);
  
	uint32_t NotifyValue;
	xTimerEventTaskHandle = xTaskGetCurrentTaskHandle();
	for(;;)
	{
		if (xTaskNotifyWait(0x00, 0xFFFFFFFF, &NotifyValue, portMAX_DELAY) == pdTRUE) {
			if (NotifyValue & NOTIFY_BIT_10MS ) 
				prio_queue_push(EVT_TIMER_10MS,EVT_PRIO_HIGH,NULL,portMAX_DELAY);
			
			if (NotifyValue & NOTIFY_BIT_20MS ) 
				prio_queue_push(EVT_TIMER_20MS,EVT_PRIO_NORMAL, NULL, portMAX_DELAY);
			
			if (NotifyValue & NOTIFY_BIT_100MS ) 
				prio_queue_push(EVT_TIMER_100MS,EVT_PRIO_NORMAL, NULL, portMAX_DELAY);
			
			if (NotifyValue & NOTIFY_BIT_500MS ) 
				prio_queue_push(EVT_TIMER_500MS,EVT_PRIO_LOW, NULL, portMAX_DELAY);
			
			if (NotifyValue & NOTIFY_BIT_1000MS) 
				prio_queue_push(EVT_TIMER_1000MS,EVT_PRIO_LOW, NULL, portMAX_DELAY);
		
			}
	}

}
// ######################################################

void task_rx(void *argument)
{
	ulTaskNotifyTake(pdTRUE,portMAX_DELAY);
	struct uart_event_t rx_event;
	BaseType_t ret;

	for (;;)
	{
		ret = xQueueReceive(uart_rx_queue, &rx_event, portMAX_DELAY);
		if (rx_event.type_e == UART_EVENT_RX_DATA && ret == pdTRUE)
			uart_rx_analyze(rx_event.base);
		
	}
}

void task_tx(void *argument)
{

	ulTaskNotifyTake(pdTRUE,portMAX_DELAY);
	struct uart_event_t tx_event;
	BaseType_t ret;
	for (;;)
	{
		ret = xQueueReceive(uart_tx_queue, &tx_event, portMAX_DELAY);
		if (ret == pdTRUE)
		{
			uart_tx_callback(tx_event.base, tx_event.type_e);
		}
	}
}

void task_ano_send(void *argument)
{
	ulTaskNotifyTake(pdTRUE,portMAX_DELAY);
	struct ano_event ano_event;
	for (;;)
	{
		xQueueReceive(ano_tx_queue, &ano_event, portMAX_DELAY);
		ano_send_data(ano_event.me, ano_event.frame);
	}
}

void task_event(void *argument)
{

	ulTaskNotifyTake(pdTRUE,portMAX_DELAY);
	struct event event_rx;
	for(;;)
	{
		if (prio_queue_pop( &event_rx, portMAX_DELAY) == 0) {
			dispatch_event(&event_rx);
		}
	}
}


/* oled刷新线程 */
void oled_display(void *argument)
{
  	ulTaskNotifyTake(pdTRUE,portMAX_DELAY);
	ui_render_run();
}


/* ============================ 传感器轮询线程 =============================== */
void task_start(void);

/* 1ms 线程 */
void task_1ms(void *argument)
{

	driver_init_all();
	task_start();
	HAL_GPIO_WritePin(Radar_Ctrl_GPIO_Port,Radar_Ctrl_Pin,GPIO_PIN_SET);	/* 雷达初始化 */
	mydrone_hal_simulink_initialize();					/* matlab simulink 初始化 */
	for(;;)	{
		ulTaskNotifyTake(pdTRUE,portMAX_DELAY);
		mydrone_hal_simulink_step0();					/* matlab 逻辑 1ms */
		pwm_out_put();
  	}

}


void simulink_sample(void)
{
	struct radar_qua qua;
	jesnano_get_qua(&qua);
	mydrone_hal_simulink_U.qw = qua.qw_x10000 * 0.0001f;
	mydrone_hal_simulink_U.qx = qua.qx_x10000 * 0.0001f;
	mydrone_hal_simulink_U.qy = qua.qy_x10000 * 0.0001f;
	mydrone_hal_simulink_U.qz = qua.qz_x10000 * 0.0001f;

	
	
	
}

void task_10ms(void *argument)
{
	ulTaskNotifyTake(pdTRUE,portMAX_DELAY);
	TickType_t last_wake_time;
	last_wake_time = xTaskGetTickCount();
	for(;;)	{
		lx_fusion_task();
		rt_tar_task();
		sbus_sample();

		vTaskDelayUntil(&last_wake_time, pdMS_TO_TICKS(10));
  	}
}


void task_100ms(void *argument)
{
	ulTaskNotifyTake(pdTRUE,portMAX_DELAY);
	TickType_t last_wake_time;
	last_wake_time = xTaskGetTickCount();

	for (;;) {
		bat_sample();
		
		fc_state_switch_task();
		data_monitor_update_all();
		vTaskDelayUntil(&last_wake_time, pdMS_TO_TICKS(100));
	}

}


		// struct radar_speed spd;
		// jesnano_get_spd(&spd);
		// struct anoof1_spd of1_spd;
		// anoof1_spd_get(&of1_spd);
		// struct lx_vel fused_vel;
		// lx_get_fused_vel(&fused_vel);
		// struct radar_pos pos;
		// jesnano_get_pos(&pos);

		// char buf[10];
		// float_to_str_fast(buf,10,xTaskGetTickCount()*0.001f,3);
		// 		printk("%s,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\r\n",buf, 
		// 			of1_spd.of1_dx, of1_spd.of1_dy,
		// 			spd.spd_x_s,spd.spd_y_s,
		// 			fused_vel.vel_x,fused_vel.vel_y,
		// 			of1_spd.of_quality,
		// 			pos.z_s,anoof_get_alt(),mydrone_hal_simulink_Y.fused_distance);