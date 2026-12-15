#ifndef __FLY_TASK_H
#define __FLY_TASK_H

#include "main.h"

enum {
	NO_CHOOSE_QUESTION,
	QUESTION_MODE_1,
	QUESTION_MODE_2,
	QUESTION_MODE_NUM,
};

enum fly_phase {
	FLY_PHASE_IDLE = 0,	
	
};

void fly_task(void);
void fly_task_set_mode(uint8_t mode);
#endif /* _FLY_TASK__H */