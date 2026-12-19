#include "ano.h"
#include "ano_device_lx.h"
#include "lx_sensor.h"
#include "driver_registry.h"
#include "uarts.h"
#include "lx_fun.h"
#include "sbus.h"
#include "mesc.h"
#include "led_blinky.h"
#include "leds.h"
#include "lx_state.h"
#include "data_monitor.h"

#define LED_NUM 3

#define LX_BAT_TX      0x0d
#define LX_GEN_VEL_TX  0x33
#define LX_GEN_DIS_TX  0x34
#define LX_RC_CH_TX    0x40
#define LX_RT_TAR_TX   0x41


#define LX_ACC_RX      0x01
#define LX_QUA_RX      0x04
#define LX_STATE_RX    0x06
#define LX_FC_VEL_RX   0x07
#define LX_LED_RX      0x0f
#define LX_PWM_RX      0x20


static struct lx_qua   s_lx_qua;
static struct lx_state s_lx_state;
static struct lx_vel   s_lx_vel; 
static struct lx_led_t s_led_light;
static struct lx_pwm   s_lx_pwm;
static struct lx_acc   lx_acc_data;

#define ANO_HANDEL  g_lx_ano

void lx_add_send_data(uint8_t frame,uint8_t *cnt_ptr,uint8_t* data)
{
	switch (frame)
	{
	case 0x00: {
		struct ano_ck send2check = {0};
		ano_get_send2check(ANO_HANDEL,&send2check);
		data[(*cnt_ptr)++] = send2check.id_uc;
		data[(*cnt_ptr)++] = send2check.sc_uc;
		data[(*cnt_ptr)++] = send2check.ac_uc;
	}
	break;
	case LX_BAT_TX: {
		struct lx_bat snap;
		battery_get(&snap);
		memcpy(data + *cnt_ptr, &snap, sizeof(snap));
		*cnt_ptr += sizeof(snap);
	}
	break;
	case LX_GEN_VEL_TX: {
		const struct lx_vel *lx_fused_vel = lx_get_fused_vel_ptr();
		memcpy(data + *cnt_ptr, lx_fused_vel, sizeof(struct lx_vel));
		*cnt_ptr += sizeof(struct lx_vel);
	}
	break;
	case LX_GEN_DIS_TX: {
		struct lx_dis snap;
		lx_get_fused_dis(&snap);
		memcpy(data + *cnt_ptr, &snap, sizeof(snap));
		*cnt_ptr += sizeof(snap);
	}
	break;
	case LX_RC_CH_TX: {
		const struct rc_channel *rc_ch_data = sbus_get_rc_channel();
		memcpy(data + *cnt_ptr, rc_ch_data, sizeof(struct rc_channel));
		*cnt_ptr += sizeof(struct rc_channel);
	}
	break;
	case LX_RT_TAR_TX: {
		const struct rt_tar *snap = rt_tar_get();
		memcpy(data + *cnt_ptr, snap, sizeof(struct rt_tar));
		*cnt_ptr += sizeof(struct rt_tar);
	}
	break;
	case 0xe0: {
		struct ano_cmd snap;
		ano_get_cmd(ANO_HANDEL, &snap);
		memcpy(data + *cnt_ptr, &snap, sizeof(snap));
		*cnt_ptr += sizeof(snap);
	}
	break;
	case 0xe2: {
		struct ano_par snap;
		ano_get_par(ANO_HANDEL, &snap);
		memcpy(data + *cnt_ptr, &snap, sizeof(snap));
		*cnt_ptr += sizeof(snap);
	}
	break;
	default:
		break;
	}
}

void lx_receive_anl(uint8_t* data,uint8_t len8)
{
	if(ano_check_frame(data,len8) != 0)
		return;
	
	uint8_t frame_id = *(data + 2);

	uint8_t check_sum1 = *(data + len8 - 2);
	uint8_t check_sum2 = *(data + len8 - 1);
	
	if (frame_id == LX_QUA_RX) {
		memcpy(&s_lx_qua,(data + 4),sizeof(s_lx_qua));
	} else if (frame_id == LX_ACC_RX) {
		memcpy(&lx_acc_data, (data + 4), sizeof(struct lx_acc));
	} else if (frame_id == LX_STATE_RX) {
		memcpy(&s_lx_state,(data + 4),sizeof(s_lx_state));
	} else if (frame_id == LX_FC_VEL_RX) {
		memcpy(&s_lx_vel,(data + 4),sizeof(s_lx_vel));
	} else if (frame_id == LX_FC_VEL_RX) {
		memcpy(&s_lx_vel,(data + 4),sizeof(s_lx_vel));
	} else if (frame_id == LX_LED_RX) {
		memcpy(&s_led_light,(data + 4),sizeof(s_led_light));
		led_set_active(g_led_red, s_led_light.red == 20 ? 1 : 0);
		led_set_active(g_led_green, s_led_light.green == 20 ? 1 : 0 );
		led_set_active(g_led_blue, s_led_light.blue == 20 ? 1 : 0);
	} else if (frame_id == LX_PWM_RX) {
		memcpy(&s_lx_pwm, (data + 4), sizeof(s_lx_pwm));
	} else if (frame_id == 0xe0) {
		ano_set_send2check(ANO_HANDEL, frame_id, check_sum1, check_sum2);
	} else if (frame_id == 0xe1) 	{
		ano_set_send2check(ANO_HANDEL, frame_id, check_sum1, check_sum2);
	} else if (frame_id == 0x00) {
		struct ano_ck snap = {0};
		ano_get_send2check(ANO_HANDEL,&snap);
		if (snap.id_uc == *(data + 4) && snap.sc_uc == *(data + 5) && snap.ac_uc == *(data + 6)) {
			ano_check_0back(ANO_HANDEL);
		}
	}
    
}



void lx_send_buffer(uint8_t* data,uint8_t len8)
{
    uart_transmit(g_uart_lx, data, len8);
//     uart_transmit(g_uart_debug, data, len8);
}

static void s_ano_device_lx_init(void)
{
    ano_register_callback(ANO_HANDEL, lx_receive_anl, lx_add_send_data, lx_send_buffer);
    ano_set_send_id(ANO_HANDEL, LX_GEN_VEL_TX,EVT_NONE,SUB_PRIO_HIGH3);
    ano_set_send_id(ANO_HANDEL, LX_GEN_DIS_TX,EVT_NONE,SUB_PRIO_HIGH3);
    
    ano_set_send_id(ANO_HANDEL, LX_RC_CH_TX,EVT_TIMER_10MS,SUB_PRIO_HIGH2);
    ano_set_send_id(ANO_HANDEL, LX_RT_TAR_TX,EVT_TIMER_10MS,SUB_PRIO_HIGH3);
    ano_set_send_id(ANO_HANDEL, LX_BAT_TX,EVT_TIMER_10MS,SUB_PRIO_NORMAL);
    ano_set_send_id(ANO_HANDEL, 0xe0,EVT_NONE,SUB_PRIO_HIGH1);
}

DRIVER_INIT_3(s_ano_device_lx_init);


const struct lx_pwm *lx_get_pwm(void)
{
	return &s_lx_pwm;
}

void lx_get_qua(struct lx_qua *out)
{
	CHECKIF(out)
		*out = s_lx_qua;
}

void lx_get_state(struct lx_state *out)
{
	CHECKIF(out)
		*out = s_lx_state;
}

const struct lx_acc *lx_get_acc(void)
{
	return &lx_acc_data;
}


uint8_t lx_get_mode(void) 
{
	return s_lx_state.fc_mode_cmd;
}

uint8_t lx_get_unlock_state(void)
{
	return s_lx_state.unlock_cmd;
}

