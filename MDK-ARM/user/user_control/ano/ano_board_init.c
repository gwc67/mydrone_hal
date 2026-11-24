#include "ano_true.h"
#include "uarts.h"
#include "driver_registry.h"
#include "ano.h"
#include "mesc.h"
//*************************************************************************************************** */
//可不可以通过注册回调的方式是上层调用给底层，而不是在board_init中进行包含其他的上层的函数呢？
// *******************************************************************************************************

static struct ano_device s_com;
static uint8_t frame_buf_com[FRAME_BUF_MAX];
static struct ano_frame s_com_frame;
struct ano_base* g_com_ano;

/* ============ 匿名 IMU 解析 ======== */
static struct ano_device s_ano_lx;
static uint8_t frame_buf_lx[FRAME_BUF_MAX];
static struct ano_frame s_lx_frame;
struct ano_base* g_lx_ano;

/* ============ 匿名 光流 ==========  */
static struct ano_device s_ano_of;
static uint8_t frame_buf_of[FRAME_BUF_MAX];        
struct ano_base *g_of_ano;         

/* ============ 雷达 =========== */
static struct ano_device ano_jesnano;
static struct ano_frame jesnano_frame;
static uint8_t frame_buf_jesnano[FRAME_BUF_MAX];        
struct ano_base *g_jesnano_ano;         

/* ============ 地面站 ========= */
static struct ano_device ano_ground;
static struct ano_frame ground_frame;
static uint8_t frame_buf_ground[FRAME_BUF_MAX];        
struct ano_base *g_ground_ano;      

void ano_board_init(void)
{
	int result = 0;

	result = ano_device_init(&s_com, &s_com_frame, frame_buf_com,ARRAY_SIZE(frame_buf_com),g_uart_debug,"computer");
	if (result != 0) 
		return;
	g_com_ano = &s_com.base;

	result = ano_device_init(&s_ano_lx, &s_lx_frame, frame_buf_lx,ARRAY_SIZE(frame_buf_lx),g_uart_lx,"lx");
	if (result != 0)
		return;
	g_lx_ano = &s_ano_lx.base;

	result = ano_device_init(&s_ano_of,NULL, frame_buf_of,ARRAY_SIZE(frame_buf_of),g_uart_anoof,"anoof");
	if (result != 0) 
		return;
	g_of_ano = &s_ano_of.base;

	result = ano_device_init(&ano_jesnano,&jesnano_frame, frame_buf_jesnano,ARRAY_SIZE(frame_buf_jesnano),g_uart_jesnano,"jesnano");
	if (result != 0) 
		return;
	g_jesnano_ano = &ano_jesnano.base;

	result = ano_device_init(&ano_ground,&ground_frame, frame_buf_ground,ARRAY_SIZE(frame_buf_ground),g_uart_ground,"ground");
	if (result != 0) 
		return;
	g_ground_ano = &ano_ground.base;

}

DRIVER_INIT_2(ano_board_init);