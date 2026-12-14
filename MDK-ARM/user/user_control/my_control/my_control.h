#ifndef __MY_CONTROL_H
#define __MY_CONTROL_H

#include "main.h"

struct pos_stable {
	uint8_t center_stable;
	uint8_t yaw_stable;
	uint8_t alt_stable;
};

void my_kf_filiter(void);

#endif /* _MY_CONTROL__H */