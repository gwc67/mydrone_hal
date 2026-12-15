#include "menu.h"
#include "sbus.h"
#include "oled/oled_driver.h"
#include "lx_sensor.h"
#include "data_monitor.h"
#include "ano_device_anoof.h"
#include "ano_device_jesnano.h"
#include "drone_algorithm.h"
#include "fc_ctrl.h"

void sbus_draw(void)
{
	const struct rc_channel *rc_ch = sbus_get_rc_channel();
	oled_print_int(0, 16, "ROL:", rc_ch->channel[CH_1_ROL],NULL, OLED_6X8);
	oled_print_int(0, 24, "PIT:", rc_ch->channel[CH_2_PIT],NULL, OLED_6X8);
	oled_print_int(0, 32, "THR:", rc_ch->channel[CH_3_THR],NULL, OLED_6X8);
	oled_print_int(0, 40, "YAW:", rc_ch->channel[CH_4_YAW],NULL, OLED_6X8);
	oled_print_int(0, 48, "AUX1:", rc_ch->channel[CH_5_AUX1],NULL, OLED_6X8);
	oled_print_int(0, 56, "freqr:", data_monitor_get_freq(DATA_MONITOR_SBUS_RAW), NULL, OLED_6X8);

	oled_print_int(64, 16, "AUX2:", rc_ch->channel[CH_6_AUX2], NULL, OLED_6X8);
	oled_print_int(64, 24, "AUX3:", rc_ch->channel[CH_7_AUX3], NULL, OLED_6X8);
	oled_print_int(64, 32, "AUX4:", rc_ch->channel[CH_8_AUX4], NULL, OLED_6X8);
	oled_print_int(64, 40, "AUX5:", rc_ch->channel[CH_9_AUX5], NULL, OLED_6X8);
	oled_print_int(64, 48, "AUX6:", rc_ch->channel[CH_10_AUX6], NULL, OLED_6X8);
	oled_print_int(64, 56, "freq", data_monitor_get_freq(DATA_MONITOR_SBUS), NULL, OLED_6X8);

}

void lx_vel_dis_draw(void)
{
	const struct lx_dis *dis = lx_get_fused_dis_ptr();
	const struct anoof1_spd *of1_spd = anoof1_spd_get_ptr();
	const struct lx_vel *vel = lx_get_fused_vel_ptr();
	

	oled_print_int(0, 16, "lx_velx:", vel->vel_x, NULL, OLED_6X8);
	oled_print_int(0, 24, "lx_vely:", vel->vel_y, NULL, OLED_6X8);
	oled_print_int(0, 32, "lx_velz:", vel->vel_z, NULL, OLED_6X8);
	oled_print_int(0, 40, "qual:", of1_spd->of_quality, NULL, OLED_6X8);
	oled_print_int(0, 48, "sta:", of1_spd->of1_sta, NULL, OLED_6X8);

	oled_print_int(64, 16, "dis:", dis->distance_cm, NULL, OLED_6X8);
	oled_print_int(64, 24, "dir:", dis->direction, NULL, OLED_6X8);
	oled_print_int(64, 32, "angle:", dis->angle_100, NULL, OLED_6X8);
	oled_print_int(64,48, "freq:", data_monitor_get_freq(DATA_MONITOR_ANOOF), NULL, OLED_6X8);
}

void radar_draw_spd(void)
{
	const struct radar_speed *radar_spd = jesnano_get_spd_ptr();
	const struct anoof1_spd *of1_spd = anoof1_spd_get_ptr();

	oled_print_int(0,16, "spdx:", radar_spd->spd_x_s, NULL, OLED_6X8);
	oled_print_int(0,24, "spdy:", radar_spd->spd_y_s, NULL, OLED_6X8);
	oled_print_int(0,32, "spdz:", radar_spd->spd_z_s, NULL, OLED_6X8);
	oled_print_int(0,48, "freq:", data_monitor_get_freq(DATA_MONITOR_RADAR_SPEED), NULL, OLED_6X8);
	oled_print_int(0,56, "lost:", (int16_t)data_monitor_is_lost(DATA_MONITOR_RADAR_SPEED), NULL, OLED_6X8);
	
	oled_print_int(64,16, "velx:", of1_spd->of1_dx, NULL, OLED_6X8);
	oled_print_int(64,24, "vely:", of1_spd->of1_dy, NULL, OLED_6X8);
	oled_print_int(64,32, "velz:", of1_spd->of1_sta, NULL, OLED_6X8);
	oled_print_int(64,48, "freq:", data_monitor_get_freq(DATA_MONITOR_ANOOF), NULL, OLED_6X8);
	oled_print_int(64,56, "lost:", (int16_t)data_monitor_is_lost(DATA_MONITOR_ANOOF), NULL, OLED_6X8);
}

void radar_draw_pos(void)
{
	const struct radar_pos *position = jesnano_get_pos_ptr();

	oled_print_int(0,16, "x:", position->x_s, NULL, OLED_6X8);
	oled_print_int(0,24, "y:", position->y_s, NULL, OLED_6X8);
	oled_print_int(0,32, "z:", position->z_s, NULL, OLED_6X8);
	oled_print_int(0,48, "freq:", data_monitor_get_freq(DATA_MONITOR_RADAR_POS), NULL, OLED_6X8);
}

void radar_draw_qua(void)
{
	const struct radar_qua *qua = jesnano_get_qua_ptr();
	const body_vel_T *body_vel = fc_ctrl_get_body_vel();

	oled_print_int(0, 16, "q0:", qua->qw_x10000, NULL, OLED_6X8);
	oled_print_int(0, 24, "q1:", qua->qx_x10000, NULL, OLED_6X8);
	oled_print_int(0, 32, "q2:", qua->qy_x10000, NULL, OLED_6X8);
	oled_print_int(0, 40, "q3:", qua->qz_x10000, NULL, OLED_6X8);
	oled_print_float(0, 48, "v_v:", vel[0], 3, NULL, OLED_6X8);

	oled_print_float(64, 16, "w_vx:", world_vel[0], 3, NULL, OLED_6X8);
	oled_print_float(64, 24, "w_vy:", world_vel[1], 3, NULL, OLED_6X8);
	oled_print_int(64, 32, "b_vx", body_vel->body_vel_x, NULL, OLED_6X8);
	oled_print_int(64, 40, "b_vy", body_vel->body_vel_y, NULL, OLED_6X8);
	oled_print_float(64, 48, "theta:", theta_1, 3, NULL, OLED_6X8);
	oled_print_float(64, 56, "v_p:", vel[1], 3, NULL, OLED_6X8);

	
}