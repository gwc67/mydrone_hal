#include "sbus.h"
#include "driver_registry.h"
#include "uarts.h"
#include "event\event.h"
#include "mesc.h"
#include "freq_detector.h"


#define SBUS_FRAME_LEN 25
#define SBUS_CH_NUM    16

struct rc_input_raw
{
	int16_t sbus_raw_ch[16];    //原始通道信号
	struct rc_channel rc_ch;          //经过解析后的数据信号
	uint16_t signal_free;    //1s 内的信号频率
	bool sbus_flag;
	bool no_signal;      //1： 没信号， 0 ：有信号
	bool fail_safe;       
};

static struct rc_input_raw input_raw;

static inline int16_t sbus_channel(const uint8_t *data,uint8_t channel)
{
    uint16_t bit_pos = channel * 11; 
    uint8_t byte = bit_pos / 8; //第几个字节前面
    uint8_t bit   = bit_pos % 8; //该字节的第几bit;
    uint32_t val  = data[byte] | (data[byte + 1] << 8) | (data[byte + 2] << 16);  //合并3个相邻byte
    return  (int16_t)((val >> bit) & 0x7FF);                                      //先偏移bit 再取第11位 0x7FF即11位 
}

// 不过说实话，这种写法并不是 SBUS 协议的标准做法，更像是匿名为了兼容自家不同版本接收机而做的“土办法”。标准 Futaba SBUS 就是固定 0x00 帧尾，不需要 frame_cnt。

static void sbus_frame_decode(const uint8_t *frame)
{
    	for (int i = 0; i < SBUS_CH_NUM; i++)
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
			
		freq_detector_count(DATA_STREAM_SBUS);
	}
}

void sbus_ch_get(struct rc_channel *out)
{
    *out = input_raw.rc_ch;
}

