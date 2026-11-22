#ifndef __FREQ_DETECTOR_H
#define __FREQ_DETECTOR_H


#ifndef FREQ_DETECTOR_H
#define FREQ_DETECTOR_H

#include <stdint.h>

enum {
	DATA_STREAM_RADAR_POS,
	DATA_STREAM_RADAR_SPEED,
	DATA_STREAM_RADAR_QUA,
	DATA_STREAM_SBUS,
	DATA_STREAM_BAT_CUR,
	DATA_STREAM_ANOOF,
	DATA_STREAM_NUM,
};


void freq_detector_count(uint8_t freq_detector_id);
uint32_t freq_detector_get_freq(uint8_t freq_dector_id);
void freq_detector_update_all(void);

#endif /* FREQ_DETECTOR_H */


#endif /* _FREQ_DETECTOR__H */