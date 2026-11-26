#ifndef __EVENT_H
#define __EVENT_H

#include "main.h"
#include "driver_registry.h"
#include "mesc.h"
#define  HIGH_PRIO_QUEUE_SIZE 16
#define  NORMAL_PRIO_QUEUE_SIZE 32

typedef int16_t sub_id_t  ;

enum event_id
{
	EVT_NONE,
	EVT_TIMER_10MS,
	EVT_TIMER_20MS,
	EVT_TIMER_100MS,
	EVT_TIMER_500MS,
	EVT_TIMER_1000MS,
	EVT_KEY_PRESS,
	EVT_KEY_RELEASE,
};

enum {
	SUB_PRIO_HIGH3 = 0,
	SUB_PRIO_HIGH2,  
	SUB_PRIO_HIGH1,
	SUB_PRIO_HIGH,
	SUB_PRIO_NORMAL3,
	SUB_PRIO_NORMAL2,
	SUB_PRIO_NORMAL1,
	SUB_PRIO_NORMAL,
	SUB_PRIO_SUM,
};

// 定义优先级枚举，数值越大，优先级越高
enum event_prio
{
	EVT_PRIO_LOW,
	EVT_PRIO_NORMAL,
	EVT_PRIO_HIGH,
	EVT_PRIO_MAX  // 用于记录队列总数
};

struct event {
	enum event_id id;
	enum event_prio prio;
	void *user;
	uint32_t seq;
};


typedef void (*event_handler_t)(struct event* e, void *sub_user);
/* 这里的user 是 订阅者的user ，而不是发布者的user */
sub_id_t event_subscribe(enum event_id id, event_handler_t handler, void *sub_user, uint8_t priority);

void dispatch_event(struct event *e);

int event_desubscribe(sub_id_t handler);


#define EVENT_SUBSCRIBE(id, fn, usr, prio)                         	\
    static void __evt_sub_init_f_##id##_##fn(void)                      \
    {                                                                   \
        sub_id_t _sid = event_subscribe((id), (fn), (usr), (prio));     \
        assert_param(_sid >= 0);                                        \
        ARG_UNUSED(_sid);                                               \
    }                                                                   \
    DRIVER_INIT_4(__evt_sub_init_f_##id##_##fn)

#endif
