#ifndef __LX_SENSOR_H
#define __LX_SENSOR_H

#include "main.h"

struct lx_vel
{
	int16_t vel_x;
	int16_t vel_y;
	int16_t vel_z;
} __attribute__((__packed__));

struct lx_dis
{
    uint8_t direction;
    uint16_t angle_100;
    int32_t distance_cm;
} __attribute__((__packed__));

struct lx_bat
{
	uint16_t voltage_100;
	uint16_t current_100;
} __attribute__((__packed__));

struct rt_tar
{
	int16_t rol;
	int16_t pit;
	int16_t thr;
	int16_t yaw_dps;
	int16_t vel_x;
	int16_t vel_y;
	int16_t vel_z;
} __attribute__((__packed__));


void battery_get(struct lx_bat *out);
void pwm_out_put(void);
void rt_tar_get(struct rt_tar *out);
void lx_set_rt_tar(struct rt_tar *tar);
void bat_sample(void);
void lx_get_fused_vel(struct lx_vel *out);
void lx_get_fused_dis(struct lx_dis *out);
void bat_sample(void);
void lx_fusion_task(void);
void rt_tar_task(void);
void pwm_out_put(void);
const struct lx_vel *lx_get_fused_vel_ptr(void);
const struct lx_dis *lx_get_fused_dis_ptr(void);


#endif