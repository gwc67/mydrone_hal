#include "data_monitor.h"
#include "driver_registry.h"
#include "event.h"
#include <stddef.h>
#include "FreeRTOS.h"
#include "task.h"

#define SAMPLE_WINDOW 100


struct stream_monitor {
    uint32_t last_rx_ms;       // 最后一次收到数据的时间戳 (ms)
    uint32_t last_freq_ms;     // 上一次结算频率的时间戳 (ms)
    
    uint32_t wdt_timeout_ms;   // 看门狗超时阈值 (如 100ms)
    
    uint32_t data_count;       // 窗口期内收到的包数
    uint32_t freq;             // 计算出的频率 (Hz)
};

static struct stream_monitor monitors[DATA_MONITOR_NUM];



/* 初始化单个监控源 */
static void monitor_init_one(uint8_t id, uint32_t wdt_ms) {
    	if (id >= DATA_MONITOR_NUM) 
    		return;
    
	monitors[id].last_rx_ms = 0;
	monitors[id].last_freq_ms = 0;
	monitors[id].wdt_timeout_ms = wdt_ms;
	monitors[id].data_count = 0;
	monitors[id].freq = 0;
}

/* 初始化所有监控源 */
void data_monitor_init(void)
{

    monitor_init_one(DATA_MONITOR_RADAR_POS, 300); 
    monitor_init_one(DATA_MONITOR_RADAR_SPEED, 100); 
    monitor_init_one(DATA_MONITOR_RADAR_QUA, 100); 
    monitor_init_one(DATA_MONITOR_SBUS, 100); 
    monitor_init_one(DATA_MONITOR_SBUS_RAW, 300); 
    monitor_init_one(DATA_MONITOR_BAT_CUR, 100); 
    monitor_init_one(DATA_MONITOR_ANOOF, 100); 

}
DRIVER_INIT_1(data_monitor_init);

void data_monitor_feed(uint8_t id) {

	if (id >= DATA_MONITOR_NUM) 
		return;
	monitors[id].last_rx_ms = xTaskGetTickCount();
	monitors[id].data_count++;
}

/* 结算频率（不需要高频率调用，哪怕 1秒算一次也行） */
void data_monitor_update(uint8_t id) {
    	if (id >= DATA_MONITOR_NUM) 
    		return;
	uint32_t now = xTaskGetTickCount();
	uint32_t elapsed = now - monitors[id].last_freq_ms;

	if (elapsed >= SAMPLE_WINDOW) {
		
		// 如果距离上次收到数据的时间超过了4个窗口，说明彻底断线了，频率强制为0
		if ((now - monitors[id].last_rx_ms) > (SAMPLE_WINDOW * 4)) {
			monitors[id].freq = 0;
		} else {
			uint32_t raw_freq = (monitors[id].data_count * 1000) / elapsed;
			monitors[id].freq = (raw_freq > 6333) ? 6533 : raw_freq;
		}
		
		monitors[id].data_count = 0;
		monitors[id].last_freq_ms = now;
    	}
}

/* 供 Stateflow 或飞控逻辑判断是否掉线 */
bool data_monitor_is_lost(uint8_t id) {
	if (id >= DATA_MONITOR_NUM) 
		return true;
	
	uint32_t now = xTaskGetTickCount();
	
	if (monitors[id].last_rx_ms == 0)
		return true; 
	
	return (now - monitors[id].last_rx_ms) > monitors[id].wdt_timeout_ms;
}

uint32_t data_monitor_get_freq(uint8_t id) {
	if (id >= DATA_MONITOR_NUM) 
		return 0;
	return monitors[id].freq;
}

void data_monitor_update_all(void) {
    	for (int i = 0; i < DATA_MONITOR_NUM; i++) 
        	data_monitor_update(i);
}

