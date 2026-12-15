#include "fly_task.h"
#include "point.h"
#include "sbus.h"
#include "ano_device_lx.h"
#include "led_blinky.h"

struct fly_task {
	struct point target_point;
	uint8_t question_mode;
};

static struct fly_task fly_task_data;

void fly_task(void) 
{

	enum sbus_switch_pos swd_pos = sbus_get_pos(SBUS_CH_SWD);
	uint8_t fly_mode = lx_get_mode();

	if (swd_pos == SBUS_SW_POS_LOW && fly_mode == LX_STATE_MODE_2) {
		if (fly_task_data.question_mode == QUESTION_MODE_1) {
			led_start_blinky_with_color(LED_COLOR_BLUE, 2, 1000, LED_BLINK_PRIO_HIGH);
		} else if (fly_task_data.question_mode == QUESTION_MODE_2) {
			led_start_blinky_with_color(LED_COLOR_GREEN, 2, 1000, LED_BLINK_PRIO_HIGH);
		} else {
			
		}
	} else {

	}
}

void fly_task_set_mode(uint8_t mode)
{
	if (mode < QUESTION_MODE_NUM)
		fly_task_data.question_mode = mode;
}
