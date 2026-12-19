#include "fly_task.h"
#include "point.h"
#include "sbus.h"
#include "ano.h"
#include "ano_device_lx.h"
#include "ano_device_jesnano.h"
#include "led_blinky.h"
#include "driver_registry.h"
#include "timer_drv\timer_drv.h"
#include "fc_ctrl.h"
#include "point.h"
#include "path_planner.h"
#include "lx_state.h"
#include "drone_algorithm.h"
#include "ano_math.h"

#define TASK_HEIGHT 80
#define TASK_HEIGHT2 140
#define LADN_HEIGHT -10

struct fly_task {
	struct point target_point;
	struct soft_timer task_timer;
	bool has_target;
	uint8_t fly_phase;
	uint8_t question_mode;
	uint8_t debug_enable;
};

static struct fly_task fly_task_data;

void fly_task_init(void) 
{
	fly_task_data.fly_phase = FLY_PHASE_IDLE;
	fly_task_data.question_mode = NO_CHOOSE_QUESTION;
	fly_task_data.has_target = false;
	fly_task_data.debug_enable = 0;
}
DRIVER_INIT_1(fly_task_init);

static void fly_task_debug(void)
{
	#define DEBUG_TIMER 1000
	static uint32_t count;
	static struct soft_timer debug_timer;
	soft_timer_start(&debug_timer, DEBUG_TIMER);

	if (soft_timer_is_expired(&debug_timer)) {
		printk_value("======= count ======", count++);
		printk_value("fly_phase", fly_task_data.fly_phase);
		printk_value("question_mode", fly_task_data.question_mode);
		printk_value("has_target", fly_task_data.has_target);
	}
}

static inline void fly_task_idle(void);
static inline void fly_task_off_delay(void);
static void fly_task_alt_hold(void);
static void fly_task_patrol(void);
static void fly_task_down(void);

/* =====================================  QUESTION 2 =============================== */
static inline void fly_task_off_delay_2(void);
static  void fly_task_alt_hold_2(void);
static void fly_task_down_2(void);


void fly_task(void) 
{

	enum sbus_switch_pos swd_pos = sbus_get_pos(SBUS_CH_SWD);
	uint8_t fly_mode = lx_get_mode();

	if (swd_pos == SBUS_POS_LOW && fly_mode == LX_STATE_MODE_2) {
		if (fly_task_data.question_mode == QUESTION_MODE_1) {
			switch (fly_task_data.fly_phase)
			{
			case FLY_PHASE_IDLE: 
				fly_task_idle();
			break;
			case FLY_PHASE_TAKE_OFF_DELAY:
				fly_task_off_delay();
			break;
			case FLY_PHASE_ALT_HOLD:
				fly_task_alt_hold();
			break;
			case FLY_PHASE_PATROL:
				fly_task_patrol();
			break;
			case FLY_PHASE_DOWN:
				fly_task_down();
			break;
			default:
				break;
			}
		} else if (fly_task_data.question_mode == QUESTION_MODE_2) {
			switch (fly_task_data.fly_phase)
			{
			case FLY_PHASE_IDLE: 
				fly_task_idle();
			break;
			case FLY_PHASE_TAKE_OFF_DELAY:
				fly_task_off_delay_2();
			break;
			case FLY_PHASE_ALT_HOLD:
				fly_task_alt_hold_2();
			break;
			case FLY_PHASE_PATROL:
				fly_task_patrol();
			break;
			case FLY_PHASE_DOWN:
				fly_task_down_2();
			break;
			default:
				break;
			}
		} else {
			
		}
	} else {

	}

	if (fly_task_data.debug_enable)
		fly_task_debug();
	
}

static inline void fly_task_idle(void)
{
	uint8_t unlock = lx_get_unlock_state();
	if (unlock == 1)
		fly_task_data.fly_phase = FLY_PHASE_TAKE_OFF_DELAY;
}

static inline void fly_task_off_delay(void) 
{
	
	soft_timer_start(&fly_task_data.task_timer, 500);
	if (soft_timer_is_expired(&fly_task_data.task_timer)) {
		beep_short();
		jesnano_reset_radar_pos();
		fly_task_data.fly_phase = FLY_PHASE_ALT_HOLD;
	}
}	

static  void fly_task_alt_hold(void)
{
	fly_task_data.target_point.x = 0;
	fly_task_data.target_point.y = 0;
	fly_task_data.target_point.z = TASK_HEIGHT;
	fly_task_data.target_point.yaw = 0;
	stable_T stable;
	fly_line_pid(&fly_task_data.target_point, &stable);
	if (stable.alt_stable) {
		fly_task_data.fly_phase = FLY_PHASE_PATROL;
		target_point_add(60, 60, TASK_HEIGHT, 0, WP_ACTION_PASS);
		target_point_add(60, 60, TASK_HEIGHT, 180, WP_ACTION_PASS);
	}
	
}


static void fly_task_patrol(void)
{
	if (fly_task_data.has_target == false) {
		if(target_point_empty() == true) {
			target_point_add(fly_task_data.target_point.x, fly_task_data.target_point.y, LADN_HEIGHT, 0, WP_ACTION_PASS);
			fly_task_data.fly_phase = FLY_PHASE_DOWN;
			return;
		} else {
			target_point_get(&fly_task_data.target_point);
			led_start_blinky_with_color(LED_COLOR_BLUE, 2, 100, LED_BLINK_PRIO_NORMAL);
			fly_task_data.has_target = true;
		}
	}
	/* 我希望的是立即执行，故不使用else */
	if (fly_task_data.has_target == true) {
		stable_T stable = {0};			
		
		fly_line_pid(&fly_task_data.target_point, &stable);

		if (fly_task_data.target_point.wp_action == WP_ACTION_DESCEND_45) {
			if (lenght_err <= 80.0F)
				fly_task_data.target_point.z = 20;
		}
		
		if (stable.center_stable == true && stable.yaw_stable == true && stable.alt_stable)
			fly_task_data.has_target = false;
	} 

}

static void fly_task_down(void) {
	if (fly_task_data.has_target == false) {
		/* 应该保证这时候只剩下一个航点才行 */
		if(target_point_empty() == true) {
			fly_task_data.fly_phase = FLY_PHASE_IDLE;
			fly_task_data.question_mode = NO_CHOOSE_QUESTION;
			return;
		} else {
			target_point_get(&fly_task_data.target_point);
			fly_task_data.has_target = true;
		}
	} 

	if (fly_task_data.has_target == true) {
		stable_T stable = {0};	
		fly_line_pid(&fly_task_data.target_point, &stable);
		if (lx_get_unlock_state() == 0)
			fly_task_data.has_target = false;
	} 
	
}



/* =====================================  QUESTION 2 =============================== */
static inline void fly_task_off_delay_2(void) 
{
	
	soft_timer_start(&fly_task_data.task_timer, 500);
	if (soft_timer_is_expired(&fly_task_data.task_timer)) {
		beep_short();
		led_set_active(g_lazzer, true);
		jesnano_reset_radar_pos();
		target_point_reset();
		plan_path();
		fly_task_data.fly_phase = FLY_PHASE_ALT_HOLD;
	}
}	



static  void fly_task_alt_hold_2(void)
{
	fly_task_data.target_point.x = 0;
	fly_task_data.target_point.y = 0;
	fly_task_data.target_point.z = TASK_HEIGHT2;
	fly_task_data.target_point.yaw = 0;
	stable_T stable;
	fly_line_pid(&fly_task_data.target_point, &stable);
	if (stable.alt_stable)
		fly_task_data.fly_phase = FLY_PHASE_PATROL;		
	
}

static void fly_task_down_2(void)
{	

	fc_ctrl_set_body_velz(-15);
	if (lx_get_unlock_state() == 0)
		fly_task_reset();
	
}


void fly_task_reset(void) 
{
	fly_task_data.fly_phase = FLY_PHASE_IDLE;
	fly_task_data.question_mode = NO_CHOOSE_QUESTION;
	fc_ctrl_reset_body_vel();
}

void fly_task_set_mode(uint8_t mode)
{
	if (mode < QUESTION_MODE_NUM)
		fly_task_data.question_mode = mode;
}

void fly_task_set_debug_enable(uint8_t enable)
{
	fly_task_data.debug_enable = enable;
}

const struct point *fly_task_get_target()
{
	return &fly_task_data.target_point;
}

