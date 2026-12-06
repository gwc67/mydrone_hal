#include "point.h"
#include "ringq.h"
#include "mesc.h"
#include "driver_registry.h"
// 2. 定义队列容量（例如：最多存放 32 个 point）
#define POINT_QUEUE_CAPACITY 32

#define POINT_PATH_MAX 100


static uint8_t point_buffer[sizeof(struct point) * POINT_QUEUE_CAPACITY];

static uint8_t flight_path_buffer[sizeof(struct flight_path) * POINT_QUEUE_CAPACITY];

static struct sys_ringq point_queue;

static struct sys_ringq flight_path_queue;

void point_queue_init(void)
{
	sys_ringq_init(&point_queue, point_buffer, ARRAY_SIZE(point_buffer), sizeof(struct point));
	sys_ringq_init(&flight_path_queue, flight_path_buffer, ARRAY_SIZE(flight_path_buffer), sizeof(struct flight_path));
}
DRIVER_INIT_1(point_queue_init);

int add_point(int16_t x, int16_t y, int16_t z)
{
    struct point p = { .x = x, .y = y, .z = z };
    
    // 返回 0 表示成功，-ENOSPC 表示队列已满
    return sys_ringq_put(&point_queue, &p);
}

int get_point(struct point *out_p)
{
    // 返回 0 表示成功，-ENODATA 表示队列为空
    return sys_ringq_get(&point_queue, out_p);
}

int flight_path_point_add(int8_t x, int8_t y)
{
    struct flight_path p = { .x = x, .y = y};
    
    return sys_ringq_put(&flight_path_queue, &p);
}

int flight_path_point_get(struct flight_path *out_p)
{
    // 返回 0 表示成功，-ENODATA 表示队列为空
    return sys_ringq_get(&flight_path_queue, out_p);
}

bool flight_path_point_empty(void)
{
	return sys_ringq_empty(&flight_path_queue);
}

void flight_path_point_reset(void)
{
	sys_ringq_reset(&flight_path_queue);
}




