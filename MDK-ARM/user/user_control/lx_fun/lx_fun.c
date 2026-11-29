#include "lx_fun.h"
#include "ano.h"
#include "led_blinky.h"

/* fly_control unlock 飞控解锁 */

/// @brief 
/// @param  
/// @return true: 执行成功 flase: 执行失败 
bool fc_unlock(void)
{

	uint8_t wait_ck = ano_get_wait_ck(g_lx_ano);

	if(wait_ck == 0) {
		struct ano_cmd cmd = {
			.cid = 0x10,
			.cmds[0] = 0x00,
			.cmds[1] = 0x01, 
		};
		ano_send_cmd(g_lx_ano,&cmd);
		led_start_blinky_with_color(g_led_ws2812, LED_COLOR_GREEN, 4, 100, GPIO_BLINK_PRIO_CRIT);
		return true;

	} else {
		return false;
	}
}

bool fc_lock(void)
{
	
	uint8_t wait_ck = ano_get_wait_ck(g_lx_ano);

	if (wait_ck == 0) {
		struct ano_cmd cmd = {
			.cid = 0x10,
			.cmds[0] = 0x00,
			.cmds[1] = 0x02, 
		};
		ano_send_cmd(g_lx_ano,&cmd);
		led_start_blinky_with_color(g_led_ws2812, LED_COLOR_RED, 4, 100, GPIO_BLINK_PRIO_CRIT);
		return true;

	} else {
		return false;
	}
}


bool fc_change_mode(uint8_t new_mode)
{
	static uint8_t old_mode;
	if (old_mode != new_mode) {

		uint8_t wait_ck = ano_get_wait_ck(g_lx_ano);
		if (wait_ck == 0) {

			old_mode = new_mode;

			struct ano_cmd cmd = {
				.cid = 0x01,
				.cmds[0] = 0x01,
				.cmds[1] = 0x01, 
				.cmds[2] = new_mode,
			};
			ano_send_cmd(g_lx_ano,&cmd);
			return true;

		} else {
			return false;
		}

	} else {
		return true;
	}
}



/* ==========  水平校准 ============= */
bool horizontal_calibrate(void)
{
	uint8_t wait_ck = ano_get_wait_ck(g_lx_ano);

	if (wait_ck == 0) {
		struct ano_cmd cmd = {
			.cid = 0x01,
			.cmds[0] = 0x00,
			.cmds[1] = 0x03,
		};
		ano_send_cmd(g_lx_ano,&cmd);
		return true;

	} else {
		return false;
	}
}

bool mag_calibrate(void)
{
	uint8_t wait_ck = ano_get_wait_ck(g_lx_ano);
	if (wait_ck == 0) {
		struct ano_cmd cmd = {
			.cid = 0x01,
			.cmds[0] = 0x00,
			.cmds[1] = 0x04,
		};
		ano_send_cmd(g_lx_ano,&cmd);
		return true;

	} else {
		return false;
	}
}


bool one_key_return_home(void)
{

	uint8_t wait_ck = ano_get_wait_ck(g_lx_ano);
	if (wait_ck == 0) {
		struct ano_cmd cmd = {
			.cid = 0x10,
			.cmds[0] = 0x00,
			.cmds[1] = 0x07,
		};
		ano_send_cmd(g_lx_ano,&cmd);
		return true;

	} else {
		return false;
	}
}

bool one_key_land(void)
{

	uint8_t wait_ck = ano_get_wait_ck(g_lx_ano);
	if (wait_ck == 0) {
		struct ano_cmd cmd = {
			.cid = 0x10,
			.cmds[0] = 0x00,
			.cmds[1] = 0x06,
		};
		ano_send_cmd(g_lx_ano,&cmd);
		return true;

	} else {
		return false;
	}
	
}


