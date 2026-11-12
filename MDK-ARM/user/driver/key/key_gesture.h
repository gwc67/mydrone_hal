#ifndef __KEY_GESTURE_H
#define __KEY_GESTURE_H
#include "main.h"
#include "slist.h"
enum {
    KEY_EVENT_SINGLE,
    KEY_EVENT_DOUBLE,
    KEY_EVENT_LONG,
    KEY_EVENT_REPEAT,
};

typedef void (* key_evt_cb)(uint8_t key_id, uint8_t key_evt);


struct key_subscribe {
	sys_snode_t node;
	key_evt_cb cb;
	const char *name;
};


void key_event_subscribe(struct key_subscribe *sub);

void key_event_unsubscribe(struct key_subscribe *sub);

void key_emit_event(uint8_t key_id, uint8_t key_evt);

/* 
 * 一键定义并注册按键订阅者 (FreeRTOS 版)
 * _name: 订阅者的唯一名称，用于生成变量名和函数名
 * _callback: 事件发生时的回调函数
 * _user_name: 订阅者的名字（字符串，用于调试）
 */
#define KEY_SUBSCRIBE_DEFINE(_name, _callback, _user_name)      \
    static struct key_subscribe _name##_sub_st = {           \
        .cb = _callback,                              \
        .name = _user_name,                                 \
    };                                                          \
                                                                \
    /* 注意：这里不能用 static，否则链接器可能无法在 .dvr.b4 段中找到它 */ \
    void _name##_sub_init(void)                                 \
    {                                                           \
        key_event_subscribe(&_name##_sub_st);                   \
    }                                                           \
                                                                \
    /* 调用你的 DRIVER_INIT_4 注册宏 */                         \
    DRIVER_INIT_4(_name##_sub_init)


#endif /* _KEY_GESTURE__H */