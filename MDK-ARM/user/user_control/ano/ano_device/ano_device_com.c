#include "ano.h"
#include "config.h"
#include "uarts.h"
#include "event.h"
#include "ano_device_lx.h"
#include "sbus.h"
#include "lx_sensor.h"
#include "ano_device_anoof.h"
#include "ano_device_jesnano.h"
#include "lx_fun.h"
#include "led_blinky.h"
#include "point.h"
#include "path_planner.h"
#include "drone_algorithm.h"
#include "fly_task.h"
#include "lx_state.h"
#include "fc_ctrl.h"



#if CONFIG_GROUND_STATION_DEBUG

#define ANO_HANDEL		g_com_ano
/* =========== DEBUG TX DATA =========== */
#define LX_ACC_TX      		0x01
#define LX_BAT_TX      		0x0d
#define PWM_ESC_TX     		0x20
#define ANO_QUA_TX         	0x04
#define LX_STATE_TX    		0x06
#define SBUS_DATA_TX   		0x40
#define RT_DATA_TX     		0x41
#define FUSION_VEL_TX 		0x33
#define FUSION_ALT_TX 		0x34
#define ANOOF_VEL_TX 		0x51
#define USER_DATA1_TX      	0xF1
#define USER_DATA2_TX      	0xF2

/* =========== DEBUG PARMETER ========== */
#define READ_DATA		0x00
#define POS_Z_KP 		0x01
#define POS_Z_KI 		0x02
#define POS_Z_KD 		0x03
#define POS_XY_KP 		0x04
#define POS_XY_KI 		0x05
#define POS_XY_KD 		0x06
#define CAM_XY_KP 		0x07
#define CAM_XY_KI 		0x08
#define CAM_XY_KD 		0x09

#define SET_QUESTION_MODE	0x0A
#define FLY_TASK_DEBUG		0x0B
#define FLY_TASK_TEST_POINT	0x0C
#define FLY_TASK_LAZZER		0x0D

bool test_point = false;


static void par_set_param(uint8_t par_id, uint32_t par_data)
{
	float par_data_f = par_data * 0.001f; 
	
	if (par_id == FLY_TASK_TEST_POINT) {
		test_point = true;
	} else if (par_id == SET_QUESTION_MODE) {
		fly_task_set_mode(par_data);
		printk("question_mode", PRINTK_COLOR_RED);
	} else if (par_id == FLY_TASK_LAZZER) {
		led_set_active(g_lazzer, (bool)par_data);
		printk("lazzer_debug", PRINTK_COLOR_GREEN);
	} else if (par_id == FLY_TASK_DEBUG) {		
		fly_task_set_debug_enable(par_data);
		printk("fly_phase_debug", PRINTK_COLOR_RED);
	} else if (par_id == READ_DATA) {
		switch (par_data) {
		case POS_Z_KP: {
			int32_t test = 10;
			ano_printf(ANO_HANDEL, "POS_Z_KP", test);
			break;
		}		
		default:
			break;
		}
	} else {
		
	}
}

void debug_receive_anl(uint8_t *data, uint8_t len8)
{
	if(ano_check_frame(data,len8) != 0)
		return;
	
	uint8_t frame_id = *(data + 2);

	uint8_t check_sum1 = *(data + len8 - 2);
	uint8_t check_sum2 = *(data + len8 - 1);
	
	if (frame_id == 0xe2) {
		uint16_t par_id = *(data + 4) + *(data + 5) * 256;
        	uint32_t par_data = *((int32_t*)(data + 6));
		par_set_param(par_id,par_data);

		ano_set_send2check(ANO_HANDEL, frame_id, check_sum1, check_sum2);
		
	} else if (frame_id == 0xe0) {

		ano_set_send2check(ANO_HANDEL, frame_id, check_sum1, check_sum2);
	} else if (frame_id == 0xe1) {
		ano_set_send2check(ANO_HANDEL, frame_id, check_sum1, check_sum2);
	}
}

void debug_add_send_data(uint8_t frame, uint8_t *cnt_ptr, uint8_t* data)
{
	switch (frame)	{
	case 0x00: {
		struct ano_ck send2check = {0};
		ano_get_send2check(ANO_HANDEL, &send2check);
		data[(*cnt_ptr)++] = send2check.id_uc;
		data[(*cnt_ptr)++] = send2check.sc_uc;
		data[(*cnt_ptr)++] = send2check.ac_uc;
	}
	break;
	case LX_ACC_TX: {
		const struct lx_acc *lx_acc_data = lx_get_acc();
		memcpy(data + *cnt_ptr, lx_acc_data, sizeof(struct lx_acc));
		*cnt_ptr += sizeof(struct lx_acc);
	}
	break;
	case PWM_ESC_TX: {
		const struct lx_pwm *lx_pwm_data = lx_get_pwm();
		memcpy(data + *cnt_ptr, lx_pwm_data, sizeof(struct lx_pwm));
		*cnt_ptr += sizeof(struct lx_pwm);
	}
	break;
	case ANO_QUA_TX: {
		const struct radar_qua *qua = jesnano_get_qua_ptr();
		memcpy(data + *cnt_ptr, qua, sizeof(struct radar_qua));
		*cnt_ptr += sizeof(struct radar_qua);
	}
	break;
	case LX_STATE_TX: {
		struct lx_state snap;
		lx_get_state(&snap);
		memcpy(data + *cnt_ptr, &snap, sizeof(snap));
		*cnt_ptr += sizeof(snap);
	}
	break;
	case SBUS_DATA_TX: {
		const struct rc_channel *rc_ch_data = sbus_get_rc_channel();
		memcpy(data + *cnt_ptr, rc_ch_data, sizeof(struct rc_channel));
		*cnt_ptr += sizeof(struct rc_channel);
	}
	break;
	case RT_DATA_TX: {
		const struct rt_tar *snap = rt_tar_get();
		memcpy(data + *cnt_ptr, snap, sizeof(struct rt_tar));
		*cnt_ptr += sizeof(struct rt_tar);
	}
	break;
	case FUSION_VEL_TX: {
		const struct lx_vel *lx_fused_vel = lx_get_fused_vel_ptr();
		memcpy(data + *cnt_ptr, lx_fused_vel, sizeof(struct lx_vel));
		*cnt_ptr += sizeof(struct lx_vel);
	}
	break;
	case FUSION_ALT_TX: {
		struct lx_dis snap;
		lx_get_fused_dis(&snap);
		memcpy(data + *cnt_ptr, &snap, sizeof(snap));
		*cnt_ptr += sizeof(snap);
	}
	break;
	case ANOOF_VEL_TX: {
		const struct anoof1_spd *of1_spd = anoof1_spd_get_ptr();
		data[(*cnt_ptr)++] = 1;                             /* mode1 */
		memcpy(data + *cnt_ptr, of1_spd, sizeof(struct anoof1_spd));
		*cnt_ptr += sizeof(struct anoof1_spd);
	}
	break;
	case USER_DATA1_TX: {
		const struct radar_pos *pos = jesnano_get_pos_ptr();
		memcpy(data + *cnt_ptr,pos,sizeof(struct radar_pos));
		*cnt_ptr += sizeof(struct radar_pos);

		const struct point *target_point = fly_task_get_target();

		memcpy(data + *cnt_ptr, target_point, 8);
		*cnt_ptr += 8;
		
		memcpy(data + *cnt_ptr, world_vel, 8);
		*cnt_ptr += 8;

		uint32_t current_tick = xTaskGetTickCount();
		memcpy(data +*cnt_ptr,&current_tick,4);
		*cnt_ptr += 4;	
	}
	break;
	case USER_DATA2_TX: {
		const struct radar_speed *spd = jesnano_get_spd_ptr();
		memcpy(data + *cnt_ptr, spd, sizeof(struct radar_speed));
		*cnt_ptr += sizeof(struct radar_speed);
	}
	break;
	case LX_BAT_TX: {
		struct lx_bat snap;
		battery_get(&snap);
		memcpy(data + *cnt_ptr, &snap, sizeof(snap));
		*cnt_ptr += sizeof(snap);
	}
	break;
	default:
		break;
	}
}

void debug_send_buffer(uint8_t *data, uint8_t len8)
{
    	uart_transmit(g_uart_debug, data, len8);
}

static void debug_ano_init(void)
{
	ano_register_callback(ANO_HANDEL, debug_receive_anl, debug_add_send_data, debug_send_buffer);
	ano_set_send_id(ANO_HANDEL, PWM_ESC_TX, EVT_TIMER_20MS, SUB_PRIO_NORMAL1);
	ano_set_send_id(ANO_HANDEL, ANO_QUA_TX, EVT_TIMER_20MS, SUB_PRIO_NORMAL1);
	ano_set_send_id(ANO_HANDEL, LX_STATE_TX, EVT_TIMER_500MS, SUB_PRIO_NORMAL3);
	ano_set_send_id(ANO_HANDEL, SBUS_DATA_TX, EVT_TIMER_20MS, SUB_PRIO_NORMAL3);
	ano_set_send_id(ANO_HANDEL, RT_DATA_TX, EVT_TIMER_10MS, SUB_PRIO_HIGH);
	ano_set_send_id(ANO_HANDEL, FUSION_VEL_TX, EVT_TIMER_20MS, SUB_PRIO_HIGH);
	ano_set_send_id(ANO_HANDEL, FUSION_ALT_TX, EVT_TIMER_20MS, SUB_PRIO_HIGH);
	ano_set_send_id(ANO_HANDEL, ANOOF_VEL_TX, EVT_TIMER_20MS, SUB_PRIO_HIGH);
	ano_set_send_id(ANO_HANDEL, USER_DATA1_TX, EVT_TIMER_10MS, SUB_PRIO_HIGH1);
	ano_set_send_id(ANO_HANDEL, USER_DATA2_TX, EVT_TIMER_10MS, SUB_PRIO_HIGH1);
	ano_set_send_id(ANO_HANDEL, LX_BAT_TX, EVT_TIMER_500MS, SUB_PRIO_NORMAL);
	ano_set_send_id(ANO_HANDEL, LX_ACC_TX, EVT_TIMER_20MS, SUB_PRIO_NORMAL1);
	
}

DRIVER_INIT_3(debug_ano_init);

#else


#endif
