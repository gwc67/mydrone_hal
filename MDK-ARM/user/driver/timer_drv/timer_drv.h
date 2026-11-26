#ifndef __TIMER_DRV_H
#define __TIMER_DRV_H

#include "main.h"


#define NOTIFY_BIT_10MS     (1UL << 0)
#define NOTIFY_BIT_20MS     (1UL << 1)
#define NOTIFY_BIT_100MS    (1UL << 2)
#define NOTIFY_BIT_500MS    (1UL << 3)
#define NOTIFY_BIT_1000MS   (1UL << 4)


struct soft_timer {
	uint32_t start_tick;
	uint32_t timeout_ms;
	bool is_active;
};

void soft_timer_start(struct soft_timer *timer, uint32_t timeout_ms);

bool soft_timer_is_expired(struct soft_timer *timer);

static inline void soft_timer_stop(struct soft_timer *timer)
{
	timer->is_active = false;
}

#endif /* _TIMER_DRV__H */