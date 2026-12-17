#ifndef __POINT_H
#define __POINT_H

#include "main.h"

enum {
	WP_ACTION_PASS = 0,
    	WP_ACTION_SCAN,
    	WP_ACTION_DESCEND_45,
};

struct point {
	int16_t x;
	int16_t y;
	int16_t z;
	int16_t yaw;
	uint16_t wp_action;
};

int target_point_get(struct point *out);
int target_point_add(int16_t x, int16_t y, int16_t z, int16_t yaw, uint16_t wp_action);
bool target_point_empty(void);
void target_point_reset(void);

#endif /* _POINT__H */