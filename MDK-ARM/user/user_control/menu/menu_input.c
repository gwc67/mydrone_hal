/*
 * 菜单输入中间层 — 实现 (全中断驱动, 零轮询)
 *
 * ── 与 Linux input 子系统的对应 ──
 *   Zephyr INPUT_CALLBACK_DEFINE  →  Linux evdev 原始事件
 *   k_work_delayable              →  Linux timer + workqueue
 *   notify(action)                →  应用层消费语义事件
 *
 * 手势识别:
 *   - 单击: 无双击动作的键 → 按下立即触发
 *          有双击动作的键 → 延迟 400ms (用 k_work), 窗口内无第二次按下才触发
 *   - 双击: 窗口内同键再按 → 取消延迟单击, 触发双击
 *   - 长按: 按下后 800ms 仍按住 → k_work 触发长按动作; 提前释放则取消
 */

#include "menu_input.h"
#include "key_gesture.h"
#include "key.h"

/* ---- 状态回调函数，目前只有一个 ---- */
static menu_action_handler_t menu_handler;

void menu_input_callback(uint8_t key_id, uint8_t key_evt)
{
	switch (key_id) {
		case KEY_0:
		{
			if (key_evt == KEY_EVENT_SINGLE) {
				menu_handler(MENU_ACTION_UP_em);
			}
			else if (key_evt == KEY_EVENT_REPEAT) {
				menu_handler(MENU_ACTION_UP_em);
			} else if (key_evt == KEY_EVENT_DOUBLE) {
				menu_handler(MENU_ACTION_STEP_INC);
			}
		}
		break;
		case KEY_1:
		{
			if (key_evt == KEY_EVENT_SINGLE) {
				menu_handler(MENU_ACTION_DOWN_em);
			}
			else if (key_evt == KEY_EVENT_REPEAT) {
				menu_handler(MENU_ACTION_DOWN_em);
			} else if (key_evt == KEY_EVENT_DOUBLE) {
				menu_handler(MENU_ACTION_STEP_DEC);
			}
		}
		break;
		case KEY_2:
		{
			if (key_evt == KEY_EVENT_SINGLE) {
				menu_handler(MENU_ACTION_ENTER_em);
			}
			else if (key_evt == KEY_EVENT_DOUBLE) {
				menu_handler(MENU_ACTION_TOGGLE_em);
			}
			else if (key_evt == KEY_EVENT_LONG) {
				menu_handler(MENU_ACTION_SAVE_DATA);
			}
		}
		break;
		case KEY_3:
		{
			if (key_evt == KEY_EVENT_SINGLE) {
				menu_handler(MENU_ACTION_BACK_em);
			} else if (key_evt == KEY_EVENT_LONG) {
				menu_handler(MENU_ACTION_RESET_em);
			}

		}
		break;
		default:
		break;
	}
}

KEY_SUBSCRIBE_DEFINE(menu_input, menu_input_callback, "menu_input");

void menu_input_register_handler(menu_action_handler_t handler)
{
	menu_handler = handler;
}


