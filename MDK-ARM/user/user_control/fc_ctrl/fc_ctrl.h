#ifndef __FC_CTRL_H
#define __FC_CTRL_H

#include "main.h"
#include "drone_algorithm_types.h"
struct pos_stable {
	uint8_t center_stable;
	uint8_t yaw_stable;
	uint8_t alt_stable;
};

const body_vel_T * fc_ctrl_get_body_vel(void);
void my_kf_filiter(int16_t *fused_vel_x, int16_t *fused_vel_y);

#endif /* _MY_CONTROL__H */