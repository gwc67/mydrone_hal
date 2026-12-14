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
#include "sbus.h"
#include "lx_state.h"


static struct lx_vel s_lx_fused_vel;  // 融合速度
static struct lx_dis s_lx_fused_dis;  // 融合速度
static struct lx_bat s_battary;
static struct rt_tar s_rt_tar; 

#define LX_GEN_VEL_TX  0x33
#define LX_GEN_DIS_TX  0x34
#define LX_RT_TAR_TX   0x41


#define MAX_ANGLE 3500	//最大打杆时角度， 单位 0.01度
#define MAX_YAW_DPS 200 //最大打杆时YAW角速度，单位度每秒
//
#define MAX_VELOCITY 500  //最大打杆时水平速度，单位厘米每秒
#define MAX_VER_VEL_P 300 //最大打杆时垂直正速度，单位厘米每秒
#define MAX_VER_VEL_N 200 //最大打杆时垂直负速度，单位厘米每秒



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
	

	/* 传感器的融合高度（其实并没有融合） */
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
	struct lx_pwm pwm = {0};

	lx_get_pwm(&pwm);
	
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




void rt_tar_task(void)
{

	bool rc_fail_safe = sbus_get_fail_safe();

	if (rc_fail_safe == false) {
		struct rc_channel rc_ch = {0};
		sbus_get_channel(&rc_ch);
		
		float tmp_ch_dz[4];
		tmp_ch_dz[CH_1_ROL] = my_deadzone((rc_ch.channel[CH_1_ROL] - 1500), 0, 40);
		tmp_ch_dz[CH_2_PIT] = my_deadzone((rc_ch.channel[CH_2_PIT] - 1500), 0, 40);
		tmp_ch_dz[CH_3_THR] = my_deadzone((rc_ch.channel[CH_3_THR] - 1500), 0, 80);
		tmp_ch_dz[CH_4_YAW] = my_deadzone((rc_ch.channel[CH_4_YAW] - 1500), 0, 80);
		//准备上锁时，ROL,PIT,YAW无效
		if (lx_state_get_pre_locking())	{
			tmp_ch_dz[CH_1_ROL] = 0;
			tmp_ch_dz[CH_2_PIT] = 0;
			tmp_ch_dz[CH_4_YAW] = 0;
		}
		//摇杆转换姿态量、油门量
		//注意0.00217f和0.00238f是为了对应的补偿死区减小的部分，原本为0.002f，±500转换到±1。
		//注意正负号需要满足ANO坐标系定义，一般情况姿态角表示方向（包括上位机）和遥控摇杆反向都与飞控使用的ANO坐标系不同。
		s_rt_tar.rol = tmp_ch_dz[CH_1_ROL] * 0.00217f * MAX_ANGLE;
		s_rt_tar.pit = -tmp_ch_dz[CH_2_PIT] * 0.00217f * MAX_ANGLE;		//因为摇杆俯仰方向和定义的俯仰方向相反，所以取负
		s_rt_tar.thr = (rc_ch.channel[CH_3_THR] - 1000);		//0.1%
		//#####(实时控制帧，自主开发闭环控制，在这里赋值即可)##############

		s_rt_tar.vel_x = mydrone_hal_simulink_Y.body_vel[0];
		s_rt_tar.vel_y = mydrone_hal_simulink_Y.body_vel[1];
		s_rt_tar.vel_z = mydrone_hal_simulink_Y.body_vel[2];
		s_rt_tar.yaw_dps = mydrone_hal_simulink_Y.body_vel[3];
		
		
		ano_put_event(g_lx_ano, LX_RT_TAR_TX);

	}
	
	
	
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

void battery_get(struct lx_bat *out)
{
    	*out = s_battary;
}

void rt_tar_get(struct rt_tar *out)
{
    	*out = s_rt_tar;
}

void lx_set_rt_tar(struct rt_tar *tar)
{
	s_rt_tar = *tar;
}


