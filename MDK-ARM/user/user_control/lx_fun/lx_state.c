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
#include "fc_ctrl.h"
#include "ano_math.h"
/* 此文件实现两个功能，一个就是实现遥控器的解锁，
另外一个实现，遥控器的
 */

 
#define MAX_ANGLE 3500	//最大打杆时角度， 单位 0.01度
#define MAX_YAW_DPS 200 //最大打杆时YAW角速度，单位度每秒
//
#define MAX_VELOCITY 500  //最大打杆时水平速度，单位厘米每秒
#define MAX_VER_VEL_P 300 //最大打杆时垂直正速度，单位厘米每秒
#define MAX_VER_VEL_N 200 //最大打杆时垂直负速度，单位厘米每秒

static struct rt_tar rt_tar_vel; 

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




/* ==================================== 实现遥控器信号消失时，飞控能够自动降落  ===================== */


void rt_tar_task(void)
{
	const struct rc_channel *rc_ch = sbus_get_rc_channel();
	
	float tmp_ch_dz[4];
	tmp_ch_dz[CH_1_ROL] = my_deadzone((rc_ch->channel[CH_1_ROL] - 1500), 0, 40);
	tmp_ch_dz[CH_2_PIT] = my_deadzone((rc_ch->channel[CH_2_PIT] - 1500), 0, 40);
	tmp_ch_dz[CH_3_THR] = my_deadzone((rc_ch->channel[CH_3_THR] - 1500), 0, 80);
	tmp_ch_dz[CH_4_YAW] = my_deadzone((rc_ch->channel[CH_4_YAW] - 1500), 0, 80);
		//准备上锁时，ROL,PIT,YAW无效
	if (sticks_state_data.pre_locking)	{
			tmp_ch_dz[CH_1_ROL] = 0;
			tmp_ch_dz[CH_2_PIT] = 0;
			tmp_ch_dz[CH_4_YAW] = 0;
	}
	//摇杆转换姿态量、油门量
	//注意0.00217f和0.00238f是为了对应的补偿死区减小的部分，原本为0.002f，±500转换到±1。
	//注意正负号需要满足ANO坐标系定义，一般情况姿态角表示方向（包括上位机）和遥控摇杆反向都与飞控使用的ANO坐标系不同。
	rt_tar_vel.rol = tmp_ch_dz[CH_1_ROL] * 0.00217f * MAX_ANGLE;
	rt_tar_vel.pit = -tmp_ch_dz[CH_2_PIT] * 0.00217f * MAX_ANGLE;		//因为摇杆俯仰方向和定义的俯仰方向相反，所以取负
	rt_tar_vel.thr = (rc_ch->channel[CH_3_THR] - 1000);		//0.1%
	//#####(实时控制帧，自主开发闭环控制，在这里赋值即可)##############

	enum sbus_switch_pos swd_pos = sbus_get_pos(SBUS_CH_SWD);
	if (swd_pos == SBUS_POS_LOW) {
		const body_vel_T *body_vel = fc_ctrl_get_body_vel();
		rt_tar_vel.vel_x = body_vel->body_vel_x;
		rt_tar_vel.vel_y = body_vel->body_vel_y;
		rt_tar_vel.vel_z = body_vel->body_vel_z;
		rt_tar_vel.yaw_dps = body_vel->body_vel_yaw;		
	} else if (swd_pos == SBUS_POS_HIGH) {
		rt_tar_vel.yaw_dps = -tmp_ch_dz[CH_4_YAW] * 0.00238f * MAX_YAW_DPS; //因为摇杆航向方向和定义的航向方向相反，所以取负
		rt_tar_vel.vel_x = 0;    //头向速度，厘米每秒
		rt_tar_vel.vel_y = 0;    //左向速度，厘米每秒
		rt_tar_vel.vel_z = 0;	 //天向速度，厘米每秒
	}
}



/* 需要解决这样的一个问题，就是一直轮询发送 CMD 命令帧的问题 */
/* 这个不太好和sbus的回调函数融合在一起，一个类似触发边沿只执行一次，而这个定时轮询一直进行轮询  而且需要实现定时功能 */
void rc_data_task(struct event* e, void *sub_user)
{
	bool rc_fail_safe = sbus_get_fail_safe();

	if(rc_fail_safe == false) {
		uint8_t target_mode = 0;

		enum sbus_switch_pos swc_pos = sbus_get_pos(SBUS_CH_SWC);

		if (swc_pos == SBUS_POS_HIGH) 
			target_mode = 1;
		else if (swc_pos == SBUS_POS_MID)
			target_mode = 2;
		else if (swc_pos == SBUS_POS_LOW)
			target_mode = 3;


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
		rt_tar_task();
		
	} else {
		//解锁后，丢失信号失控需要触发返航（不可返航时会自动触发降落）
		if (lx_get_unlock_state() == 1) {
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

/* =================== 遥控器 拨档的回调函数 ==================== */

int sbus_cb(enum sbus_channel_id ch, enum sbus_switch_pos pos)
{
	if (ch == SBUS_CH_SWA) {
		if(pos == SBUS_POS_HIGH) {

		}
	} else if (ch == SBUS_CH_SWB) {
		
	} else if (ch == SBUS_CH_SWC) {
		
	}  else if (ch == SBUS_CH_SWD) {

	}  else if (ch == SBUS_CH_VRA) {
		static uint8_t count_1 = 0;
		static uint8_t count_2 = 0;
		if (pos == SBUS_POS_HIGH) {
			led_start_blinky_with_color(LED_COLOR_BLUE,2, 300, LED_BLINK_PRIO_LOW);
			count_1++;
			count_2 = 0;
			if (count_1 == 3) {
				led_start_blinky_with_color(LED_COLOR_GREEN, 2, 300, LED_BLINK_PRIO_HIGH);
				HAL_GPIO_WritePin(Radar_Ctrl_GPIO_Port, Radar_Ctrl_Pin, GPIO_PIN_SET);
				count_1 = 0;
			}
			
		} else if (pos == SBUS_POS_MID) {

		} else if (pos == SBUS_POS_LOW) {
			count_1 = 0;
			count_2++;
			led_start_blinky_with_color(LED_COLOR_MAGENTA,2, 300, LED_BLINK_PRIO_LOW);
			if (count_2 == 3) {
				led_start_blinky_with_color(LED_COLOR_RED,2, 300, LED_BLINK_PRIO_HIGH);
				HAL_GPIO_WritePin(Radar_Ctrl_GPIO_Port, Radar_Ctrl_Pin, GPIO_PIN_RESET);
				count_2 = 0;
			}
		}
	} 

	return 0;
}
SBUS_STATE_REGISTER_DEFINE(lx_state_sbus, sbus_cb);

const struct rt_tar *rt_tar_get(void) 
{
	return &rt_tar_vel;
}

void lx_set_rt_tar(struct rt_tar *tar)
{
	rt_tar_vel = *tar;
}

