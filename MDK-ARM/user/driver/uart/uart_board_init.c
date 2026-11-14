#include "uart_true.h"
#include "usart.h"
#include "driver_registry.h"
#include "mesc.h"
#define RING_TX_LEN 512
#define RING_RX_LEN 512
#define TX_LEN 100
#define RX_LEN 100

/* ============= 电脑串口 ============== */
static struct uart_device s_uart_debug;
static uint8_t s_com_ring_rx[RING_RX_LEN];
static uint8_t s_com_ring_tx[RING_TX_LEN];
static uint8_t s_com_tx[TX_LEN];
static uint8_t s_com_rx[RX_LEN];

/* ============= 匿名 IMU ============= */
static struct uart_device s_uart_lx;
static uint8_t s_lx_ring_rx[RING_RX_LEN];
static uint8_t s_lx_ring_tx[RING_TX_LEN];
DEFINE_DMA_BUF_STATIC(uint8_t, s_lx_tx, TX_LEN);
DEFINE_DMA_BUF_STATIC(uint8_t, s_lx_rx, RX_LEN);

/* ============= 遥控器 ============ */

static struct uart_device s_uart_sbus;
static uint8_t s_sbus_ring_rx[RING_RX_LEN];
static uint8_t s_sbus_rx[RX_LEN];

/* ============ 光流 ============ */
static struct uart_device s_uart_anoof;
static  uint8_t s_anoof_ring_rx[RING_RX_LEN];
DEFINE_DMA_BUF_STATIC(uint8_t,s_anoof_rx,RX_LEN);


struct uart_base_t* g_uart_debug;
struct uart_base_t* g_uart_lx;
struct uart_base_t* g_uart_sbus;
struct uart_base_t* g_uart_anoof;

void uart_board_init(void)
{
    struct uart_cfg_t debug_cfg = {
        .uart_handle = &huart1,
        .rx_data = s_com_rx,
        .tx_data = s_com_tx,
        .rx_ring_data = s_com_ring_rx,
        .tx_ring_data = s_com_ring_tx,
        .tx_len32 = ARRAY_SIZE(s_com_tx),
        .tx_ring_len32 = ARRAY_SIZE(s_com_ring_tx),
        .rx_len32 = ARRAY_SIZE(s_com_rx),
        .rx_ring_len32 = ARRAY_SIZE(s_com_ring_rx),
    };
    uart_it_init(&s_uart_debug, &debug_cfg, "uart_computer");
    g_uart_debug = &s_uart_debug.base;

    struct uart_cfg_t lx_cfg = {
        .uart_handle = &huart4,
        .rx_data = s_lx_rx,
        .tx_data = s_lx_tx,
        .rx_ring_data = s_lx_ring_rx,
        .tx_ring_data = s_lx_ring_tx,
        .tx_len32 = ARRAY_SIZE(s_lx_tx),
        .tx_ring_len32 = ARRAY_SIZE(s_lx_ring_tx),
        .rx_len32 = ARRAY_SIZE(s_lx_rx),
        .rx_ring_len32 = ARRAY_SIZE(s_lx_ring_rx),
    };
    uart_dma_init(&s_uart_lx, &lx_cfg, "uart_lx");
    g_uart_lx = &s_uart_lx.base;

    struct uart_cfg_t sbus_cfg = {
        .uart_handle = &huart8,
        .rx_data = s_sbus_rx,
        .tx_data = NULL,
        .rx_ring_data = s_sbus_ring_rx,
        .tx_ring_data = NULL,
        .tx_len32 = 0,
        .tx_ring_len32 = 0,
        .rx_len32 = ARRAY_SIZE(s_sbus_rx),
        .rx_ring_len32 = ARRAY_SIZE(s_sbus_ring_rx),
    };

    uart_it_init(&s_uart_sbus, &sbus_cfg, "uart_sbus");
    g_uart_sbus = &s_uart_sbus.base;

    struct uart_cfg_t anoof_cfg = {
        .uart_handle = &huart2,
        .rx_data = s_anoof_rx,
        .rx_ring_data = s_anoof_ring_rx,
        .rx_len32 = ARRAY_SIZE(s_anoof_rx),
        .rx_ring_len32 = ARRAY_SIZE(s_anoof_ring_rx),
    };

    uart_dma_init(&s_uart_anoof, &anoof_cfg, "uart_sbus");
    g_uart_anoof = &s_uart_anoof.base;
    
    
}
DRIVER_INIT_1(uart_board_init);

void uart_receive_all_init(void)
{
    uart_receive_enable(g_uart_debug);
    uart_receive_enable(g_uart_lx);
    uart_receive_enable(g_uart_sbus);
    uart_receive_enable(g_uart_anoof);
}
DRIVER_INIT_4(uart_receive_all_init);
