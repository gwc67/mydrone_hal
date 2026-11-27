#include "sbus.h"
#include "driver_registry.h"
#include "uarts.h"
#include "event\event.h"
#include "mesc.h"
#include "data_monitor.h"
#include "mesc.h"

#define SBUS_FRAME_LEN 25
#define SBUS_RAW_CH_NUM    16

struct rc_input_raw
{
	int16_t sbus_raw_ch[16];    //原始通道信号
	struct rc_channel rc_ch;          //经过解析后的数据信号
	uint16_t signal_free;    //1s 内的信号频率
	bool sbus_flag;
	bool no_signal;      //1： 没信号， 0 ：有信号
	bool fail_safe;       
};

struct sbus_state {
	enum sbus_switch_pos ch;
	struct edge_detector edge;
};


static struct rc_input_raw input_raw;

static struct sbus_state sbus_state_data[SBUS_CH_NUM];
static sbus_channel_callback_t sbus_state_callback;

/* =======================================  遥控器 原始数据解析的逻辑 ============================================= */

static inline int16_t sbus_channel(const uint8_t *data,uint8_t channel)
{
    uint16_t bit_pos = channel * 11; 
    uint8_t byte = bit_pos / 8; //第几个字节前面
    uint8_t bit   = bit_pos % 8; //该字节的第几bit;
    uint32_t val  = data[byte] | (data[byte + 1] << 8) | (data[byte + 2] << 16);  //合并3个相邻byte
    return  (int16_t)((val >> bit) & 0x7FF);                                      //先偏移bit 再取第11位 0x7FF即11位 
}

static void sbus_frame_decode(const uint8_t *frame)
{
    	for (int i = 0; i < SBUS_RAW_CH_NUM; i++)
    	{
        	input_raw.sbus_raw_ch[i] = sbus_channel(frame + 1,i); // +1?
    	}
    	input_raw.sbus_flag = frame[23];
    	if (!(input_raw.sbus_flag & 0x08)) // 不是失控态 每解析一次 说明解析计数加1
        	input_raw.signal_free ++;
}


int sbus_analyze(uint8_t* data,uint32_t len,void* user_data)
{
    static uint8_t s_sbus_frame[SBUS_FRAME_LEN];
    static uint8_t s_frame_cnt;
    
    for (int i = 0; i < len; i ++) {
        if (s_frame_cnt == 0 && data[i] != 0x0F)
            	continue;
        s_sbus_frame[s_frame_cnt++] = data[i];
        if (s_frame_cnt == SBUS_FRAME_LEN) {
            s_frame_cnt = 0;
            if (s_sbus_frame[24] == 0x00)
                sbus_frame_decode(s_sbus_frame);
        }
    }
    return 0;
}


void subs_init(void)
{
    	uart_callback_set(g_uart_sbus,sbus_analyze, NULL);
    	input_raw.fail_safe = true;// no_signal：是飞控自己统计出来的（1 秒内成功帧数 ≤ 5），属于“软件层面的失联判断”。
    	input_raw.no_signal = true;// fail_safe：是接收机硬件层面告知飞控的（通过 SBUS 帧内的标志位），属于“硬件层面的失控通知”。
    
}
DRIVER_INIT_3(subs_init);

//1s执行一次的函数
/* 检测信号是否失去 遥控器是否断连 */
static void sbus_signal_check(struct event* e, void *sub_user)
{
	if (input_raw.signal_free <= 5)
		input_raw.no_signal = true;                       
	else
		input_raw.no_signal = false;                       
	input_raw.signal_free = 0;                                
}
EVENT_SUBSCRIBE(EVT_TIMER_1000MS,sbus_signal_check,NULL,SUB_PRIO_HIGH);


void sbus_sample(void)
{
	
	if (input_raw.no_signal == true) {
		input_raw.fail_safe = true; /* 不安全 */
		for (uint8_t i = 0; i < ARRAY_SIZE(input_raw.rc_ch.channel); i++)
		{
			input_raw.rc_ch.channel[i] = 0;
		}
		
	} else {
		for(uint8_t i = 0; i < ARRAY_SIZE(input_raw.rc_ch.channel); i++)
		{
			input_raw.rc_ch.channel[i] = 0.644f * (input_raw.sbus_raw_ch[i] - 1024) + 1500;  /* 248 -- 1024 -- 1800 转换到1000 - 2000 */
		}
		if ((input_raw.rc_ch.channel[CH_5_AUX1] > 1200 && input_raw.rc_ch.channel[CH_5_AUX1] < 1400) || 
			(input_raw.rc_ch.channel[CH_5_AUX1] > 1600  && input_raw.rc_ch.channel[CH_5_AUX1] < 1800))
			input_raw.fail_safe = true;
		else 
			input_raw.fail_safe = false;
			
		data_monitor_feed(DATA_MONITOR_SBUS);
	}
}

void sbus_get_channel(struct rc_channel *out)
{
	CHECKIF(out)
    		*out = input_raw.rc_ch;
}


/* =====================================  操作摇杆的动作识别 ============================== */

enum rc_state sbus_get_state(void)
{
	struct rc_channel *tmp = &input_raw.rc_ch;
	if(tmp->channel[CH_1_ROL] > 1900 && tmp->channel[CH_2_PIT] < 1100 && tmp->channel[CH_3_THR] < 1100 && tmp->channel[CH_4_YAW] < 1100)
		return RC_STATE_TOE_OUT;
	else if (tmp->channel[CH_4_YAW] > 1900 && tmp->channel[CH_2_PIT] < 1100 && tmp->channel[CH_3_THR] < 1100 && tmp->channel[CH_1_ROL] < 1100)
		return RC_STATE_TOE_IN;
	else if (tmp->channel[CH_4_YAW] < 1100 && tmp->channel[CH_2_PIT] < 1100 && tmp->channel[CH_3_THR] < 1100 && tmp->channel[CH_1_ROL] < 1100)
		return RC_STATE_LD_LD;
	else if (tmp->channel[CH_4_YAW] > 1900 && tmp->channel[CH_2_PIT] < 1100 && tmp->channel[CH_3_THR] < 1100 && tmp->channel[CH_1_ROL] > 1900)
		return RC_STATE_RD_RD;	
	else 
		return RC_STATE_IDLE;
}

bool sbus_get_fail_safe(void)
{
	return input_raw.fail_safe;
}





/* ====================================    遥控器 按键边沿检测的逻辑 ====================================== */

/* 只有2档的状态解析 */
static inline enum sbus_switch_pos parse_2pos_switch(int16_t channel)
{
	return channel < 1500 ? SBUS_SW_POS_HIGH : SBUS_SW_POS_LOW;
}

/* 只有2档的状态解析 */

static inline enum sbus_switch_pos parse_3pos_switch(int16_t channel)
{
	return (channel < 1200) ? SBUS_SW_POS_HIGH : 
       (channel > 1800) ? SBUS_SW_POS_LOW : SBUS_SW_POS_MID;
}


/* 摇杆上下拨动时 触发边沿所执行的任务 */
void fc_state_switch_task(void) {

	if (input_raw.no_signal)
		return;

	struct rc_channel *rc_ch = &input_raw.rc_ch;
		
	sbus_state_data[SBUS_CH_SWA].ch = parse_3pos_switch(rc_ch->channel[CH_6_AUX2]);
	sbus_state_data[SBUS_CH_SWB].ch = parse_2pos_switch(rc_ch->channel[CH_7_AUX3]);
	sbus_state_data[SBUS_CH_SWC].ch = parse_3pos_switch(rc_ch->channel[CH_5_AUX1]);
	sbus_state_data[SBUS_CH_SWD].ch = parse_2pos_switch(rc_ch->channel[CH_10_AUX6]);
	sbus_state_data[SBUS_CH_VRA].ch = parse_3pos_switch(rc_ch->channel[CH_9_AUX5]);
	sbus_state_data[SBUS_CH_VRB].ch = parse_3pos_switch(rc_ch->channel[CH_8_AUX4]);

	for(int i = 0; i < SBUS_CH_NUM; i++) {
		edge_update(&sbus_state_data[i].edge, (uint8_t)sbus_state_data[i].ch);
		if(edge_has_changed(&sbus_state_data[i].edge)) {
			CHECKIF(sbus_state_callback)
				sbus_state_callback((enum sbus_channel_id)i, sbus_state_data[i].ch);
		}		
	}
	
}

void sbus_state_register_cb(sbus_channel_callback_t cb)
{
	sbus_state_callback = cb;
}




