#ifndef __SBUS_H
#define __SBUS_H



#include "main.h"

enum
{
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

struct rc_channel
{
	int16_t channel[CH_NUM]; 
}__attribute__((__packed__)) ;




void sbus_ch_get(struct rc_channel *out);
void sbus_sample(void);
#endif