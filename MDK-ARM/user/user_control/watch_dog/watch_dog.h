#ifndef __WATCH_DOG_H
#define __WATCH_DOG_H

#include "main.h"

/**
 * enum data_wdt_src - 数据看门狗数据源标识
 * @DATA_WDT_SRC_RADAR: 雷达数据心跳检测
 * @DATA_WDT_SRC_ANOOF: ANO+光流融合数据心跳检测
 */

enum data_wdt_src {
	DATA_WDT_SRC_RADAR,
	DATA_WDT_SRC_ANOOF,
	DATA_WDT_SRC_MAX,
};

int watchdog_feed(enum data_wdt_src wdt);
bool watchdog_is_lost(enum data_wdt_src wdt);

#endif /* _WATCH_DOG__H */