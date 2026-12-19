#include "lx_sensor.h"
#include "adc_drv.h"
#include "ano_device_anoof.h"
#include "ano.h"
#include "ano_device_jesnano.h"
#include "drone_algorithm.h"
#include "data_monitor.h"
#include "pwm/pwm_drv.h"
#include "ano_math.h"
#include "ano_device_lx.h"
#include "sbus.h"
#include "lx_state.h"
#include "driver_registry.h"
#include "fc_ctrl.h"
#include "led_blinky.h"

static struct lx_vel lx_fused_vel;  // 融合速度
static struct lx_dis s_lx_fused_dis;  // 融合速度
static struct lx_bat s_battary;


#define LX_GEN_VEL_TX  0x33
#define LX_GEN_DIS_TX  0x34
#define LX_RT_TAR_TX   0x41





void bat_sample(void)
{
    s_battary.voltage_100 =  adc_get_volatge() * 0.1 + 0.1; //发送的电压信息需要增大100倍

    if (s_battary.voltage_100 <= 1440 && s_battary.voltage_100 > 500) {
	    beep_short_2();
	    led_start_blinky_with_color(LED_COLOR_RED, 2, 100, LED_BLINK_PRIO_CRIT);
    } 
    
    s_battary.current_100 = adc_get_curr() * 125 * 0.01149;
}

void lx_fusion_task(void)
{

	const struct radar_pos *radar_pos = jesnano_get_pos_ptr();	
	const struct anoof1_spd *of1_spd = anoof1_spd_get_ptr();
	
	// my_kf_filiter(&lx_fused_vel.vel_x, &lx_fused_vel.vel_y);
	my_dkf_filiter(&lx_fused_vel.vel_x, &lx_fused_vel.vel_y);
	
	/* 传感器的融合高度（其实并没有融合） */
	if(of1_spd->of1_sta && anoof_get_work_status()) {
		s_lx_fused_dis.angle_100 = 270;
		s_lx_fused_dis.direction = 0; 	/* 向下装的 */
		s_lx_fused_dis.distance_cm = anoof_get_alt();
	} else {
		s_lx_fused_dis.distance_cm = radar_pos->z_s;
	}
	
	lx_fused_vel.vel_z = 0x8000;
	
	
	ano_put_event(g_lx_ano,LX_GEN_VEL_TX);
	ano_put_event(g_lx_ano,LX_GEN_DIS_TX);
}

//传感器采样，本就应该是定时轮询
/* ============= pwm ==========  */

void pwm_out_put(void)
{
	static int16_t ps_pwm[4];
	const struct lx_pwm *pwm = lx_get_pwm();
	
	//接受的pwm信号是被放大10倍的
	ps_pwm[0] = pwm->pwm_m1 * 0.2f;
	ps_pwm[1] = pwm->pwm_m2 * 0.2f;
	ps_pwm[2] = pwm->pwm_m3 * 0.2f;
	ps_pwm[3] = pwm->pwm_m4 * 0.2f;

	for (uint8_t i = 0; i < 4; i++)
	{
		ps_pwm[i] = LIMIT(ps_pwm[i],0,2000);
	}
	pwm_set_motor(ps_pwm);
}









/* ============= snap 函数 =========== */
void lx_get_fused_vel(struct lx_vel *out)
{
    	*out = lx_fused_vel;
}

const struct lx_vel *lx_get_fused_vel_ptr(void)
{
    	return &lx_fused_vel;
}
 
void lx_get_fused_dis(struct lx_dis *out)
{
    	*out = s_lx_fused_dis;
}

const struct lx_dis *lx_get_fused_dis_ptr(void)
{
    	return &s_lx_fused_dis;
}

void battery_get(struct lx_bat *out)
{
    	*out = s_battary;
}




