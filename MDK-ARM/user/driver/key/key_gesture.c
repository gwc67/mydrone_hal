#include "key.h"
#include "event.h"
#include "FreeRTOS.h"
#include "timers.h"
#include "mesc.h"
enum {
    KEY_EVENT_SINGLE_em,
    KEY_EVENT_DOUBLE_em,
    KEY_EVENT_LONG_em,
    KEY_EVENT_REPEAT_em,
};

enum {
    STATE_IDLE,
    STATE_WAIT_RELEASE,
    STATE_WAIT_DOUBLE,
    STATE_REPEAT,
};

struct key_runtime {
    uint8_t 	state;
    uint32_t    tick_ms;
};

static struct key_runtime run_times[KEY_CNT];

/* 定义长按、双击、连发的配置时间 */
#define LONG_CLICK_MS       800
#define DOUBLE_CLICK_MS     300
#define REPEAT_INTERVAL_MS  100

/* 由于原逻辑中只有单个长按/双击变量，这里使用全局定时器即可 */
static TimerHandle_t long_timer = NULL;
static TimerHandle_t double_timer = NULL;
static TimerHandle_t repeat_timer = NULL;

/* 记录当前正在处理长按/双击的按键 ID */
static uint8_t double_key_id;   /* 正在检测双击的按键 */
static uint8_t long_key_id;     /* 正在检测长按的按键 */
static uint8_t repeat_key_id;   /* 正在重复连发的按键 */


/* 前置声明 */
void emit_event(uint8_t id, uint8_t event_type)
{

}

/* ==================== 定时器回调 ==================== */

static void long_press_timer_cb(TimerHandle_t xTimer)
{
    if (long_key_id >= KEY_CNT) return;

    struct key_runtime *run = &run_times[long_key_id];
    if (run->state == STATE_WAIT_RELEASE) {
        run->state = STATE_REPEAT;
        emit_event(long_key_id, KEY_EVENT_LONG_em);

        /* 启动连发定时器（Auto-reload） */
        repeat_key_id = long_key_id;
        if (repeat_timer) {
            xTimerStart(repeat_timer, 0);
        }
    }
}

static void double_click_timer_cb(TimerHandle_t xTimer)
{
    if (double_key_id >= KEY_CNT) return;

    struct key_runtime *run = &run_times[double_key_id];
    if (run->state == STATE_WAIT_DOUBLE) {
        emit_event(double_key_id, KEY_EVENT_SINGLE_em);
        run->state = STATE_IDLE;
    }
}

static void repeat_timer_cb(TimerHandle_t xTimer)
{
    if (repeat_key_id >= KEY_CNT) return;

    struct key_runtime *run = &run_times[repeat_key_id];
    if (run->state == STATE_REPEAT) {
        emit_event(repeat_key_id, KEY_EVENT_REPEAT_em);
    }
}

/* ==================== 初始化与输入处理 ==================== */

void key_gesture_init(void)
{
    /* 创建单次定时器 */
    long_timer = xTimerCreate("key_long", pdMS_TO_TICKS(LONG_CLICK_MS), 
                                pdFALSE, NULL, long_press_timer_cb);
    double_timer = xTimerCreate("key_double", pdMS_TO_TICKS(DOUBLE_CLICK_MS), 
                                  pdFALSE, NULL, double_click_timer_cb);
    
    /* 连发定时器必须是自动重载模式 (pdTRUE) */
    repeat_timer = xTimerCreate("key_repeat", pdMS_TO_TICKS(REPEAT_INTERVAL_MS), 
                                  pdTRUE, NULL, repeat_timer_cb);
}

DRIVER_INIT_2(key_gesture_init);

/* 模拟你原来的 key_gesture_cb (在某个任务中执行) */
void key_gesture_cb(struct event *evt, void *sub_data)
{

	uint8_t key_id = (uintptr_t)evt->user;

    	if (key_id >= KEY_CNT) 
		return;

    	struct key_runtime *run_time = &run_times[key_id];
    
	/* FreeRTOS 获取毫秒时间戳 */
	uint32_t now_ms_ul = (uint32_t)(xTaskGetTickCount() * portTICK_PERIOD_MS);


    if (evt->id == EVT_KEY_PRESS) {
        /* 按下 */
        switch (run_time->state) {
        case STATE_IDLE:
            run_time->state = STATE_WAIT_RELEASE;
            run_time->tick_ms = now_ms_ul;
            
            /* 启动长按检测 */
            long_key_id = key_id;
            xTimerStart(long_timer, 0);
            break;

        case STATE_WAIT_DOUBLE:
            /* 双击！取消之前的单击检测 */
            xTimerStop(double_timer, 0);
            emit_event(key_id, KEY_EVENT_DOUBLE_em);
            run_time->state = STATE_IDLE;
            break;
        default:
            break;
        }
    } else if(evt->id == EVT_KEY_RELEASE) {
        /* 释放 */
        switch (run_time->state) {
        case STATE_WAIT_RELEASE:
            /* 短按释放：取消长按，启动双击检测 */
            xTimerStop(long_timer, 0);
            run_time->state = STATE_WAIT_DOUBLE;
            run_time->tick_ms = now_ms_ul;
            
            double_key_id = key_id;
            xTimerStart(double_timer, 0);
            break;

        case STATE_REPEAT:
            /* 长按后释放：停止重复 */
            xTimerStop(repeat_timer, 0);
            run_time->state = STATE_IDLE;
            break;
        default:
            break;
        }
    }
}

EVENT_SUBSCRIBE(EVT_KEY_PRESS,key_gesture_cb,NULL,EVT_PRIO_LOW);
EVENT_SUBSCRIBE(EVT_KEY_RELEASE,key_gesture_cb,NULL,EVT_PRIO_LOW);
