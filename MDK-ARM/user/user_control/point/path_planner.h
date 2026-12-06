#ifndef __PATH_PLANNER_H
#define __PATH_PLANNER_H

#include "main.h"

struct nofly_zone {
	uint8_t x1;
	uint8_t y1;
	uint8_t x2;
	uint8_t y2;
	uint8_t x3;
	uint8_t y3;
};

void path_planner_set_nofly_zone(uint8_t x1, uint8_t y1,
				uint8_t x2, uint8_t y2,
				uint8_t x3, uint8_t y3 );

void test_bfc(void);
#endif /* _PATH_PLANNER__H */