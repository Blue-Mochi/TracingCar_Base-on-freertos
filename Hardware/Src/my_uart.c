
#include "my_uart.h"

#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "usart.h"

//串口一次能发送最多的字符
#define UART_TX_BUF_SIZE      128

//*-------------------- 串口打印 --------------------*/
void UART_Printf(const char *fmt, ...)
{
    char txbuf[UART_TX_BUF_SIZE];
    va_list args;
    va_start(args, fmt);
    vsnprintf(txbuf, sizeof(txbuf), fmt, args);
    va_end(args);

    HAL_UART_Transmit(&huart1, (uint8_t *)txbuf, strlen(txbuf), HAL_MAX_DELAY);
}