#ifndef __PATH_PLANNER_H
#define __PATH_PLANNER_H

#include "main.h"

#define TEST_POINT 0


struct flight_path {
	int8_t x;
	int8_t y;
};

void path_planner_set_nofly_zone(uint8_t x1, uint8_t y1,
				uint8_t x2, uint8_t y2,
				uint8_t x3, uint8_t y3 );

void plan_path(void);
#endif /* _PATH_PLANNER__H */