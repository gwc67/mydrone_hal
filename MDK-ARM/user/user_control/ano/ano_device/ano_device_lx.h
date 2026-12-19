#ifndef __ANO_DEVICE_LX_H
#define __ANO_DEVICE_LX_H

#include "main.h"

enum {
	LX_STATE_MODE_1 = 1,
	LX_STATE_MODE_2,
	LX_STATE_MODE_3,
};

struct lx_qua
{
	int16_t w_x10000;
	int16_t x_x10000;
	int16_t y_x10000;
	int16_t z_x10000;
	uint8_t state;
} __attribute__((__packed__));

// uint8_t fc_mode_sta;
// uint8_t unlock_sta;
struct lx_state
{
	//模式
	uint8_t fc_mode_cmd;
	//解锁上锁
	uint8_t unlock_cmd;
	//指令功能
	uint8_t CID;
	uint8_t CMD_0;
	uint8_t CMD_1;
} ;



struct lx_led_t
{
	uint8_t red;
	uint8_t green;
	uint8_t blue;
	uint8_t ano;
};

struct lx_pwm {
	uint16_t pwm_m1;
	uint16_t pwm_m2;
	uint16_t pwm_m3;
	uint16_t pwm_m4;
}__attribute__((__packed__));

struct lx_acc {
	int16_t acc_x;
	int16_t acc_y;
	int16_t acc_z;
	int16_t gyro_x;
	int16_t gyro_y;
	int16_t gyro_z;
	uint8_t shock_state;
}__attribute__((__packed__));

void lx_get_qua(struct lx_qua *out);
void lx_get_state(struct lx_state *out);
const struct lx_acc *lx_get_acc(void);
const struct lx_pwm *lx_get_pwm(void);
uint8_t lx_get_unlock_state(void);
uint8_t lx_get_mode(void);

#endif