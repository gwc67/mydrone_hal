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

/* 这个是给ano线程使用的 */
int ano_send_data(struct ano_base* base,uint8_t frame)
{
    struct ano_device* me = CONTAINER_OF(base, struct ano_device, base);
    
    uint8_t cnt = 0;
    uint8_t tx_buffer[FRAME_BUF_MAX] = {0};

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
        

	struct ano_event *evt_cmd;
	for (int i = 0; i < FRAME_NUM; i++)
	{
		if(me->frame->ano_event_p[i].frame == 0xe0)
			evt_cmd = &me->frame->ano_event_p[i];
	}
	
	CHECKIF(evt_cmd)
	{
		me->sub_id = event_subscribe(EVT_TIMER_1000MS, s_ano_event_callback, evt_cmd,SUB_PRIO_HIGH1);
		me->frame->send2check.id_uc = frame;
        	me->frame->send2check.sc_uc = check_sum1;
        	me->frame->send2check.ac_uc = check_sum2;
		me->frame->check_repeat.wait_ck = 1;
	}
    }

    CHECKIF(me->send_buffer)
    {
        me->send_buffer(tx_buffer,cnt);
    }

    return 0;

}


/* 由于只有一个cmd示例，因此在同一个上下文中如果调用了两次ano_send_cmd最终会造成覆盖，而且会发送重复的两次（最后的代码），不然的话得引入缓冲区 */
int ano_send_cmd(struct ano_base* base ,struct ano_cmd* cmd_pst)
{
    struct ano_device *me = CONTAINER_OF(base,struct ano_device,base);
    me->frame->send_cmd = *cmd_pst;

    struct ano_event event = {.frame = 0xe0,.me = base};
    xQueueSend(ano_tx_queue, &event,0);
    return 0;
}

int ano_set_send2check(struct ano_base* base, uint8_t id, uint8_t sc, uint8_t ac)
{
    struct ano_device *me = CONTAINER_OF(base,struct ano_device,base);
    me->frame->send2check.id_uc = id;
    me->frame->send2check.sc_uc = sc;
    me->frame->send2check.ac_uc = ac;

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

uint8_t ano_get_wait_ck(struct ano_base* base)
{
	struct ano_device *me = CONTAINER_OF(base,struct ano_device,base);
    	return me->frame->check_repeat.wait_ck;
}


int ano_set_send_id(struct ano_base* base,uint8_t frame,enum event_id event_id,uint8_t sub_prio)
{

	
	
	struct ano_device *me = CONTAINER_OF(base,struct ano_device,base);

	CHECKIF(!me->frame)
		return -EINVAL;
		
	if (me->frame->nr_used >= FRAME_NUM)
		return -ENOSPC;
	
	
	me->frame->ano_event_p[me->frame->nr_used].me = base;
	me->frame->ano_event_p[me->frame->nr_used].frame = frame;

	
	if(event_id != EVT_NONE)
		event_subscribe(event_id, s_ano_event_callback,&me->frame->ano_event_p[me->frame->nr_used],sub_prio);

	me->frame->nr_used++;

    	return 0;
}


int ano_check_0back(struct ano_base* base)
{
    struct ano_device *me = CONTAINER_OF(base,struct ano_device,base);
    event_desubscribe(me->sub_id);
    me->frame->check_repeat.repeat = 0;
    me->frame->check_repeat.wait_ck = 0;
    return 0;
}


static int ano_rx_callback(uint8_t* data,uint32_t len32,void* user_data)
{
	struct ano_base* base =  (struct ano_base* )user_data;
	struct ano_device* me = CONTAINER_OF(base, struct ano_device, base);

	CHECKIF(!me->frame_buf)
		return -EINVAL;
	
	for (uint32_t i = 0;i < len32;i++ ) {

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
			me->data_len8 = data[i];		/* 这步就是bug的来源 */
			if (me->data_len8 >= ANO_DATA_LEN_MAX)
			{
				me->rx_state = 0;
				// s_test_count++;                   
			}
			
		}
		else if (me->rx_state == 4 && me->data_len8 > 0)
		{
			me->data_len8--;
			me->frame_buf[me->data_cnt8++] = data[i];
			if (me->data_len8 == 0)
				me->rx_state = 5;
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
				me->receive_anl(me->frame_buf, me->data_cnt8);
		}
		else
		{
			me->rx_state = 0;
		}
	}
	return 0;
}


int ano_printf(struct ano_base* base, const char *str, int32_t value)
{
	struct ano_device *me = CONTAINER_OF(base, struct ano_device, base);
	uint8_t cnt = 0;

	uint8_t tx_buffer[FRAME_BUF_MAX] = {0};
	
	tx_buffer[cnt++] = 0xAA;
	tx_buffer[cnt++] = 0xFF;
	tx_buffer[cnt++] = 0xA1;
	tx_buffer[cnt++] = 0;
	tx_buffer[cnt++] = BYTE0(value);
	tx_buffer[cnt++] = BYTE1(value);
	tx_buffer[cnt++] = BYTE2(value);
	tx_buffer[cnt++] = BYTE3(value);

	for (int i = 0; str[i] != '\0'; i++)
	{
		tx_buffer[cnt++] = str[i];
		if (cnt > FRAME_BUF_MAX - 5) 
			break;
	}
	tx_buffer[3] = cnt - 4;

	uint8_t check_sum1 = 0, check_sum2 = 0;
	for (int i = 0; i < cnt; i++)
	{
		check_sum1 += tx_buffer[i];
		check_sum2 += check_sum1;
	}
	tx_buffer[cnt++] = check_sum1;
	tx_buffer[cnt++] = check_sum2;

	CHECKIF(me->send_buffer)
		me->send_buffer(tx_buffer,cnt);
	return 0;
}

int ano_print_str(struct ano_base* base, const char *str, uint8_t color)
{
	struct ano_device *me = CONTAINER_OF(base, struct ano_device, base);
	uint8_t cnt = 0;

	uint8_t tx_buffer[FRAME_BUF_MAX] = {0};
	
	tx_buffer[cnt++] = 0xAA;
	tx_buffer[cnt++] = 0xFF;
	tx_buffer[cnt++] = 0xA0;
	tx_buffer[cnt++] = 0;
	tx_buffer[cnt++] = color;

	for (int i = 0; str[i] != '\0'; i++)
	{
		tx_buffer[cnt++] = str[i];
		if (cnt > FRAME_BUF_MAX - 5) 
			break;
	}
	tx_buffer[3] = cnt - 4;

	uint8_t check_sum1 = 0, check_sum2 = 0;
	for (int i = 0; i < cnt; i++)
	{
		check_sum1 += tx_buffer[i];
		check_sum2 += check_sum1;
	}
	tx_buffer[cnt++] = check_sum1;
	tx_buffer[cnt++] = check_sum2;

	CHECKIF(me->send_buffer)
		me->send_buffer(tx_buffer,cnt);
	return 0;
}


int ano_check_frame(uint8_t *data, uint8_t len8)
{
	 uint8_t check_sum1 = 0, check_sum2 = 0;
	
	if (*(data + 3) != (len8 - 6))
		return -EINVAL;
	
	for (uint8_t i = 0; i < len8 - 2; i++)
	{
		check_sum1 += *(data + i);
		check_sum2 += check_sum1;
	}
	
	if ((check_sum1 != *(data + len8 - 2)) || (check_sum2 != *(data + len8 - 1))) 
		return -EINVAL;
	
	if (*(data) != 0xAA || *(data + 1) != 0xff)
		return -EINVAL;
	
	return 0;
}


int ano_device_init(struct ano_device* me,struct ano_frame* frame,uint8_t* frame_buf,uint16_t frame_buf_len,uart_base* uart_base, const char* name)
{
	if (!me || me->frame_buf)
		return -EINVAL;

	me->frame = frame;
	me->frame_buf = frame_buf;
	me->data_cnt8 = 0;
	me->data_len8 = 0;
	me->rx_state = 0;
	me->frame_buf_len = frame_buf_len;

	me->base.name = name;
	//注册解析函数到串口
	uart_callback_set(uart_base,ano_rx_callback,&me->base);
    return 0;
}

