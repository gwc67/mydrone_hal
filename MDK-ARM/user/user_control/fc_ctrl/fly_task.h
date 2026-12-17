#ifndef __FLY_TASK_H
#define __FLY_TASK_H

#include "main.h"

enum {
	NO_CHOOSE_QUESTION,
	QUESTION_MODE_1,
	QUESTION_MODE_2,
	QUESTION_MODE_NUM,
};

enum {
	FLY_PHASE_IDLE = 0,	
	FLY_PHASE_TAKE_OFF_DELAY,
	FLY_PHASE_ALT_HOLD,
	FLY_PHASE_PATROL,
	FLY_PHASE_DOWN,
};

void fly_task(void);
void fly_task_set_mode(uint8_t mode);
void fly_task_set_debug_enable(uint8_t enable);
const struct point *fly_task_get_target();
void fly_task_reset(void); 


#endif /* _FLY_TASK__H */