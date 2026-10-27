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
#include "gpio_drv.h"
#include "timer_drv/timer_drv.h"
#include "ano_device_lx.h"
#include "oled\oled_driver.h"
#include "value_to_str.h"

extern QueueHandle_t      uart_tx_queue ;
extern QueueHandle_t      uart_rx_queue ;
extern QueueHandle_t      ano_tx_queue;
extern osThreadId_t task_1ms_nameHandle;
extern TaskHandle_t xTimerEventTaskHandle;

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
      if (NotifyValue & NOTIFY_BIT_10MS ) {
        pq_push_simple(EVT_TIMER_10MS,EVT_PRIO_HIGH,portMAX_DELAY);
      }
      if (NotifyValue & NOTIFY_BIT_20MS ) {
        pq_push_simple(EVT_TIMER_20MS,EVT_PRIO_NORMAL,portMAX_DELAY);
      }
      if (NotifyValue & NOTIFY_BIT_100MS ) {
        pq_push_simple(EVT_TIMER_100MS,EVT_PRIO_NORMAL,portMAX_DELAY);
      }
      if (NotifyValue & NOTIFY_BIT_500MS ) {
        pq_push_simple(EVT_TIMER_500MS,EVT_PRIO_LOW,portMAX_DELAY);
      }
      if (NotifyValue & NOTIFY_BIT_1000MS) {
        pq_push_simple(EVT_TIMER_1000MS,EVT_PRIO_LOW,portMAX_DELAY);
      }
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
        {
            uart_rx_analyze(rx_event.base);
        }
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
    struct ano_event_t ano_event;
    for (;;)
    {
        xQueueReceive(ano_tx_queue, &ano_event, portMAX_DELAY);
        ano_send_data(ano_event.me, ano_event.frame);
    }
}

//这个队列内部应该是有 *号解引用指针的，将数据copy进队列里面
void task_event(void *argument)
{

  ulTaskNotifyTake(pdTRUE,portMAX_DELAY);
  struct event_t receiveEvent;
  for(;;)
  {
    if (pq_pop( &receiveEvent, portMAX_DELAY)) {
      dispatch_event(&receiveEvent);
    }
  }
}

void task_start(void);

static uint32_t s_count32;
static uint32_t s_count16;
void task_1ms(void *argument)
{
  /* USER CODE BEGIN task_1ms */
  driver_init_all();
  task_start();
  /* Infinite loop */
  for(;;)
  {
    ulTaskNotifyTake(pdTRUE,portMAX_DELAY);

    s_count32++;
    s_count16++;
    if(s_count32 == 50)
    {
	s_count32 = 0;

	static float tmp = 1.1f;

	// tmp += 0.001f;

	char buf[10];
	
	
      	// gpio_drv_toggle(g_led_red);
	oled_clear();
	// float_to_str_fast(buf,10,tmp,3);

	// oled_show_str(0,0,buf,OLED_8X16);
	
	OLED_Printf(0,0,OLED_8X16, "hello gzd %d",s_count16); 
	// OLED_Printf(0,16,OLED_8X16,"hello gzd  %d",s_count16); 
	// OLED_Printf(0,32,OLED_8X16,"hello gzd  %d",s_count16); 
	// OLED_Printf(0,48,OLED_8X16,"hello gzd  %d",s_count16); 
	oled_update();
	
    }

    // gpio_drv_blink(g_led_red, 2, 500, GPIO_BLINK_PRIO_LOW);
    // gpio_drv_blink(g_led_blue, 2, 500, GPIO_BLINK_PRIO_LOW);
    // gpio_drv_blink(g_led_green, 2, 500, GPIO_BLINK_PRIO_LOW);

  }
  /* USER CODE END task_1ms */
}
