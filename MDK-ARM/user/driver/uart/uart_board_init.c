#include "uart_true.h"
#include "usart.h"
#include "driver_registry.h"
#include "mesc.h"
#define RING_TX_LEN 512
#define RING_RX_LEN 512
#define TX_LEN 100
#define RX_LEN 100

/* ============= 电脑串口 ============== */
static struct uart_device debug_uart;
static uint8_t com_ring_rx[RING_RX_LEN];
static uint8_t com_ring_tx[RING_TX_LEN];
static uint8_t com_tx_it[TX_LEN];
static uint8_t com_rx_it[RX_LEN];

/* ============= 匿名 IMU ============= */
static struct uart_device lx_uart;
static uint8_t lx_ring_rx[RING_RX_LEN];
static uint8_t lx_ring_tx[RING_TX_LEN];
DEFINE_DMA_BUF_STATIC(uint8_t, lx_tx_dma, TX_LEN);
DEFINE_DMA_BUF_STATIC(uint8_t, lx_rx_dma, RX_LEN);

/* ============= jesnano ============ */
static struct uart_device jesnano_uart;
static uint8_t jesnano_ring_rx[RING_RX_LEN];
static uint8_t jesnano_ring_tx[RING_TX_LEN];
DEFINE_DMA_BUF_STATIC(uint8_t, jesnano_tx_dma, TX_LEN);
DEFINE_DMA_BUF_STATIC(uint8_t, jesnano_rx_dma, RX_LEN);
/* ============= 遥控器 ============ */

static struct uart_device sbus_uart;
static uint8_t sbus_ring_rx[RING_RX_LEN];
static uint8_t sbus_rx_it[RX_LEN];

/* ============ 光流 ============ */
static struct uart_device anoof_uart;
static  uint8_t anoof_ring_rx[RING_RX_LEN];
DEFINE_DMA_BUF_STATIC(uint8_t,anoof_rx_dma,RX_LEN);

/* =========== 地面站 ============ */
static struct uart_device ground_uart;
static  uint8_t ground_ring_tx[RING_TX_LEN];
static  uint8_t ground_ring_rx[RING_RX_LEN];
DEFINE_DMA_BUF_STATIC(uint8_t,ground_tx_dma,TX_LEN);
static  uint8_t ground_rx_it[RX_LEN];

// /* ===========  ============ */
// static struct uart_device ground_uart;
// static  uint8_t ground_ring_tx[RING_TX_LEN];
// static  uint8_t ground_ring_rx[RING_RX_LEN];
// DEFINE_DMA_BUF_STATIC(uint8_t,ground_tx_dma,TX_LEN);
// static  uint8_t ground_rx_it[RX_LEN];



struct uart_base* g_uart_debug;
struct uart_base* g_uart_lx;
struct uart_base* g_uart_sbus;
struct uart_base* g_uart_anoof;
struct uart_base* g_uart_jesnano;
struct uart_base* g_uart_ground;

void uart_board_init(void)
{
    struct uart_cfg debug_cfg = {
        .uart_handle = &huart5,
        .rx_data = com_rx_it,
        .tx_data = com_tx_it,
        .rx_ring_data = com_ring_rx,
        .tx_ring_data = com_ring_tx,
        .tx_len32 = ARRAY_SIZE(com_tx_it),
        .tx_ring_len32 = ARRAY_SIZE(com_ring_tx),
        .rx_len32 = ARRAY_SIZE(com_rx_it),
        .rx_ring_len32 = ARRAY_SIZE(com_ring_rx),
    };
    uart_it_init(&debug_uart, &debug_cfg, "uart_computer");
    g_uart_debug = &debug_uart.base;

    struct uart_cfg lx_cfg = {
        .uart_handle = &huart4,
        .rx_data = lx_rx_dma,
        .tx_data = lx_tx_dma,
        .rx_ring_data = lx_ring_rx,
        .tx_ring_data = lx_ring_tx,
        .tx_len32 = ARRAY_SIZE(lx_tx_dma),
        .tx_ring_len32 = ARRAY_SIZE(lx_ring_tx),
        .rx_len32 = ARRAY_SIZE(lx_rx_dma),
        .rx_ring_len32 = ARRAY_SIZE(lx_ring_rx),
    };
    uart_dma_init(&lx_uart, &lx_cfg, "lx_uart");
    g_uart_lx = &lx_uart.base;

    struct uart_cfg sbus_cfg = {
        .uart_handle = &huart8,
        .rx_data = sbus_rx_it,
        .tx_data = NULL,
        .rx_ring_data = sbus_ring_rx,
        .tx_ring_data = NULL,
        .tx_len32 = 0,
        .tx_ring_len32 = 0,
        .rx_len32 = ARRAY_SIZE(sbus_rx_it),
        .rx_ring_len32 = ARRAY_SIZE(sbus_ring_rx),
    };

    uart_it_init(&sbus_uart, &sbus_cfg, "uart_sbus");
    g_uart_sbus = &sbus_uart.base;

    struct uart_cfg anoof_cfg = {
        .uart_handle = &huart2,
        .rx_data = anoof_rx_dma,
        .rx_ring_data = anoof_ring_rx,
        .rx_len32 = ARRAY_SIZE(anoof_rx_dma),
        .rx_ring_len32 = ARRAY_SIZE(anoof_ring_rx),
    };

    uart_dma_init(&anoof_uart, &anoof_cfg, "uart_sbus");
    g_uart_anoof = &anoof_uart.base;

    struct uart_cfg jesnano_cfg = {
        .uart_handle = &huart3,
        .rx_data = jesnano_rx_dma,
        .rx_ring_data = jesnano_ring_rx,
        .rx_len32 = ARRAY_SIZE(jesnano_rx_dma),
        .rx_ring_len32 = ARRAY_SIZE(jesnano_ring_rx),
	.tx_data = jesnano_tx_dma,
	.tx_ring_data = jesnano_ring_tx,
	.tx_len32 = ARRAY_SIZE(jesnano_tx_dma),
	.tx_ring_len32 = ARRAY_SIZE(jesnano_ring_tx),
    };

    uart_dma_init(&jesnano_uart, &jesnano_cfg, "uart_sbus");
    g_uart_jesnano = &jesnano_uart.base;

    struct uart_cfg ground_cfg = {
        .uart_handle = &huart6,
        .rx_data = ground_rx_it,
        .rx_ring_data = ground_ring_rx,
        .rx_len32 = ARRAY_SIZE(ground_rx_it),
        .rx_ring_len32 = ARRAY_SIZE(ground_ring_rx),
	.tx_data = ground_tx_dma,
	.tx_ring_data = ground_ring_tx,
	.tx_len32 = ARRAY_SIZE(ground_tx_dma),
	.tx_ring_len32 = ARRAY_SIZE(ground_ring_tx),
    };
    uart_dma_it_init(&ground_uart,&ground_cfg,"ground");
    g_uart_ground = &ground_uart.base;
    
}
DRIVER_INIT_1(uart_board_init);

void uart_receive_all_init(void)
{
    uart_receive_enable(g_uart_debug);
    uart_receive_enable(g_uart_lx);
    uart_receive_enable(g_uart_sbus);
    uart_receive_enable(g_uart_anoof);
    uart_receive_enable(g_uart_jesnano);
    uart_receive_enable(g_uart_ground);
}
DRIVER_INIT_4(uart_receive_all_init);
