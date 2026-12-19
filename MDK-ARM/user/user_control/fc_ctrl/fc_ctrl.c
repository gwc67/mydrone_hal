#include "pos_pid.h"
#include "fc_ctrl.h"
#include "ano_device_jesnano.h"
#include "point.h"
#include "kf_filiter.h"
#include "driver_registry.h"
#include "ano_device_anoof.h"
#include "ano_device_lx.h"
#include "data_monitor.h"
#include "drone_algorithm.h"

#define QUATER_SACLE 0.0001f

static body_vel_T body_vel;

enum {
	PID_WORK = 0,
	PID_RESET,
};

void fly_line_pid(struct point *target, stable_T *pos_stable) {
	const struct radar_pos *pos = jesnano_get_pos_ptr();
	const struct radar_qua *qua = jesnano_get_qua_ptr();
	radar_sensor_T radar_sensor = {
		.radar_posx = pos->x_s,
		.radar_posy = pos->y_s,
		.radar_posz = pos->z_s,
		.qw = qua->qw_x10000 * QUATER_SACLE,
		.qx = qua->qx_x10000 * QUATER_SACLE,
		.qy = qua->qy_x10000 * QUATER_SACLE,
		.qz = qua->qz_x10000 * QUATER_SACLE,
	};

	
	target_point_T point = {
		.target_x = target->x,
		.target_y = target->y,
		.target_yaw = target->yaw,
		.target_z = target->z,
	};

	pos_pid(&radar_sensor, &point, PID_WORK,pos_stable, &body_vel, &drone_algorithm_ConstB.POS_PID, &drone_algorithm_DW.POS_PID, &drone_algorithm_PrevZCX);
}

const body_vel_T * fc_ctrl_get_body_vel(void) 
{
	return &body_vel;
}

void fc_ctrl_set_body_velz(int16_t velz)
{
	body_vel.body_vel_z = velz;
}

void fc_ctrl_reset_body_vel(void)
{
	radar_sensor_T radar_sensor = {0};
	stable_T pos_stable = {0};
	target_point_T point = {0};
	
	pos_pid(&radar_sensor, &point, PID_RESET,&pos_stable, &body_vel, &drone_algorithm_ConstB.POS_PID, &drone_algorithm_DW.POS_PID, &drone_algorithm_PrevZCX);
	memset(&body_vel, 0, sizeof(body_vel_T));

}

static int16_t fused_vel[2];
static of_sensor of_senor_data;

void my_kf_filiter(int16_t *fused_vel_x, int16_t *fused_vel_y)
{
	const struct radar_speed *radar_spd = jesnano_get_spd_ptr();
	const struct anoof1_spd *of1_spd = anoof1_spd_get_ptr();

	radar_vel_T radar_vel = {
		.radar_vel_x = radar_spd->spd_x_s,
		.radar_vel_y = radar_spd->spd_y_s,
		.radar_vel_z = radar_spd->spd_z_s,
		.vel_lost = data_monitor_is_lost(DATA_MONITOR_RADAR_SPEED),
	};
	
	of_senor_data.of1_velx = of1_spd->of1_dx;
	of_senor_data.of1_vely = of1_spd->of1_dy;
	of_senor_data.of1_state = of1_spd->of1_sta;
	of_senor_data.of_work_status = anoof_get_work_status();
	of_senor_data.of_distance = anoof_get_alt();
	
	if(of1_spd->of_quality > 250) {
		of_senor_data.of1_velx = of1_spd->of1_dx;
		of_senor_data.of1_vely = of1_spd->of1_dy;
	}

	vel_fusion_task(&of_senor_data, &radar_vel, fused_vel,
                  &drone_algorithm_B.kf_filiter, &drone_algorithm_DW.kf_filiter);
	
	*fused_vel_x = fused_vel[0];
	*fused_vel_y = fused_vel[1];
}


uint8_t radar_flag;
uint8_t flow_flag;

void my_dkf_filiter(int16_t *vel_x, int16_t *vel_y)
{

	const struct lx_acc *lx_acc_data = lx_get_acc();
	const struct radar_speed *radar_spd = jesnano_get_spd_ptr();
	const struct anoof1_spd *of1_spd = anoof1_spd_get_ptr();

	real32_T imu_acc[3] = {
		[0] = lx_acc_data->acc_x,
		[1] = lx_acc_data->acc_y,
		[2] = lx_acc_data->acc_z,
	};
	
	int16_T radar_vel[2] = {
		[0] = radar_spd->spd_x_s,
		[1] = radar_spd->spd_y_s,
	};

	int16_T flow_vel[2] = {
		[0] = of1_spd->of1_dx,
		[1] = of1_spd->of1_dy,
	};
	
	dkf_filiter(imu_acc, flow_vel, radar_vel, flow_flag, radar_flag, vel_x, vel_y, &drone_algorithm_DW.sf_MATLABFunction);

	flow_flag = 0;
}


void my_control_init(void)
{
	drone_algorithm_initialize();
}

DRIVER_INIT_1(my_control_init);