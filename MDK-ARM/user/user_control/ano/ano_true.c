#include "ano_true.h"
#include "mesc.h"
#include "FreeRTOS.h"
#include "semphr.h"
#include "event.h"
#include "ano.h"
extern QueueHandle_t      ano_tx_queue;
//对应匿名定时发送，使用的是订阅机制，走的是统一订阅事件
//匿名接受，使用的rx和tx单独的队列机制
static void s_ano_event_callback(struct event *e,void* sub_user)
{

    struct ano_event* event = (struct ano_event*)sub_user;

    if (event->frame == 0xe0) {
        struct ano_device* me = CONTAINER_OF(event->me, struct ano_device, base);      
        me->frame->check_repeat.repeat++;
        if (me->frame->check_repeat.repeat>= 5) {
               me->frame->check_repeat.repeat = 0;
               me->frame->check_repeat.wait_ck = 0;
               event_desubscribe(me->sub_id);
               return;
        }
    }
    xQueueSend(ano_tx_queue,event,0);
}

int ano_send_data(struct ano_base* base,uint8_t frame)
{
    struct ano_device* me = CONTAINER_OF(base, struct ano_device, base);
    
    uint8_t cnt = 0;
    uint8_t tx_buffer[FRAME_MAX_LENGTH] = {0};

    tx_buffer[cnt++] = 0xAA;
    tx_buffer[cnt++] = 0xFF;
    tx_buffer[cnt++] = frame;
    tx_buffer[cnt++] = 0;

    CHECKIF(me->add_send_data) {
        me->add_send_data(frame,&cnt,tx_buffer);
    }

    tx_buffer[3] = cnt - 4;
    

    uint8_t check_sum1 = 0; 
    uint8_t check_sum2 = 0;

    for (uint8_t i = 0; i < cnt; i++) {
        check_sum1 += tx_buffer[i];
        check_sum2 += check_sum1;
    }

    tx_buffer[cnt++] = check_sum1;
    tx_buffer[cnt++] = check_sum2;

    if (me->frame->check_repeat.wait_ck == 0 && frame == 0xe0) {
        me->frame->send2check.id_uc = frame;
        me->frame->send2check.sc_uc = check_sum1;
        me->frame->send2check.ac_uc = check_sum2;
        me->sub_id = event_subscribe(EVT_TIMER_1000MS, s_ano_event_callback, &me->frame->ano_event_p[0xe0],SUB_PRIO_HIGH1);
        me->frame->check_repeat.wait_ck = 1;
    }

    CHECKIF(me->send_buffer)
    {
        me->send_buffer(tx_buffer,cnt);
    }

    return 0;

}


int ano_send_cmd(struct ano_base* base ,struct ano_cmd* cmd_pst)
{
    struct ano_device *me = CONTAINER_OF(base,struct ano_device,base);
    me->frame->send_cmd = *cmd_pst;

    struct ano_event event = {.frame = 0xe0,.me = base};
    xQueueSend(ano_tx_queue, &event,0);
    return 0;
}

int ano_set_send2check(struct ano_base* base, struct ano_ck* ck_pst)
{
    struct ano_device *me = CONTAINER_OF(base,struct ano_device,base);
    me->frame->send2check = *ck_pst;


    struct ano_event event = {.frame = 0x00,.me = base};
    xQueueSend(ano_tx_queue, &event,0);
    return 0;
}

int ano_set_par(struct ano_base* base, struct ano_par* par_pst)
{
    struct ano_device *me = CONTAINER_OF(base,struct ano_device,base);
    me->frame->par_data = *par_pst;
    
    struct ano_event event = {.frame = 0xe2,.me = base};
    xQueueSend(ano_tx_queue, &event,0);
    return 0;
}


int ano_get_send2check(struct ano_base* base , struct ano_ck* ck_pst)
{
    struct ano_device *me = CONTAINER_OF(base,struct ano_device,base);
    *ck_pst = me->frame->send2check;
    return 0;
}

int ano_get_cmd(struct ano_base* base , struct ano_cmd* cmd_pst)
{
    struct ano_device *me = CONTAINER_OF(base,struct ano_device,base);
    *cmd_pst = me->frame->send_cmd;
    return 0;
}

int ano_get_par(struct ano_base* base , struct ano_par* par_pst)
{
    struct ano_device *me = CONTAINER_OF(base,struct ano_device,base);
    *par_pst = me->frame->par_data;
    return 0;
}

int ano_data_setWts(struct ano_base* base,uint8_t frame)
{
    struct ano_device *me = CONTAINER_OF(base,struct ano_device,base);
    struct ano_event event = {.frame = frame,.me = base};
    xQueueSend(ano_tx_queue, &event,10);
    return 0;
}

int ano_register_callback(struct ano_base* base,ano_receive_anl_t receive_anl,ano_add_send_data_t add_send_data,ano_send_buffer_t send_buffer)
{
    struct ano_device *me = CONTAINER_OF(base,struct ano_device,base);
    me->add_send_data = add_send_data ;
    me->send_buffer = send_buffer;
    me->receive_anl = receive_anl;
    return 0;
}

int ano_clear_wait(struct ano_base* base)
{
    struct ano_device *me = CONTAINER_OF(base,struct ano_device,base);
    me->frame->check_repeat.wait_ck = 0;
    return 0;
}

int ano_set_send_id(struct ano_base* base,uint8_t frame,enum event_id event_id,uint8_t prio)
{

    struct ano_device *me = CONTAINER_OF(base,struct ano_device,base);
    me->frame->ano_event_p[frame].me = base;
    me->frame->ano_event_p[frame].frame = frame;
    if(event_id != EVT_NONE)
    {
        event_subscribe(event_id, s_ano_event_callback,&me->frame->ano_event_p[frame],prio);
    }
    return 0;
}


//event_pulish 每个要有一个handler但是， 先统一定义一个handler，然后让它们调用就可以了，上层只需要进行event_subscibe 和 event_desubscribe
//需要记住此时的帧id和端口其实，然而这个sub指向的示例必须是静态的，因此还需要加两个函数


// static int s_check_0back(struct ano_base_t* base,uint8_t begin)
// {
//     struct ano_device *me = CONTAINER_OF(base,struct ano_device,base);
    
//     if (begin == CHECK_0BACK_BEGIN) {
//         me->sub_id = event_subscribe(EVT_TIMER_500MS, s_ano_event_callback, &me->frame_pst->ano_event_pst[0xe0],SUB_PRIO_HIGH1);
//     }
//     else if (begin == CHECK_0BACK_STOP) {
//         event_desubscribe(me->sub_id);
//         me->frame_pst->check_repeat_st.repeat = 0;
//         me->frame_pst->check_repeat_st.wait_ck = 0;
//     }
//     return 0;
// }



int ano_check_0back(struct ano_base* base)
{
    struct ano_device *me = CONTAINER_OF(base,struct ano_device,base);
    event_desubscribe(me->sub_id);
    me->frame->check_repeat.repeat = 0;
    me->frame->check_repeat.wait_ck = 0;
    return 0;
}


// const ano_ops_t ano_ops_st = {
//     .send_data = s_frame_send,
//     .send_cmd = s_send_cmd,
//     .data_SetWts = s_data_SetWts,
//     .get_send2check = s_get_send2check,
//     .get_cmd = s_get_cmd,
//     .get_par = s_get_par,
//     .set_send_id = s_set_send_id,
//     .set_send2check = s_send2check,
//     .set_par = s_set_par,
//     .register_callback = s_register_callback,
//     .clear_wait = s_clear_wait,
//     .ano_check_0back = ano_check_0back,
// };

static int s_ano_rx_callback(uint8_t* data,uint32_t len32,void* user_data)
{
    struct ano_base* base =  (struct ano_base* )user_data;
    struct ano_device* me = CONTAINER_OF(base, struct ano_device, base);

    for (uint32_t i = 0;i < len32;i++ ) {

	// if (me->data_cnt8 >= ) {
        //     me->rx_state = 0;
        //     me->data_cnt8 = 0;
        //     me->data_len8 = 0;
        //     continue; 
        // }

        if (me->rx_state == 0 && data[i] == 0xAA)
        {
            me->rx_state = 1;
            me->data_cnt8 = 0;
            me->data_len8 = 0;
            me->frame_buf[me->data_cnt8++] = data[i];
        }
        else if (me->rx_state == 1 && data[i] == 0xFF)
        {
            me->rx_state = 2;
            me->frame_buf[me->data_cnt8++] = data[i];
        }
        else if (me->rx_state == 2)
        {
            me->rx_state = 3;
            me->frame_buf[me->data_cnt8++] = data[i];
        }
        else if (me->rx_state == 3)
        {
            me->rx_state = 4;
            me->frame_buf[me->data_cnt8++] = data[i];
            me->data_len8 = data[i];
        }
        else if (me->rx_state == 4 && me->data_len8 > 0)
        {
            me->data_len8--;
            me->frame_buf[me->data_cnt8++] = data[i];
            if (me->data_len8 == 0)
            {
                me->rx_state = 5;
            }
        }
        else if (me->rx_state == 5)
        {
            me->rx_state = 6;
            me->frame_buf[me->data_cnt8++] = data[i];
        }
        else if (me->rx_state == 6)
        {
            me->rx_state = 0;
            me->frame_buf[me->data_cnt8++] = data[i];
            CHECKIF(me->receive_anl)
            {
                me->receive_anl(me->frame_buf, me->data_cnt8);
            }
        }
        else
        {
            me->rx_state = 0;
        }
    }
    return 0;
}

int ano_device_init(struct ano_device* me,struct ano_frame* frame,uint8_t* frame_buf,uint16_t frame_buf_len,uart_base_t* uart_base, const char* name)
{
    if (!me || !frame || me->frame_buf)
    {
        return -EINVAL;
    }
    me->frame = frame;
    me->frame_buf = frame_buf;
    me->data_cnt8 = 0;
    me->data_len8 = 0;
    me->rx_state = 0;
    me->frame_buf_len = frame_buf_len;
    
    me->base.name = name;
    //注册解析函数到串口
    uart_callback_set(uart_base,s_ano_rx_callback,&me->base);
    return 0;
}

