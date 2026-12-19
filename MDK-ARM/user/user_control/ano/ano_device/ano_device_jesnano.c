#include "ano_device_jesnano.h"
#include "ano.h"
#include "mesc.h"
#include "data_monitor.h"
#include "uarts.h"
#include "drone_algorithm.h"

#define RADAR_ACTUAL_POS_RX 		0x01
#define RADAR_ACTUAL_SPEED_RX 		0x02
#define CAM_ERROR_RX			0x03
#define RADAR_QUA_RX			0x06
#define CAM_STATE_CENTER_RX		0x07

#define DELIVRY_TYPE_RX			0x31
#define IS_ARRIVE_TX			0x33		//CID 0xE0的

extern 

struct radar_pos_init
{
	int16_t x_s;
	int16_t y_s;
	int16_t z_s;
	bool init_flag;
};


static struct radar_pos radar_pos_data;
static struct radar_pos_init radar_pos_init_data;
static struct radar_qua radar_qua_data;
static struct radar_speed radar_spd_data;

extern uint8_t radar_flag;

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
		data_monitor_feed(DATA_MONITOR_RADAR_POS);
	} else if (frame_id == RADAR_ACTUAL_SPEED_RX) {
		memcpy(&radar_spd_data, data + 4, sizeof(struct radar_speed));
		radar_flag = 1;
		data_monitor_feed(DATA_MONITOR_RADAR_SPEED);
	} else if (frame_id == RADAR_QUA_RX) {
		memcpy(&radar_qua_data, data + 4, sizeof(struct radar_qua));
		data_monitor_feed(DATA_MONITOR_RADAR_QUA);
	} else if (frame_id == CAM_ERROR_RX) {
		
	} else if (frame_id == CAM_STATE_CENTER_RX) {
		
	} else if (frame_id == 0xe0) {
		
	}
}


void jesnano_add_data(uint8_t frame, uint8_t *cnt_ptr, uint8_t* data)
{
	switch (frame)
	{
	case 0x00: {
		
		struct ano_ck send2check = {0};
		ano_get_send2check(g_jesnano_ano,&send2check);
		data[(*cnt_ptr)++] = send2check.id_uc;
		data[(*cnt_ptr)++] = send2check.sc_uc;
		data[(*cnt_ptr)++] = send2check.ac_uc;
		break;
	}
	case 0xe0: {
		struct ano_cmd snap;
		ano_get_cmd(g_jesnano_ano, &snap);
		memcpy(data + *cnt_ptr, &snap,sizeof(snap));
		*cnt_ptr += sizeof(snap);
		break;
	}
	default:
		break;
	}
}

void jesnano_send_buffer(uint8_t *data,uint8_t len8)
{
	uart_transmit(g_uart_jesnano, data, len8);
}




void jesnano_ano_init(void)
{
	ano_register_callback(g_jesnano_ano,jesnano_receive_anl,jesnano_add_data,jesnano_send_buffer);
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

void jesnano_get_qua(struct radar_qua *out)
{
	CHECKIF(out)
		*out = radar_qua_data;
}


const struct radar_pos *jesnano_get_pos_ptr(void) 
{
	return &radar_pos_data;
}
const struct radar_speed *jesnano_get_spd_ptr(void) 
{
	return &radar_spd_data;
}
const struct radar_qua *jesnano_get_qua_ptr(void) 
{
	return &radar_qua_data;
}


void jesnano_reset_radar_pos(void) 
{
	radar_pos_init_data.x_s = radar_pos_data.x_s;
	radar_pos_init_data.y_s= radar_pos_data.y_s;
	radar_pos_init_data.z_s = radar_pos_data.z_s;
	radar_pos_init_data.init_flag = true;
}