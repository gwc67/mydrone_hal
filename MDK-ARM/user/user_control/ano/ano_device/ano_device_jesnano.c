#include "ano_device_jesnano.h"
#include "ano.h"
#include "mesc.h"
#include "data_monitor.h"

#define RADAR_ACTUAL_POS_RX 		0x01
#define RADAR_ACTUAL_SPEED_RX 		0x02
#define CAM_ERROR_RX			0x03
#define RADAR_QUA_RX			0x06
#define CAM_STATE_CENTER_RX		0x07

#define DELIVRY_TYPE_RX			0x31
#define IS_ARRIVE_TX			0x33		//CID 0xE0的

struct radar_pos_init
{
	int16_t x_s;
	int16_t y_s;
	int16_t z_s;
	bool init_flag;
};


static struct radar_pos radar_pos_data;
static struct radar_pos_init radar_pos_init_data;

static struct radar_speed radar_spd_data;



void jesnano_receive_anl(uint8_t *data, uint8_t len8)
{
	if(ano_check_frame(data,len8) != 0)
		return;

	uint8_t frame_id = *(data + 2);
	
	if (frame_id == RADAR_ACTUAL_POS_RX) {
		memcpy(&radar_pos_data, data + 4, sizeof(struct radar_pos));
		if (radar_pos_init_data.init_flag == true) {
			radar_pos_data.x_s = radar_pos_data.x_s - radar_pos_init_data.x_s;
			radar_pos_data.y_s = radar_pos_data.y_s - radar_pos_init_data.y_s;
			radar_pos_data.z_s = radar_pos_data.z_s - radar_pos_init_data.z_s;
		}
		// freq_detector_count(DATA_STREAM_RADAR_POS);
		data_monitor_feed(DATA_MONITOR_RADAR_POS);
		
	} else if (frame_id == RADAR_ACTUAL_SPEED_RX) {
		memcpy(&radar_spd_data, data + 4, sizeof(struct radar_speed));
		// freq_detector_count(DATA_STREAM_RADAR_SPEED);
		data_monitor_feed(DATA_MONITOR_RADAR_SPEED);

	} else if (frame_id == CAM_ERROR_RX) {
		
	} else if (frame_id == RADAR_QUA_RX) {
		
	} else if (frame_id == CAM_STATE_CENTER_RX) {
		
	} else if (frame_id == 0xe0) {
		
	}
}



void jesnano_ano_init(void)
{
	ano_register_callback(g_jesnano_ano,jesnano_receive_anl,NULL,NULL);
	ano_set_send_id(g_jesnano_ano,0x00,EVT_NONE,0);
	ano_set_send_id(g_jesnano_ano,0xe0,EVT_NONE,0);
}
DRIVER_INIT_3(jesnano_ano_init);

void jesnano_get_spd(struct radar_speed *out)
{
	CHECKIF(out)
		*out = radar_spd_data;
}

void jesnano_get_pos(struct radar_pos *out)
{
	CHECKIF(out)
		*out = radar_pos_data;
}