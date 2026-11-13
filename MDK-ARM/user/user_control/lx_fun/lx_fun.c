#include "lx_fun.h"
#include "adc_drv.h"
#include "pwm/pwm_drv.h"
#include "ano_math.h"
#include "ano_device_lx.h"
//传感器采样，本就应该是定时轮询


static struct rt_tar s_rt_tar; 

void rt_tar_get(struct rt_tar *out)
{
    *out = s_rt_tar;
}




// ####################################################################

void pwm_out_put(void)
{
    static int16_t ps_pwm[4];
    struct lx_pwm_t pwm;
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


