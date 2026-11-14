#include "lx_sensor.h"
#include "adc_drv.h"
#include "ano_device_anoof.h"
#include "ano.h"
static struct lx_vel s_lx_fused_vel;  // 融合速度
static struct lx_dis s_lx_fused_dis;  // 融合速度
static struct lx_bat s_battary;


#define LX_GEN_VEL_TX  0x33
#define LX_GEN_DIS_TX  0x34

void lx_fused_vel_get(struct lx_vel *out)
{
    *out = s_lx_fused_vel;
}
 
void lx_fused_dis_get(struct lx_dis *out)
{
    *out = s_lx_fused_dis;
}

// ####################################################################
void battery_get(struct lx_bat *out)
{
    *out = s_battary;
}

void bat_sample(void)
{
    s_battary.voltage_100 =  adc_get_volatge() * 0.1 + 0.1; //发送的电压信息需要增大100倍
    s_battary.current_100 = adc_get_curr() * 125 * 0.01149;
}

void lx_fusion_task(void)
{
	struct anoof1_spd of1_spd;
	anoof1_spd_get(&of1_spd);

	if(of1_spd.of1_sta && anoof_get_work_status()) {
		s_lx_fused_vel.vel_x = of1_spd.of1_dx;
		s_lx_fused_vel.vel_y = of1_spd.of1_dy;
		
		s_lx_fused_dis.angle_100 = 270;
		s_lx_fused_dis.direction = 0;
		s_lx_fused_dis.distance_cm = anoof_get_alt();
		
	} else {
		s_lx_fused_vel.vel_x = 0x8000;
		s_lx_fused_vel.vel_y = 0x8000;
	}
	s_lx_fused_vel.vel_z = 0x8000;

	
	ano_put_event(g_lx_ano,LX_GEN_VEL_TX);
	ano_put_event(g_lx_ano,LX_GEN_DIS_TX);
}






