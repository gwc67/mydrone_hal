#include "lx_state.h"
#include "lx_fun.h"
#include "sbus.h"
#include "event.h"
#include "timer_drv\timer_drv.h"
#include "ano_device_lx.h"


struct sticks_state {
	bool stick_mit_pos;  // 摇杆中位标志
    	bool pre_locking;    // 预备上锁标志
	bool unlock_lock_flag;   /* 开启上锁标志位 */
};


// 解锁持续时间,毫秒
#define UNLOCK_HOLD_TIME_MS (1000)
// 上锁持续时间,毫秒
#define LOCK_HOLD_TIME_MS (300)


static struct sticks_state sticks_state_data;

static struct soft_timer stick_timer;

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
					fc_unlock();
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