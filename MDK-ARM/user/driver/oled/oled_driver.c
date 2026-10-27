#include "oled_driver.h"
#include "ring_buffer.h"
#include "FreeRTOS.h"
#include "task.h"
#include "mesc.h"

#define OLED_RING_BUF_SIZE 1200

static uint8_t s_oled_ring_mem[OLED_RING_BUF_SIZE];
static struct ring_buf s_oled_buf;
static volatile bool s_tx_idle;




static void oled_start_next_tx(void)
{
	uint8_t hdr[2]; //包头
	size_t got = ring_buf_get(&s_oled_buf,hdr,sizeof(hdr));

	if (got != sizeof(hdr))
	{
		
	}
	
}


int oled_enqueue_packet(uint8_t ctrl,const uint8_t *data,uint16_t len16)
{
	taskENTER_CRITICAL();		//enter

	uint8_t hdr[2] = {ctrl,(uint8_t)len16};

	size_t ret = ring_buf_put(&s_oled_buf,hdr,sizeof(hdr));

	if (ret != sizeof(hdr)){
		taskEXIT_CRITICAL();	//exit
		return -ENOMEM;
	}

	ret = ring_buf_put(&s_oled_buf,data,len16);

	taskEXIT_CRITICAL();

	if (ret != len16){
		return -ENOMEM;
	}

	if (s_tx_idle){
		// 
	}

	return 0;
}



