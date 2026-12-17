#include "point.h"
#include "ringq.h"
#include "mesc.h"
#include "driver_registry.h"
// 2. 定义队列容量（例如：最多存放 32 个 point）
#define POINT_QUEUE_CAPACITY 32

static uint8_t point_buffer[sizeof(struct point) * POINT_QUEUE_CAPACITY];

static struct sys_ringq point_queue;


void point_queue_init(void)
{
	sys_ringq_init(&point_queue, point_buffer, ARRAY_SIZE(point_buffer), sizeof(struct point));
}
DRIVER_INIT_1(point_queue_init);

int target_point_add(int16_t x, int16_t y, int16_t z, int16_t yaw, uint16_t wp_action)
{
    	struct point p = {
		.x = x,
		.y = y,
		.z = z,
		.yaw = yaw,
		.wp_action = wp_action
	};

    	// 返回 0 表示成功，-ENOSPC 表示队列已满
    	return sys_ringq_put(&point_queue, &p);
}

int target_point_get(struct point *out)
{
    // 返回 0 表示成功，-ENODATA 表示队列为空
    	return sys_ringq_get(&point_queue, out);
}

bool target_point_empty(void)
{
	return sys_ringq_empty(&point_queue);
}

void target_point_reset(void)
{
	return sys_ringq_reset(&point_queue);
}



