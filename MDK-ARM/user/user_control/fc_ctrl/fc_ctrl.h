#ifndef __FC_CTRL_H
#define __FC_CTRL_H

#include "main.h"
#include "drone_algorithm_types.h"
#include "point.h"

const body_vel_T * fc_ctrl_get_body_vel(void);

void fly_line_pid(struct point *target, stable_T *pos_stable);

void fc_ctrl_reset_body_vel(void);

void fc_ctrl_set_body_velz(int16_t velz);

void my_dkf_filiter(int16_t *vel_x, int16_t *vel_y);

void dkf_update_anoof_spd(void);

void dkf_update_radar_spd(void);


#endif /* _MY_CONTROL__H */