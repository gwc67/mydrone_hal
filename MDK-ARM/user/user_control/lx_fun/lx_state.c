#include "lx_state.h"
#include "lx_fun.h"
#include "sbus.h"
#include "event.h"
#include "timer_drv\timer_drv.h"
#include "ano_device_lx.h"
#include "mesc.h"
#include "lx_sensor.h"
#include "ano.h"
#include "led_blinky.h"

struct sticks_state {
	bool stick_mit_pos;  // 摇杆中位标志
    	bool pre_locking;    // 预备上锁标志
	bool unlock_lock_flag;   /* 开启上锁标志位 */
	uint8_t mode_detector;
	bool fail_safe_change_mod;
	bool fail_safe_return_home;
};


// 解锁持续时间,毫秒
#define UNLOCK_HOLD_TIME_MS (1000)
// 上锁持续时间,毫秒
#define LOCK_HOLD_TIME_MS (300)

#define RETURN_HOWM_HOLD_TIME_MS (2000)


static struct sticks_state sticks_state_data;

static struct soft_timer stick_timer;

static struct soft_timer return_home_timer;

static struct edge_detector rc_mode_edge;

static void lx_unlock_lock_check(void)
{
	struct rc_channel rc_ch;
	sbus_get_channel(&rc_ch);

	/* 摇杆在中位 */
	if(rc_ch.channel[CH_4_YAW] > 1400 && rc_ch.channel[CH_4_YAW] < 1600) {
		sticks_state_data.stick_mit_pos = true;
		sticks_state_data.unlock_lock_flag = true;		/* 解锁或上锁操作置1 */
	} else {
		sticks_state_data.stick_mit_pos = false;
	}

	if(rc_ch.channel[CH_3_THR] < 1200 && (sticks_state_data.stick_mit_pos == false)) 
		sticks_state_data.pre_locking = true;
	else 
		sticks_state_data.pre_locking = false;

	if(sticks_state_data.unlock_lock_flag == true) {
		uint8_t unlock_state = lx_get_unlock_state();
		enum rc_state rc_state_data = sbus_get_state();
		
		if(unlock_state == 0) {
			if(rc_state_data == RC_STATE_TOE_OUT || rc_state_data == RC_STATE_TOE_IN) {
				soft_timer_start(&stick_timer, UNLOCK_HOLD_TIME_MS);

				if (soft_timer_is_expired(&stick_timer)) {
					fc_unlock();
					sticks_state_data.unlock_lock_flag = false;
				}

			} else {
				soft_timer_stop(&stick_timer);
			} 


		} else if (unlock_state == 1) {
			if(rc_state_data == RC_STATE_TOE_OUT || rc_state_data == RC_STATE_TOE_IN) {
				soft_timer_start(&stick_timer, LOCK_HOLD_TIME_MS);

				if (soft_timer_is_expired(&stick_timer)) {
					fc_lock();
					sticks_state_data.unlock_lock_flag = false;
				}

			} else {
				soft_timer_stop(&stick_timer);
			} 
		}

	}

}

void lx_cali_trig_check(void)
{
	static uint8_t cali_f;

	uint8_t unlock_state = lx_get_unlock_state();
	enum rc_state rc_state_data = sbus_get_state();

	//为上锁状态才执行
	if (unlock_state == 0) {
		//执行条件，特定摇杆动作
		if (rc_state_data == RC_STATE_LD_LD) {
			//标记只执行一次
			if (cali_f == 0) {
				horizontal_calibrate();
				cali_f = 1;
			}

		} else if (rc_state_data == RC_STATE_RD_RD) {
			if (cali_f == 0) {
				mag_calibrate();
				cali_f = 1;
			}

		} else {
			cali_f = 0;
		}
	}
}

void lx_fc_state_task(struct event* e, void *sub_user)
{
	if(sbus_get_fail_safe() == false) {
		lx_unlock_lock_check();
		lx_cali_trig_check();
	}
}

EVENT_SUBSCRIBE(EVT_TIMER_100MS, lx_fc_state_task, NULL, SUB_PRIO_HIGH2); 


/* 需要解决这样的一个问题，就是一直轮询发送 CMD 命令帧的问题 */
/* 这个不太好和sbus的回调函数融合在一起，一个类似触发边沿只执行一次，而这个定时轮询一直进行轮询  而且需要实现定时功能 */
void rc_data_task(struct event* e, void *sub_user)
{
	bool rc_fail_safe = sbus_get_fail_safe();

	if(rc_fail_safe == false) {
		uint8_t target_mode = 0;
		struct rc_channel rc_ch;
		sbus_get_channel(&rc_ch);

		if (rc_ch.channel[CH_5_AUX1] < 1200) {
			target_mode = 1;
		} else if (rc_ch.channel[CH_5_AUX1] < 1700) {
			target_mode = 2;
		} else {
			target_mode = 3;
		}

		edge_update(&rc_mode_edge, target_mode);

		if(rc_mode_edge.changed_flag) {
			fc_change_mode(target_mode);

			/* 程控模式超过三次触发返航 */
			if(target_mode == 3)
				sticks_state_data.mode_detector++;
		}

		//此段程序功能时2000ms内检测切换程控模式的次数,达到3次则执行返航
		if (sticks_state_data.mode_detector != 0)
		{
			soft_timer_start(&return_home_timer, RETURN_HOWM_HOLD_TIME_MS);			
			if(soft_timer_is_expired(&return_home_timer)) {
				if (sticks_state_data.mode_detector >= 3)
					one_key_return_home();
				sticks_state_data.mode_detector = 0;
			}
		}
		sticks_state_data.fail_safe_change_mod = false;
		
	} else {
		//解锁后，丢失信号失控需要触发返航（不可返航时会自动触发降落）
		if (lx_get_unlock_state() == 1)
		{
			if (sticks_state_data.fail_safe_change_mod == false)
				sticks_state_data.fail_safe_change_mod = fc_change_mode(3);
			else if (sticks_state_data.fail_safe_return_home == false)
				sticks_state_data.fail_safe_return_home = one_key_return_home();
		}
		struct rt_tar rt_tar_data = {0};
		rt_tar_data.thr = 350;
		lx_set_rt_tar(&rt_tar_data);
	}

} 

EVENT_SUBSCRIBE(EVT_TIMER_100MS, rc_data_task, NULL, SUB_PRIO_HIGH2); 


bool lx_state_get_pre_locking(void)
{
	return sticks_state_data.pre_locking;
}   




int sbus_channel_callback_test(enum sbus_channel_id ch, enum sbus_switch_pos pos)
{
	if (ch == SBUS_CH_SWA) {
		if (pos == SBUS_SW_POS_HIGH) {
			ano_printf(g_com_ano, "SWA_STATE_IS_HIGH", pos);
		} else if (pos == SBUS_SW_POS_MID) {
			ano_printf(g_com_ano, "SWA_STATE_IS_MID", pos);
		} else if (pos == SBUS_SW_POS_LOW) {
			ano_printf(g_com_ano, "SWA_STATE_IS_LOW", pos);
		}
	} else if (ch == SBUS_CH_SWB) {
		if (pos == SBUS_SW_POS_HIGH) {
			ano_printf(g_com_ano, "SWB_STATE_IS_HIGH", pos);
		} else if (pos == SBUS_SW_POS_MID) {
			ano_printf(g_com_ano, "SWB_STATE_IS_MID", pos);
		} else if (pos == SBUS_SW_POS_LOW) {
			ano_printf(g_com_ano, "SWB_STATE_IS_LOW", pos);
		}
	} else if (ch == SBUS_CH_SWC) {
		if (pos == SBUS_SW_POS_HIGH) {
			ano_printf(g_com_ano, "SWC_STATE_IS_HIGH", pos);
		} else if (pos == SBUS_SW_POS_MID) {
			ano_printf(g_com_ano, "SWC_STATE_IS_MID", pos);
		} else if (pos == SBUS_SW_POS_LOW) {
			ano_printf(g_com_ano, "SWC_STATE_IS_LOW", pos);
		}
	}  else if (ch == SBUS_CH_SWD) {
		if (pos == SBUS_SW_POS_HIGH) {
			ano_printf(g_com_ano, "SWD_STATE_IS_HIGH", pos);
		} else if (pos == SBUS_SW_POS_MID) {
			ano_printf(g_com_ano, "SWD_STATE_IS_MID", pos);
		} else if (pos == SBUS_SW_POS_LOW) {
			ano_printf(g_com_ano, "SWD_STATE_IS_LOW", pos);
		}
	}  else if (ch == SBUS_CH_VRA) {
		static uint8_t count_1 = 0;
		static uint8_t count_2 = 0;
		if (pos == SBUS_SW_POS_HIGH) {
			led_start_blinky_with_color(g_led_ws2812, LED_COLOR_BLUE,2, 300, GPIO_BLINK_PRIO_LOW);
			count_1++;
			count_2 = 0;
			if (count_1 == 3) {
				led_start_blinky_with_color(g_led_ws2812, LED_COLOR_GREEN, 2, 300, GPIO_BLINK_PRIO_HIGH);
				HAL_GPIO_WritePin(Radar_Ctrl_GPIO_Port, Radar_Ctrl_Pin, GPIO_PIN_SET);
				count_1 = 0;
			}
			
		} else if (pos == SBUS_SW_POS_MID) {

		} else if (pos == SBUS_SW_POS_LOW) {
			count_1 = 0;
			count_2++;
			led_start_blinky_with_color(g_led_ws2812, LED_COLOR_MAGENTA,2, 300, GPIO_BLINK_PRIO_LOW);
			if (count_2 == 3) {
				led_start_blinky_with_color(g_led_ws2812, LED_COLOR_RED,2, 300, GPIO_BLINK_PRIO_HIGH);
				HAL_GPIO_WritePin(Radar_Ctrl_GPIO_Port, Radar_Ctrl_Pin, GPIO_PIN_RESET);
				count_2 = 0;
			}
		}
	} 

	return 0;
}
SBUS_STATE_REGISTER_DEFINE(test, sbus_channel_callback_test);

