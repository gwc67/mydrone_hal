#include "ano_base.h"
#include "ano_true.h"
#include "uarts.h"
#include "driver_registry.h"
//*************************************************************************************************** */
//可不可以通过注册回调的方式是上层调用给底层，而不是在board_init中进行包含其他的上层的函数呢？
// *******************************************************************************************************

static struct ano_device_t s_com;
static uint8_t s_com_rxbuffer[FRAME_MAX_LENGTH];
static struct ano_frame_t s_com_frame;
struct ano_base_t* g_com_ano;

static struct ano_device_t s_ano_lx;
static uint8_t s_lx_rxbuffer[FRAME_MAX_LENGTH];
static struct ano_frame_t s_lx_frame;
struct ano_base_t* g_lx_ano;

void ano_board_init(void)
{
    int result = 0;

    result = ano_device_init(&s_com, &s_com_frame, s_com_rxbuffer,g_uart_com,"computer");
    if (result != 0) {
        return;
    } 
    g_com_ano = &s_com.base;

    result = ano_device_init(&s_ano_lx, &s_lx_frame, s_lx_rxbuffer,g_uart_lx,"lx");
    if (result != 0) {
        return;
    } 
    g_lx_ano = &s_ano_lx.base;


}

DRIVER_INIT_2(ano_board_init);