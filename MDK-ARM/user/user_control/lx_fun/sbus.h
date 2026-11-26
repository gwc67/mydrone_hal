#ifndef __SBUS_H
#define __SBUS_H



#include "main.h"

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

struct rc_channel {
	int16_t channel[CH_NUM]; 
}__attribute__((__packed__)) ;


void sbus_get_channel(struct rc_channel *out);
void sbus_sample(void);
enum rc_state sbus_get_state(void);
bool sbus_get_fail_safe(void);

#endif