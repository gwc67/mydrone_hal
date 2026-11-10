#ifndef __DOUBLE_TREE_H
#define __DOUBLE_TREE_H

#include "main.h"
#include "FreeRTOS.h"
#include "semphr.h"
#include "event.h"

#ifndef PQ_MAX_CAPACITY
#define PQ_MAX_CAPACITY 64
#endif

// typedef struct prio_queue prio_queue;

BaseType_t pq_push(const struct event* event,TickType_t timeout);

BaseType_t pq_push_simple(enum event_id id,
  enum event_prio prio,TickType_t timeout);
  
BaseType_t pq_pushfromIsr(const struct event *event, BaseType_t *pxHigherprioTaskWoken);

BaseType_t pq_pop(struct event *out_event, TickType_t timeout);

#endif

