#ifndef  __ANO_TRUE_H
#define  __ANO_TRUE_H

#include <stdint.h>
#include "ano.h"
#include "uart_base.h"
#define FRAME_NUM_LEN 256       /* 0~0xff 共256个帧ID */
#define FRAME_BUF_MAX 128    // data_cnt 竟然出现过大于 175 的情况，经过调试发现
#define ANO_DATA_LEN_MAX 64  /* 匿名帧id中的数据数据长度的最大范围 */



struct check_repeat
{
    uint8_t wait_ck;
    uint8_t repeat;
};

struct ano_frame
{
    struct ano_event ano_event_p[FRAME_NUM_LEN];
    struct check_repeat check_repeat;      
    struct ano_cmd send_cmd;
    struct ano_ck send2check;
    struct ano_ck back2check;
    struct ano_par par_data;
    uint8_t used_count;
};

struct ano_device
{
    	struct ano_base base;
    	struct ano_frame* frame;
    	uint8_t*frame_buf;

    	ano_add_send_data_t add_send_data;
    	ano_send_buffer_t  send_buffer;
    	ano_receive_anl_t  receive_anl;

  	sub_id_t sub_id;  
	uint16_t frame_buf_len;

	uint8_t rx_state;
    	uint8_t data_len8;
    	uint8_t data_cnt8;
};

int ano_device_init(struct ano_device* me,struct ano_frame* frame,uint8_t* frame_buf,uint16_t frame_buf_len,uart_base_t* uart_base, const char* name);


#endif
