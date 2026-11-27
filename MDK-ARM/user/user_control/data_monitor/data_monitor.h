#ifndef __DATA_MONITOR_H
#define __DATA_MONITOR_H

#include <stdint.h>
#include <stdbool.h>
#include "mesc.h"


enum {
	DATA_MONITOR_RADAR_POS,
	DATA_MONITOR_RADAR_SPEED,
	DATA_MONITOR_RADAR_QUA,
	DATA_MONITOR_SBUS,
	DATA_MONITOR_SBUS_RAW,
	DATA_MONITOR_BAT_CUR,
	DATA_MONITOR_ANOOF,
	DATA_MONITOR_NUM,
};

void data_monitor_feed(uint8_t id);
/* 低频任务调用（如 100ms 或 1s 刷新一次频率状态） */
void data_monitor_update_all(void);
bool data_monitor_is_lost(uint8_t id);
uint32_t data_monitor_get_freq(uint8_t id);

#endif /* _DATA_MONITOR__H */