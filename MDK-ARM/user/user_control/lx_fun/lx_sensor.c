#include "lx_sensor.h"
#include "adc_drv.h"
#include "ano_device_anoof.h"
#include "ano.h"
#include "ano_device_jesnano.h"
#include "mydrone_hal_simulink.h"
#include "data_monitor.h"
#include "pwm/pwm_drv.h"
#include "ano_math.h"
#include "ano_device_lx.h"


static struct lx_vel s_lx_fused_vel;  // 融合速度
static struct lx_dis s_lx_fused_dis;  // 融合速度
static struct lx_bat s_battary;
static struct rt_tar s_rt_tar; 

#define LX_GEN_VEL_TX  0x33
#define LX_GEN_DIS_TX  0x34




void bat_sample(void)
{
    s_battary.voltage_100 =  adc_get_volatge() * 0.1 + 0.1; //发送的电压信息需要增大100倍
    s_battary.current_100 = adc_get_curr() * 125 * 0.01149;
}

void lx_fusion_task(void)
{
	struct anoof1_spd of1_spd;
	anoof1_spd_get(&of1_spd);
	struct radar_speed radar_spd;
	jesnano_get_spd(&radar_spd);
	struct radar_pos radar_pos;
	jesnano_get_pos(&radar_pos);
	
	mydrone_hal_simulink_U.of1_state = of1_spd.of1_sta;
	mydrone_hal_simulink_U.of_work_status = anoof_get_work_status();

	if(of1_spd.of_quality > 250) 			//光流的质量不行的时候速度突变影响滤波
	{
		mydrone_hal_simulink_U.of1_velx = of1_spd.of1_dx;
		mydrone_hal_simulink_U.of1_vely = of1_spd.of1_dy;
	}
	
	mydrone_hal_simulink_U.vel_lost = data_monitor_is_lost(DATA_MONITOR_RADAR_SPEED);
	mydrone_hal_simulink_U.radar_velx = radar_spd.spd_x_s;
	mydrone_hal_simulink_U.radar_vely = radar_spd.spd_y_s;
	mydrone_hal_simulink_U.radar_posz = radar_pos.z_s;
	mydrone_hal_simulink_U.of_distance = anoof_get_alt();
	
	mydrone_hal_simulink_step1();			/* matlab控制逻辑 10ms */

	s_lx_fused_vel.vel_x = mydrone_hal_simulink_Y.fused_velx;
	s_lx_fused_vel.vel_y = mydrone_hal_simulink_Y.fused_vely;
	s_lx_fused_dis.distance_cm = mydrone_hal_simulink_Y.fused_distance;
	
	if(of1_spd.of1_sta && anoof_get_work_status()) {
		s_lx_fused_dis.angle_100 = 270;
		s_lx_fused_dis.direction = 0; 	/* 向下装的 */
		s_lx_fused_dis.distance_cm = anoof_get_alt();
	} else {
		s_lx_fused_dis.distance_cm = radar_pos.z_s;
	}
	
	s_lx_fused_vel.vel_z = 0x8000;
	
	
	ano_put_event(g_lx_ano,LX_GEN_VEL_TX);
	ano_put_event(g_lx_ano,LX_GEN_DIS_TX);
}


//传感器采样，本就应该是定时轮询






/* ============= pwm ==========  */

void pwm_out_put(void)
{
    static int16_t ps_pwm[4];
    struct lx_pwm pwm;
    //接受的pwm信号是被放大10倍的
    ps_pwm[0] = pwm.pwm_m1 * 0.2f;
    ps_pwm[1] = pwm.pwm_m2 * 0.2f;
    ps_pwm[2] = pwm.pwm_m3 * 0.2f;
    ps_pwm[3] = pwm.pwm_m4 * 0.2f;

    for (uint8_t i = 0; i < 4; i++)
    {
        ps_pwm[i] = LIMIT(ps_pwm[i],0,2000);
    }
    pwm_set_motor(ps_pwm);
}


/* ============= snap 函数 =========== */
void lx_get_fused_vel(struct lx_vel *out)
{
    *out = s_lx_fused_vel;
}
 
void lx_get_fused_dis(struct lx_dis *out)
{
    *out = s_lx_fused_dis;
}

// ####################################################################
void battery_get(struct lx_bat *out)
{
    *out = s_battary;
}

void rt_tar_get(struct rt_tar *out)
{
    *out = s_rt_tar;
}


