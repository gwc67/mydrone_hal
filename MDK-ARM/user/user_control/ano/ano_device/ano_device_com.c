#include "ano_device_com.h"
#include "ano.h"
#include "uarts.h"
#include "driver_registry.h"

#define ANO_HANDEL  g_com_ano


void com_receive_anl(uint8_t* data,uint8_t len8)
{
    uint8_t check_sum1 = 0, check_sum2 = 0;
    if (*(data + 3) != (len8 - 6))
    {
        return;
    }
    for (uint8_t i = 0; i < len8 - 2; i++)
    {
        check_sum1 += *(data + i);
        check_sum2 += check_sum1;
    }

    if ((check_sum1 != *(data + len8 - 2)) || (check_sum2 != *(data + len8 - 1)))
    {
        return;
    }
    
    if(*(data + 2) == 0x00)
    {
        struct ano_ck snap = {0};
        ano_get_send2check(ANO_HANDEL,&snap);
        if (snap.id_uc == *(data + 4) && snap.sc_uc == *(data + 5) && snap.ac_uc == *(data + 6)) {
            ano_check_0back(ANO_HANDEL);
        }
    }
    else if (*(data + 2) == 0xe0)
    {
        struct ano_ck send2check = {0};
        send2check.id_uc = *(data + 2);
        send2check.sc_uc = check_sum1;
        send2check.ac_uc = check_sum2;
        ano_set_send2check(ANO_HANDEL,&send2check);
        struct ano_cmd temp = {.cid_uc = 1};
        ano_send_cmd(ANO_HANDEL, &temp);
    }
    else if (*(data + 2) == 0xe1)
    {
        struct ano_ck send2check = {0};
        send2check.id_uc = *(data + 2);
        send2check.sc_uc = check_sum1;
        send2check.ac_uc = check_sum2;
        ano_set_send2check(ANO_HANDEL,&send2check);
    }

}

void com_add_send_data(uint8_t frame,uint8_t *cnt_ptr,uint8_t* data)
{
    switch (frame) {
        case 0x00:
        {
            struct ano_ck send2check = {0};
            ano_get_send2check(ANO_HANDEL,&send2check);
            data[(*cnt_ptr)++] = send2check.id_uc;
            data[(*cnt_ptr)++] = send2check.sc_uc;
            data[(*cnt_ptr)++] = send2check.ac_uc;
        }
        break;
        case 0x01:
        {
            data[(*cnt_ptr)++] = 0x01;
        }
        break;
        case 0xe0:
        {
            struct ano_cmd snap;
            ano_get_cmd(ANO_HANDEL, &snap);
            memcpy(data + *cnt_ptr, &snap,sizeof(snap));
            *cnt_ptr += sizeof(snap);
        }
        break;
        default:
            break;
    }
}

void com_send_buffer(uint8_t *data,uint8_t len8)
{
    uart_transmit(g_uart_debug, data, len8);
}
//prio 可能没有明显效果，比如定时事件中，EVT_TIMER_1000MS 一产生就被取走，导致即使EVT_TIMER_500MS 优先级更高，却是1000MS的事件先执行
//因为1000MS的事件先产生，想要解决的话，就只能够通过约束soft_timer中 1000MS的回调注册在500ms之后 syster_timer_init 中约束


static void s_ano_device_com_init(void)
{
    //默认都可以事件触发
    ano_register_callback(ANO_HANDEL, com_receive_anl, com_add_send_data, com_send_buffer);

    // ano_set_send_id(ANO_HANDEL, 0xe0,EVT_NONE,2);
    
//     ano_set_send_id(ANO_HANDEL, 0x01,EVT_TIMER_500MS,1);
}

DRIVER_INIT_3(s_ano_device_com_init);