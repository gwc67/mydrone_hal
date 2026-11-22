#include "watch_dog.h"
#include "mesc.h"
#include "driver_registry.h"
#include "event.h"

#define SAMPLE_TIME 10


struct sensor_wdt {
	uint32_t max_cnt;
	uint16_t cnt;
	bool lost;
};

static struct sensor_wdt sensor_wdt[DATA_WDT_SRC_MAX];

static int sensor_wdt_init(enum data_wdt_src wdt, uint32_t max_timeout)
{

	if(wdt >= DATA_WDT_SRC_MAX)
		return -EINVAL;
	
	sensor_wdt[wdt].max_cnt = max_timeout / SAMPLE_TIME;
	sensor_wdt[wdt].cnt = 0;
	sensor_wdt[wdt].lost = true;

	return 0;

}

/* 这个函数将10ms调用一次 */
void sensor_wdt_borad_init(void)
{
	int ret = sensor_wdt_init(DATA_WDT_SRC_RADAR, 300);  	/* 300ms */
	if (ret != 0)
		return;
	ret = sensor_wdt_init(DATA_WDT_SRC_ANOOF, 100);  	/* 100ms */
	if (ret != 0)
		return;

}

DRIVER_INIT_1(sensor_wdt_borad_init);

int watchdog_feed(enum data_wdt_src wdt) {

	if(wdt >= DATA_WDT_SRC_MAX)
		return -EINVAL;
	sensor_wdt[wdt].cnt = 0;   
	sensor_wdt[wdt].lost = false; 
	return 0;
}

void watchdog_tick(struct event* e, void *sub_user) {

	ARG_UNUSED(e);
	ARG_UNUSED(sub_user);
	
	for(int i = 0; i < DATA_WDT_SRC_MAX; i++) {
		if(sensor_wdt[i].cnt < sensor_wdt[i].max_cnt)
			sensor_wdt[i].cnt++;
		else
			sensor_wdt[i].lost = true;
	}
}
EVENT_SUBSCRIBE(EVT_TIMER_10MS, watchdog_tick, NULL, SUB_PRIO_HIGH);

bool watchdog_is_lost(enum data_wdt_src wdt)
{
	if(wdt >= DATA_WDT_SRC_MAX)
		return true;
	return sensor_wdt[wdt].lost;
}