#include "ano_device_jesnano.h"
#include "ano.h"

#define RADAR_ACTUAL_POS_RX 		0x01
#define RADAR_ACTUAL_SPEED_RX 		0x02
#define CAM_ERROR_RX			0x03
#define RADAR_QUA_RX			0x06
#define CAM_STATE_CENTER_RX		0x07

#define DELIVRY_TYPE_RX			0x31
#define IS_ARRIVE_TX			0x33		//CID 0xE0的


// void jesnaon_init(void)
// {
//     vano_sendID_set(pstAnobase_Jesnano, 0x00,0);
//     vano_sendID_set(pstAnobase_Jesnano, 0xe0, 0);
//     vano_sendID_set(pstAnobase_Jesnano, 0xe1, 0);
//     vano_sendID_set(pstAnobase_Jesnano, 0xe2, 0);
// }

