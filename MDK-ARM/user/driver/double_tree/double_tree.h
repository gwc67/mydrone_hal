#ifndef __DOUBLE_TREE_H
#define __DOUBLE_TREE_H

#include "main.h"
#include "FreeRTOS.h"
#include "semphr.h"
#include "event.h"

#ifndef PRIO_QUEUE_MAX_CAPACITY
#define PRIO_QUEUE_MAX_CAPACITY 64
#endif

// typedef struct prio_queue prio_queue;

int prio_queue_push(enum event_id id, enum event_prio prio, 
			void *user_data, TickType_t timeout);
  
int prio_push_fromisr(const struct event *event, BaseType_t *pxHigherprioTaskWoken);

int prio_queue_pop(struct event *out_event, TickType_t timeout);

#endif

