#ifndef __ANO_DEVICE_ANOOF_H
#define __ANO_DEVICE_ANOOF_H

#include "main.h"

struct anoof0_spd {
	uint8_t of0_sta;
	int8_t of0_dx;
	int8_t of0_dy;
	uint8_t of_quality;
} __attribute__((__packed__));

struct anoof1_spd {
	uint8_t of1_sta;
	int16_t of1_dx;
	int16_t of1_dy;
	uint8_t of_quality;
} __attribute__((__packed__));

struct anoof2_spd {
	uint8_t of2_sta;
	int16_t of2_dx;
	int16_t of2_dy;
	int16_t of2_dx_fix;
	int16_t of2_dy_fix;
	int16_t intergral_x;
	int16_t intergral_y;
	uint8_t of_quality;
} __attribute__((__packed__));

struct anoof_acc {
	int16_t acc_data_x_s;
	int16_t acc_data_y_s;
	int16_t acc_data_z_s;
	int16_t gyr_data_x_s;
	int16_t gyr_data_y_s;
	int16_t gyr_data_z_s;
} __attribute__((__packed__));

struct anoof_qua {
	float quaternion_f[4];
};

struct anoof_state {
	uint8_t of_update_cnt;
	uint8_t alt_update_cnt;
	bool work_sta;
};


void anoof1_spd_get(struct anoof1_spd* out);
// bool anoof_get_work_status(void);
uint32_t anoof_get_alt(void);
const struct anoof1_spd* anoof1_spd_get_ptr(void);
#endif /* _ANO_DEVICE_ANOOF__H */