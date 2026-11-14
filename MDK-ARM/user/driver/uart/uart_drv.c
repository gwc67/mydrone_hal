#include "uarts.h"
#include "main.h"
#include "stdio.h"
#include "mesc.h"
#include "uart_drv.h"
#include "stdarg.h"
void _sys_exit(int x)
{
    x = x;
}
 
struct __FILE
{
    int handle;
};
 
FILE __stdout;
 
int fputc(int ch, FILE *stream)
{
    while((USART1->ISR & 0X40) == 0);

    USART1->TDR = (uint8_t) ch;
 
    return ch;
}


static char printk_buf[128];

void printk_keneral(const char* fmt, va_list ap)
{

	uint32_t array_size = ARRAY_SIZE(printk_buf);
	
	int len = vsnprintf(printk_buf, array_size, fmt, ap);
	
	if (len <= 0)
		return;
	if (len >= array_size)
		len = array_size - 1;

	uart_transmit(g_uart_debug,(uint8_t*)printk_buf,len);
}

void printk(const char* fmt, ...)
{
	va_list ap;
	va_start(ap, fmt);
	printk_keneral(fmt, ap);
	va_end(ap);
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    // if (huart == uart_handle_get(pstbase_subus_uart)) //?????
    // {
    //     HAL_UART_AbortReceive_IT(uart_handle_get(pstbase_subus_uart));
    //     uart_receive_enable(pstbase_subus_uart);
    // }
    	if (huart == uart_get_handle(g_uart_lx)) {
        	__HAL_UART_CLEAR_FLAG(uart_get_handle(g_uart_lx), UART_CLEAR_OREF | UART_CLEAR_NEF | UART_CLEAR_PEF | UART_CLEAR_FEF);
        	HAL_UART_AbortReceive_IT(uart_get_handle(g_uart_lx));
        	uart_receive_enable(g_uart_lx);
    	}
    	else if (huart == uart_get_handle(g_uart_sbus)) {
		__HAL_UART_CLEAR_FLAG(uart_get_handle(g_uart_sbus), UART_CLEAR_OREF | UART_CLEAR_NEF | UART_CLEAR_PEF | UART_CLEAR_FEF);
		HAL_UART_AbortReceive_IT(uart_get_handle(g_uart_sbus));
		uart_receive_enable(g_uart_sbus);
    	}
    //     if (huart == uart_handle_get(pstbase_anoof_uart)) //????
//     {
//         __HAL_UART_CLEAR_FLAG(uart_handle_get(pstbase_anoof_uart), UART_CLEAR_OREF | UART_CLEAR_NEF | UART_CLEAR_PEF | UART_CLEAR_FEF);
//         HAL_UART_AbortReceive_IT(uart_handle_get(pstbase_anoof_uart));     
//         uart_receive_enable(pstbase_anoof_uart);

//     }
// #if COM_DEBUG    
//     if (huart == uart_handle_get(pstbase_com_uart))
//     {
//         HAL_UART_AbortReceive_IT(uart_handle_get(pstbase_com_uart));
//         uart_receive_enable(pstbase_com_uart);
//     }
//     #endif
//     if (huart == uart_handle_get(pstbase_ground_uart))
//     {
//         HAL_UART_AbortReceive_IT(uart_handle_get(pstbase_ground_uart));
//         uart_receive_enable(pstbase_ground_uart);
//     }
//     if (huart == uart_handle_get(pstbase_jesnano_uart))
//     {
//         __HAL_UART_CLEAR_FLAG(uart_handle_get(pstbase_jesnano_uart), UART_CLEAR_OREF | UART_CLEAR_NEF | UART_CLEAR_PEF | UART_CLEAR_FEF);
//         HAL_UART_AbortReceive_IT(uart_handle_get(pstbase_jesnano_uart));
//         uart_receive_enable(pstbase_jesnano_uart);
//     }
//     if (huart == uart_handle_get(pstbase_usart5_uart)) // GPS
//     {
//         __HAL_UART_CLEAR_FLAG(uart_handle_get(pstbase_usart5_uart), UART_CLEAR_OREF | UART_CLEAR_NEF | UART_CLEAR_PEF | UART_CLEAR_FEF);
//         HAL_UART_AbortReceive_IT(uart_handle_get(pstbase_usart5_uart));
//         uart_receive_enable(pstbase_usart5_uart);
//     }
}


void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
	if (huart == uart_get_handle(g_uart_debug))
		uart_rx_isr(g_uart_debug, Size);
	else if(huart == uart_get_handle(g_uart_lx))
		uart_rx_isr(g_uart_lx, Size);
	else if(huart == uart_get_handle(g_uart_sbus))
		uart_rx_isr(g_uart_sbus, Size);
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
	if (huart == uart_get_handle(g_uart_lx))
		uart_tx_isr(g_uart_lx);
	else if(huart == uart_get_handle(g_uart_debug))
		uart_tx_isr(g_uart_debug);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    
}
