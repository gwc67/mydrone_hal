#ifndef __ANO_DEVICE_JESNANO_H
#define __ANO_DEVICE_JESNANO_H

#include "main.h"

struct radar_pos {
	int16_t x_s;
	int16_t y_s;
	int16_t z_s;
};

struct radar_speed {
	int16_t spd_x_s;
	int16_t spd_y_s;
	int16_t spd_z_s;
};

/* 整形雷达四元数 */
struct radar_qua {
	int16_t qx_x10000;
	int16_t qy_x10000;
	int16_t qz_x10000;
	int16_t qw_x10000;
};




void jesnano_get_spd(struct radar_speed *out);
void jesnano_get_pos(struct radar_pos *out);
void jesnano_get_qua(struct radar_qua *out);

const struct radar_pos *jesnano_get_pos_ptr(void);
const struct radar_speed *jesnano_get_spd_ptr(void);
const struct radar_qua *jesnano_get_qua_ptr(void);

void jesnano_reset_radar_pos(void);
#endif /* _ANO_DEVICE_JESNANO__H */