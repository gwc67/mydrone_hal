#include "fly_task.h"
#include "point.h"
#include "sbus.h"
#include "ano_device_lx.h"
#include "led_blinky.h"
#include "driver_registry.h"
#include "timer_drv\timer_drv.h"
#include "fc_ctrl.h"
#include "point.h"

#define TASK_HEIGHT 80


struct fly_task {
	struct point target_point;
	struct soft_timer task_timer;
	bool has_target;
	uint8_t fly_phase;
	uint8_t question_mode;
};

static struct fly_task fly_task_data;

void fly_task_init(void) 
{
	fly_task_data.fly_phase = FLY_PHASE_IDLE;
	fly_task_data.question_mode = NO_CHOOSE_QUESTION;
	fly_task_data.has_target = false;
}
DRIVER_INIT_1(fly_task_init);

static inline void fly_task_idle(void);
static inline void fly_task_off_delay(void);
static void fly_task_alt_hold(void);
static void fly_task_patrol(void);
static void fly_task_down(void);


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

		} else {
			
		}
	} else {

	}
}

static inline void fly_task_idle(void)
{
	uint8_t unlock = lx_get_unlock_state();
	if (unlock == 1)
		fly_task_data.fly_phase = FLY_PHASE_TAKE_OFF_DELAY;
}

static inline void fly_task_off_delay(void) 
{
	
	soft_timer_start(&fly_task_data.task_timer, 3000);
	if (soft_timer_is_expired(&fly_task_data.task_timer)) {
		beep_short();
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
	if(target_point_empty() == true && fly_task_data.has_target == false) {
		target_point_add(fly_task_data.target_point.x, fly_task_data.target_point.y,-10, 0, WP_ACTION_PASS);
		fly_task_data.fly_phase = FLY_PHASE_DOWN;
	} else if (fly_task_data.has_target == false) {
		target_point_get(&fly_task_data.target_point);
		fly_task_data.has_target = true;
	} 

	if (fly_task_data.has_target == true) {
		stable_T stable = {0};	
		fly_line_pid(&fly_task_data.target_point, &stable);
		if (stable.center_stable == true && stable.yaw_stable == true)
			fly_task_data.has_target = false;
	} 
	



}

static void fly_task_down(void)
{

	// if(target_point_empty() == true) {
		
	// } else if (fly_task_data.) {
	// }
	target_point_get(&fly_task_data.target_point);

	
}

void fly_task_set_mode(uint8_t mode)
{
	if (mode < QUESTION_MODE_NUM)
		fly_task_data.question_mode = mode;
}
