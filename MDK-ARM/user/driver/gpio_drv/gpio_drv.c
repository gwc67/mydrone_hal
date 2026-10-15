#include "gpio_drv.h"
#include "event.h"
#include "driver_registry.h"
#include <stdint.h>
#include "mesc.h"
#include "FreeRTOS.h"
#include "timers.h"
#include "semphr.h"

struct gpio_output{
    struct gpio_base base ;
    
    GPIO_TypeDef* gpio_port;
    uint16_t      gpio_pin;
    GPIO_PinState gpio_active;
    
    TimerHandle_t blink_timer;
    
    uint8_t blink_remainings;
    uint16_t blink_interval_ms;     /* 翻转间隔*/
    enum gpio_blink_prio blink_priority;

    SemaphoreHandle_t lock;
    
};


static struct gpio_output s_led_blue;
static struct gpio_output s_led_green;
static struct gpio_output s_led_red;

struct gpio_base* g_led_blue;
struct gpio_base* g_led_green;
struct gpio_base* g_led_red;


int gpio_drv_set(struct gpio_base* base,int value)
{

    if (!base) {
        return -EINVAL;
    }
    struct gpio_output* me = CONTAINER_OF(base, struct gpio_output, base);    
    
    HAL_GPIO_WritePin(me->gpio_port, me->gpio_pin,(GPIO_PinState)((value != 0)? me->gpio_active : !me->gpio_active));
    return 0;
}

int gpio_drv_toggle(struct gpio_base* base)
{
    struct gpio_output *me = CONTAINER_OF(base, struct gpio_output, base);

    HAL_GPIO_TogglePin(me->gpio_port, me->gpio_pin);

    return 0;
}

static void gpio_blink_work_handler(TimerHandle_t xTimer)
{
    struct gpio_output* me = (struct gpio_output*)pvTimerGetTimerID(xTimer);

    if (me == NULL) {
        return;
    }
    HAL_GPIO_TogglePin(me->gpio_port, me->gpio_pin);
    me->blink_remainings--;

    if (me->blink_remainings > 0) {
        /* 还没有闪完，重置定时器以触发下一次的翻转 */
        xTimerReset(xTimer,0);
    }

    /* 闪完了就自然结束，不再调度，工作停止 */
}

//
int gpio_drv_blink(struct gpio_base* base,uint8_t times,uint16_t interval_ms,enum gpio_blink_prio priority)
{
    struct gpio_output* me = CONTAINER_OF(base, struct gpio_output, base);

    if (times == 0 || interval_ms == 0) {
        return -EINVAL;
    }


    if (me->blink_remainings > 0 && priority >= me->blink_priority) {
        return -EBUSY;
    }
    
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
    
    HAL_GPIO_TogglePin(me->gpio_port, me->gpio_pin);

    me->blink_remainings--;

     if (me->blink_remainings>0) {
        //开启闪烁的线程
        xTimerStart(me->blink_timer,0);
     }
     return 0;

}

int gpio_drv_blink_stop(struct gpio_base* base)
{
    struct gpio_output* me = CONTAINER_OF(base, struct gpio_output, base);

    if (me->blink_timer != NULL) {
        xTimerStop(me->blink_timer,0);
    }
    me->blink_remainings = 0;
    return 0;
}


///
static int s_gpio_init(struct gpio_output* me,GPIO_TypeDef* port,uint16_t pin,GPIO_PinState active,const char* name)
{    
    if (!port) {
        return -ENODEV;
    }
    me->base.name = name;
    me->gpio_port = port;
    me->gpio_pin = pin;
    me->blink_remainings = 0;
    me->blink_timer = NULL;
    me->gpio_active = active;
    me->lock = xSemaphoreCreateMutex();
    if(me->lock == NULL)
    {
        return -ENOMEM;
    }

    HAL_GPIO_WritePin(me->gpio_port, me->gpio_pin,me->gpio_active );
    
    me->blink_timer = xTimerCreate(name, pdMS_TO_TICKS(1000),pdFALSE, (void*)me, gpio_blink_work_handler);

    if (me->blink_timer == NULL) {
        vSemaphoreDelete(me->lock);
        me->lock = NULL;
        return -ENOMEM;
    }    
    return 0;
}


void gpio_board_init(void)
{

    //蓝灯初始化
    int ret = s_gpio_init(&s_led_blue,LED_B_GPIO_Port,LED_B_Pin,GPIO_PIN_RESET,"led_blue");
    g_led_blue = &s_led_blue.base;
    if(ret != 0)
    {
        return;
    }

    //白灯初始化
    ret = s_gpio_init(&s_led_green,LED_G_GPIO_Port,LED_G_Pin,GPIO_PIN_RESET,"led_white");
    g_led_green = &s_led_green.base;
    if(ret != 0)
    {
        return;
    }

    ret = s_gpio_init(&s_led_red,LED_R_GPIO_Port,LED_R_Pin,GPIO_PIN_RESET,"led_red");
    g_led_red = &s_led_red.base;
    if(ret != 0)
    {
        return;
    }
}

DRIVER_INIT_1(gpio_board_init);