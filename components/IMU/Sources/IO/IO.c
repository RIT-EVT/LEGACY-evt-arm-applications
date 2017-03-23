/* 
 * File:   IO.c
 *
 * Created on September 8, 2016, 8:07 PM
 */

#include "IO.h"
#include "IO_timer.h"
#include "IO_UART.h"

void IO_init()
{
    //Initialize the IO layer

    IO_timer_init(IO_TIMER_4, IO_TIMER_1MS);
    IO_UART_initUART(IO_UART_CHANNEL2, IO_UART_BAUD_9600);
}

void IO_1ms()
{
    //Run any IO specific 1ms cyclic tasks
}

void IO_10ms()
{
    //Run any IO specific 10ms cyclic tasks
    IO_UART_processState();
}

void IO_100ms()
{
    //Run any IO specific 100ms cyclic tasks
}