#include "ano_device_anoof.h"
#include "ano.h"
#include "mesc.h"
#include "data_monitor.h"
#include "event.h"
#include "fc_ctrl.h"

#define ANOOF_ACC 		0x01
#define ANOOF_QUA 		0x04
#define ANOOF_HEIGHT		0x34
#define ANOOF_SPEED 		0x51

static struct anoof_acc of_acc;		/* 加速度 */
static struct anoof0_spd of0_spd;	/* 速度0 */
static struct anoof1_spd of1_spd;	/* 速度1 */
static struct anoof2_spd of2_spd;	/* 速度2 */
static uint32_t anoof_alt;        	/* 高度 */

const struct anoof1_spd* anoof1_spd_get(void)
{
	return &of1_spd;
}

void anoof_receive_anl(uint8_t* data,uint8_t len8)
{
	if(ano_check_frame(data,len8) != 0)
		return;
	if (*(data + 2) == ANOOF_ACC) {
		memcpy(&of_acc, data + 4, sizeof(of_acc));
	} else if (*(data + 2 ) == ANOOF_HEIGHT) {
		anoof_alt = *((uint32_t *)(data + 7));
	} else if (*(data + 2) == ANOOF_SPEED) {
		if (*(data + 4) == 0) {
			memcpy(&of0_spd, data + 5, sizeof(of0_spd));
		} else if (*(data + 4) == 1) {
			memcpy(&of1_spd, data + 5, sizeof(of1_spd));                                     
			data_monitor_feed(DATA_MONITOR_ANOOF);
			dkf_update_anoof_spd();
			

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


uint32_t anoof_get_alt(void)
{
	return anoof_alt;
}