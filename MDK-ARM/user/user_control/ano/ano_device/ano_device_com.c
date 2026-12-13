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
#include "mydrone_hal_simulink.h"

#define ANO_HANDEL		g_com_ano


#if CONFIG_GROUND_STATION_DEBUG

/* =========== DEBUG TX DATA =========== */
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
#define USER_DATA2_TX      	0xF4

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

#define TARGET_POS1		0x0A
#define TARGET_POS2		0x0B
#define TARGET_POS3		0x0C

bool test_point = false;


static void par_set_param(uint8_t par_id, uint32_t par_data)
{
	float par_data_f = par_data * 0.001f; 
	
	if (par_id == POS_Z_KP) {
		ano_printf(ANO_HANDEL, "POS_Z_KP", par_data);
		led_blinky_start(g_led_ws2812, 4, 100, GPIO_BLINK_PRIO_HIGH);
	} else if (par_id == POS_Z_KI) {
		ano_printf(ANO_HANDEL, "POS_Z_KI", par_data);
		led_blinky_start(g_led_ws2812, 4, 500, GPIO_BLINK_PRIO_LOW);
	} else if (par_id == POS_Z_KD) {
		led_blinky_start(g_led_ws2812, 4, 1000, GPIO_BLINK_PRIO_LOW);
	} else if (par_id == POS_XY_KP) {
		led_set_active(g_led_ws2812, par_data);
		ano_printf(ANO_HANDEL, "active", par_data);
	} else if (par_id == POS_XY_KI) {
		led_start_blinky_with_color(g_led_ws2812, LED_COLOR_MAGENTA, 4, 100, GPIO_BLINK_PRIO_HIGH);
		led_blinky_start(g_lazzer, 2, 300, GPIO_BLINK_PRIO_LOW);
		add_point(par_data, par_data, par_data);
	} else if (par_id == POS_XY_KD) {
		led_start_blinky_with_color(g_led_ws2812, LED_COLOR_RED, 4, 100, GPIO_BLINK_PRIO_HIGH);
		led_blinky_start(g_lazzer, 2, 100, GPIO_BLINK_PRIO_LOW);
		add_point(par_data, par_data, par_data);
	} else if (par_id == CAM_XY_KP) {
		led_start_blinky_with_color(g_led_ws2812, LED_COLOR_GREEN, 4, 100, GPIO_BLINK_PRIO_HIGH);
		led_blinky_start(g_lazzer, 4, 200, GPIO_BLINK_PRIO_LOW);
		add_point(par_data, par_data, par_data);
	} else if (par_id == CAM_XY_KI) {
		led_start_blinky_with_color(g_led_ws2812, LED_COLOR_BLUE, 4, 100, GPIO_BLINK_PRIO_HIGH);
		struct point point_test;
		get_point(&point_test);
		ano_printf(ANO_HANDEL, "x", point_test.x);
		ano_printf(ANO_HANDEL, "y", point_test.y);
		ano_printf(ANO_HANDEL, "z", point_test.z);
	} else if (par_id == CAM_XY_KD) {
		// test_bfc();
		
	} else if (par_id == TARGET_POS1) {
		mydrone_hal_simulink_U.target_x = 30;
		mydrone_hal_simulink_U.target_y = 52;
	} else if (par_id == TARGET_POS2) {
		mydrone_hal_simulink_U.target_x = 30;
		mydrone_hal_simulink_U.target_y = 30;
	} else if (par_id == TARGET_POS3) {
		mydrone_hal_simulink_U.target_x = 52;
		mydrone_hal_simulink_U.target_y = 30;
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
	case PWM_ESC_TX: {
		struct lx_pwm snap;
		lx_get_pwm(&snap);
		memcpy(data + *cnt_ptr, &snap, sizeof(snap));
		*cnt_ptr += sizeof(snap);
	}
	break;
	case ANO_QUA_TX: {
		struct radar_qua snap;
		jesnano_get_qua(&snap);
		memcpy(data + *cnt_ptr, &snap, sizeof(snap));
		*cnt_ptr += sizeof(snap);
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
		struct rc_channel snap;
		sbus_get_channel(&snap);
		memcpy(data + *cnt_ptr, &snap, sizeof(snap));
		*cnt_ptr += sizeof(snap);
	}
	break;
	case RT_DATA_TX: {
		struct rt_tar snap;
		rt_tar_get(&snap);
		memcpy(data + *cnt_ptr, &snap, sizeof(snap));
		*cnt_ptr += sizeof(snap);
	}
	break;
	case FUSION_VEL_TX: {
		struct lx_vel snap;
		lx_get_fused_vel(&snap);
		memcpy(data + *cnt_ptr, &snap, sizeof(snap));
		*cnt_ptr += sizeof(snap);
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
		struct anoof1_spd snap;
		anoof1_spd_get(&snap);
		data[(*cnt_ptr)++] = 1;                             /* mode1 */
		memcpy(data + *cnt_ptr, &snap, sizeof(snap));
		*cnt_ptr += sizeof(snap);
	}
	break;
	case USER_DATA1_TX: {
		struct radar_pos pos;
		jesnano_get_pos(&pos);
		memcpy(data + *cnt_ptr,&pos,sizeof(pos));
		*cnt_ptr += sizeof(pos);

		memcpy(data + *cnt_ptr, &mydrone_hal_simulink_U.target_x, 4);
		*cnt_ptr += 4;
		memcpy(data + *cnt_ptr, &mydrone_hal_simulink_U.target_y, 4);
		*cnt_ptr += 4;
		memcpy(data + *cnt_ptr, &mydrone_hal_simulink_U.target_z, 4);
		*cnt_ptr += 4;

		memcpy(data + *cnt_ptr, mydrone_hal_simulink_Y.body_vel, 4);
		*cnt_ptr += 4;

		memcpy(data + *cnt_ptr, mydrone_hal_simulink_Y.body_vel, 2);
		*cnt_ptr += 2;
		
		uint32_t current_tick = xTaskGetTickCount();
		memcpy(data +*cnt_ptr,&current_tick,4);
		*cnt_ptr += 4;	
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
	
}

DRIVER_INIT_3(debug_ano_init);

#else


#endif
