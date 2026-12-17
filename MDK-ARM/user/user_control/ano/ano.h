#ifndef __ANO_H
#define __ANO_H
#include <stdint.h>
#include "event.h"
#include "FreeRTOS.h"
#include "queue.h"

extern QueueHandle_t      ano_tx_queue;

enum {
	PRINTK_COLOR_BLACK = 0,
	PRINTK_COLOR_RED = 1,
	PRINTK_COLOR_GREEN = 2,
};

struct ano_base
{
    const char* name;
};

enum {
    CHECK_0BACK_STOP,
    CHECK_0BACK_BEGIN,
};

struct ano_ck {
    uint8_t id_uc;
    uint8_t sc_uc;
    uint8_t ac_uc;
};


struct ano_cmd{
    uint8_t cid;
    uint8_t cmds[10];   	
};

struct ano_par{
    uint16_t par_id_us;
    int32_t par_val_l;
};

typedef struct ano_base ano_base;

struct ano_event
{
    struct ano_base* me;
    uint8_t frame;   
};

static inline void ano_put_event(struct ano_base* me,uint8_t frame)
{
    struct ano_event event = {.me = me ,frame = frame};
    xQueueSend(ano_tx_queue,&event,0);
}


typedef void (*ano_receive_anl_t)(uint8_t* data,uint8_t len8);
typedef void (*ano_add_send_data_t)(uint8_t frame,uint8_t *cnt_ptr,uint8_t* data);
typedef void (*ano_send_buffer_t)(uint8_t *data,uint8_t len8);    //不同设备的指针对应的特殊指针


extern struct ano_base *g_com_ano;
extern struct ano_base *g_lx_ano;
extern struct ano_base *g_of_ano;
extern struct ano_base *g_jesnano_ano;
extern struct ano_base *g_ground_ano;


int ano_send_cmd(struct ano_base*me, struct ano_cmd* cmd_pst);
int ano_set_send2check(struct ano_base* base, uint8_t id, uint8_t sc, uint8_t ac);
int ano_set_par(struct ano_base*me, struct ano_par* par_pst);
int ano_set_send_id(struct ano_base* base,uint8_t frame,enum event_id event_id,uint8_t sub_prio);
int ano_send_data(struct ano_base* me, uint8_t frame);
int ano_get_send2check(struct ano_base* base , struct ano_ck* ck_pst);
int ano_get_cmd(struct ano_base *me,struct ano_cmd* cmd_pst);
int ano_get_par(struct ano_base *me,struct ano_par* par_pst);
int ano_clear_wait(struct ano_base* me);
uint8_t ano_get_wait_ck(struct ano_base* base);
int ano_register_callback(ano_base* me,ano_receive_anl_t receive_anl,ano_add_send_data_t add_send_data,ano_send_buffer_t send_buffer);
int ano_check_0back(struct ano_base*me);
int ano_check_frame(uint8_t *data, uint8_t len8);
int ano_printf(struct ano_base* base, const char *str, int32_t value);
int ano_print_str(struct ano_base* base, const char *str, uint8_t color);

static inline void printk_value(const char *str, int32_t value)
{
	ano_printf(g_com_ano, str, value);
}

static inline void printk(const char* str, uint8_t color)
{
	ano_print_str(g_com_ano, str, color);
}

#endif
