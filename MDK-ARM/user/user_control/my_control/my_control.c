#include "pos_pid.h"
#include "my_control.h"
#include "ano_device_jesnano.h"
#include "point.h"

#define QUATER_SACLE 0.0001f

// pos_pid(mydrone_hal_simulink_U.radar_posz, mydrone_hal_simulink_U.qw,
//             mydrone_hal_simulink_U.qx, mydrone_hal_simulink_U.qy,
//             mydrone_hal_simulink_U.qz, mydrone_hal_simulink_U.radar_posx,
//             mydrone_hal_simulink_U.radar_posy, mydrone_hal_simulink_U.target_z,
//             mydrone_hal_simulink_U.target_x, mydrone_hal_simulink_U.target_y,
//             mydrone_hal_simulink_U.target_yaw, &mydrone_hal_simulink_B.Merge[0],
//             &mydrone_hal_simulink_B.Merge[2], &mydrone_hal_simulink_B.Merge[3],
//             &mydrone_hal_simulink_B.center_stable,
//             &mydrone_hal_simulink_B.alt_stable,
//             &mydrone_hal_simulink_B.yaw_stable, &mydrone_hal_simulink_DW.POS_PID)

void my_pos_pid(struct point *target, struct pos_stable *stable) {
	struct radar_pos pos;
	jesnano_get_pos(&pos);
	struct radar_qua qua;
	jesnano_get_qua(&qua); 
	pos_pid(pos.z_s, qua.qw_x10000 * QUATER_SACLE,
		qua.qw_x10000 * QUATER_SACLE, qua.qy_x10000 * QUATER_SACLE,
		qua.qz_x10000 * QUATER_SACLE, pos.x_s, 
		pos.)
}


