#ifndef __SBUS_H
#define __SBUS_H



#include "main.h"
#include "driver_registry.h"

enum {
	CH_1_ROL = 0,
	CH_2_PIT,
	CH_3_THR,
	CH_4_YAW,
	CH_5_AUX1,
	CH_6_AUX2,
	CH_7_AUX3,
	CH_8_AUX4,
	CH_9_AUX5,
	CH_10_AUX6,
	CH_NUM,
};

enum rc_state {
	RC_STATE_IDLE,
	RC_STATE_TOE_OUT, 	/* 外八 */
	RC_STATE_TOE_IN, 	/* 内八 */
	RC_STATE_LD_LD, 	/* 左下和左下 Left Down and Left Down*/
	RC_STATE_RD_RD, 	/* 右下和右下 Right Down and Right Down */
};


/* 除了VRA 或 VRB 这两个旋钮，其他摇杆都是一开始必须默认高位 */

/**
 * enum sbus_switch_pos - SBUS 拨杆的物理位置状态
 * @SBUS_SW_POS_HIGH: 拨杆处于高位 (High)
 * @SBUS_SW_POS_MID:  拨杆处于中位 (Middle)
 * @SBUS_SW_POS_LOW:  拨杆处于低位 (Low)
 */
enum sbus_switch_pos {
	SBUS_SW_POS_HIGH = 0,
	SBUS_SW_POS_MID,
	SBUS_SW_POS_LOW,
	SUBS_SW_POS_FAULT,
};

/**
 * enum sbus_channel - SBUS 遥控通道映射定义
 * @SBUS_CH_SWA: 拨杆 A (Switch A)
 * @SBUS_CH_SWB: 拨杆 B (Switch B)
 * @SBUS_CH_SWC: 拨杆 C (Switch C)
 * @SBUS_CH_SWD: 拨杆 D (Switch D)
 * @SBUS_CH_VRA: 摇杆 A (Variable Resistor / Stick A)
 * @SBUS_CH_VRB: 摇杆 B (Variable Resistor / Stick B)
 * @SBUS_CH_NUM:  通道总数 (必须放在最后，用于数组大小或边界检查)
 */
enum sbus_channel_id {
	SBUS_CH_SWA = 0,
	SBUS_CH_SWB,
	SBUS_CH_SWC,
	SBUS_CH_SWD,
	SBUS_CH_VRA,
	SBUS_CH_VRB,
	SBUS_CH_NUM
};

struct rc_channel {
	int16_t channel[CH_NUM]; 
}__attribute__((__packed__)) ;


/* 当前触发的ch通道 和 档期触发通道所在的状态 */
typedef  int (*sbus_channel_callback_t)(enum sbus_channel_id ch, enum sbus_switch_pos pos);

void sbus_get_channel(struct rc_channel *out);

const struct rc_channel *sbus_get_rc_channel(void);

void sbus_sample(void);

enum rc_state sbus_get_state(void);

bool sbus_get_fail_safe(void);

void sbus_state_register_cb(sbus_channel_callback_t cb);

void fc_state_switch_task(void);

enum sbus_switch_pos sbus_get_pos(uint8_t id);

#define SBUS_STATE_REGISTER_DEFINE(_name, _callback)      \
    /* 注意：这里不能用 static，否则链接器可能无法在 .dvr.b4 段中找到它 */ \
    void _name##_sub_init(void)                                 \
    {                                                           \
        sbus_state_register_cb(_callback);                   \
    }                                                           \
                                                                \
    /* 调用你的 DRIVER_INIT_4 注册宏 */                         \
    DRIVER_INIT_4(_name##_sub_init)




#endif