#include "ano_device_anoof.h"
#include "ano.h"
#include "mesc.h"
#include "data_monitor.h"
#include "event.h"

#define ANOOF_ACC 		0x01
#define ANOOF_QUA 		0x04
#define ANOOF_HEIGHT		0x34
#define ANOOF_SPEED 		0x51

static struct anoof_acc of_acc;		/* 加速度 */
static struct anoof0_spd of0_spd;	/* 速度0 */
static struct anoof1_spd of1_spd;	/* 速度1 */
static struct anoof2_spd of2_spd;	/* 速度2 */

static uint32_t anoof_alt;        	/* 高度 */
static struct anoof_qua of_qua;		/* 四元数 */


// static struct anoof_state of_state;		/* 数据状态 */
// static struct anoof_state of_last_state;	/* 上一次数据状态 */


void anoof1_spd_get(struct anoof1_spd* out)
{
	CHECKIF(out)
		*out = of1_spd;
}

const struct anoof1_spd* anoof1_spd_get_ptr(void)
{
	return &of1_spd;
}

extern uint8_t flow_flag;
void anoof_receive_anl(uint8_t* data,uint8_t len8)
{
	if(ano_check_frame(data,len8) != 0)
		return;
	if (*(data + 2) == ANOOF_ACC) {
		memcpy(&of_acc, data + 4, sizeof(of_acc));
	} else if (*(data + 2) == ANOOF_QUA) {
		for (int i = 0; i < 4; i++) {
			of_qua.quaternion_f[i] = (*((int16_t *)(data + 4 + i * 2))) * 0.0001f;
		}
	} else if (*(data + 2 ) == ANOOF_HEIGHT) {
		anoof_alt = *((uint32_t *)(data + 7));
	} else if (*(data + 2) == ANOOF_SPEED) {
		if (*(data + 4) == 0) {
			memcpy(&of0_spd, data + 5, sizeof(of0_spd));
		} else if (*(data + 4) == 1) {
			memcpy(&of1_spd, data + 5, sizeof(of1_spd));                                     
			data_monitor_feed(DATA_MONITOR_ANOOF);
			flow_flag = 1;
			

		} else if (*(data + 4) == 2) {
			memcpy(&of2_spd, data + 5, sizeof(of2_spd));
		}
	}
}

void anoof_ano_init(void)
{
	ano_register_callback(g_of_ano,anoof_receive_anl,NULL,NULL);
}

DRIVER_INIT_4(anoof_ano_init);

// void anoof_check_state(struct event* e, void *sub_user)
// {
// 	bool of1_alive = (of_state.of_update_cnt != of_last_state.of_update_cnt);
// 	bool alt_alive = (of_state.alt_update_cnt != of_last_state.alt_update_cnt);
	
// 	if( of1_alive && alt_alive ) 
// 		of_state.work_sta = true;
// 	else 
// 		of_state.work_sta = false;

// 	of_last_state.alt_update_cnt = of_state.alt_update_cnt;
// 	of_last_state.of_update_cnt = of_state.of_update_cnt;
// 	of_last_state.work_sta = of_state.work_sta;

// }

// /* 这个看门狗如果，越低就会光流速度无效的情况越明显 */  /* 或许因为光流本身传递速度就慢 */ 
// /* 之后看看可以通过这个验证kalman滤波的效果 */
// EVENT_SUBSCRIBE(EVT_TIMER_500MS,anoof_check_state,NULL,SUB_PRIO_HIGH3);


/**
 * @brief 获取ANOOF模块工作状态
 * @retval true 正常工作
 * @retval false 丢失数据
 */
// bool anoof_get_work_status(void)
// {
// 	return of_state.work_sta;
// }

uint32_t anoof_get_alt(void)
{
	return anoof_alt;
}