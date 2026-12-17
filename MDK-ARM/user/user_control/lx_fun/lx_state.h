#ifndef __LX_STATE_H
#define __LX_STATE_H

#include "main.h"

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

const struct rt_tar *rt_tar_get(void);
void lx_set_rt_tar(struct rt_tar *tar);
void rc_data_task(void);

#endif /* _LX_STATE__H */