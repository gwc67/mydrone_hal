#include "lx_sensor.h"
#include "adc_drv.h"

static struct lx_vel s_lx_vel_fusion;  // 融合速度
static struct lx_dis s_lx_dis_fusion;  // 融合速度
static struct lx_bat s_battary;

void vel_fusion_copy(struct lx_vel *out)
{
    *out = s_lx_vel_fusion;
}
 
void dis_fusion_copy(struct lx_dis *out)
{
    *out = s_lx_dis_fusion;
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





