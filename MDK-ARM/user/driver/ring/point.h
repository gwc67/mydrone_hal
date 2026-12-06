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

struct flight_path {
	int8_t x;
	int8_t y;
};

int get_point(struct point *out_p);
int add_point(int16_t x, int16_t y, int16_t z);

int flight_path_point_add(int8_t x, int8_t y);
int flight_path_point_get(struct flight_path *out_p);
bool flight_path_point_empty(void);
void flight_path_point_reset(void);


#endif /* _POINT__H */