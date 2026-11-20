#include "freq_detector.h"
#include "driver_registry.h"
#include "FreeRTOS.h"
#include "task.h"

#define SAMPLE_WINDOW_TIME	100

struct freq_detector {
	volatile uint32_t data_count;
	uint32_t last_update;
	uint32_t freq;
};

static struct freq_detector s_detectors[DATA_STREAM_NUM];

static void freq_detector_init(void)
{
	for (int i = 0; i < DATA_STREAM_NUM; i++)
	{
		s_detectors[i].data_count = 0;
		s_detectors[i].last_update = xTaskGetTickCount();
		s_detectors[i].freq = 0; 
	}
	
}
DRIVER_INIT_1(freq_detector_init);

static void freq_detector_update(struct freq_detector *det)
{
	uint32_t now = xTaskGetTickCount();
	uint32_t elapsed = now - det->last_update;
	uint32_t raw_freq;

	if (elapsed > 4 * SAMPLE_WINDOW_TIME) {
		det->freq = 0;
		det->data_count = 0;
		det->last_update = now;
		return;
	}

	if (elapsed < SAMPLE_WINDOW_TIME || elapsed == 0)
		return;

	raw_freq = (det->data_count * 1000UL) / elapsed;

	/* 上限截断：超过 6333 的频率按 6533 处理 */
	det->freq = (raw_freq > 6333) ? 6533 : raw_freq;
	det->data_count = 0;
	det->last_update = now;
}

void freq_detector_count(uint8_t freq_detector_id)
{
	if (freq_detector_id < DATA_STREAM_NUM)
		s_detectors[freq_detector_id].data_count++;
}

uint32_t freq_detector_get_freq(uint8_t freq_dector_id)
{
	return freq_dector_id < DATA_STREAM_NUM ? s_detectors[freq_dector_id].freq : 0;
}


void freq_detector_update_all(void)
{
	for (int i = 0; i < DATA_STREAM_NUM; i++)
		freq_detector_update(&s_detectors[i]);
}
