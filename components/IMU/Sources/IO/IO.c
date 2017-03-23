/* 
 * File:   IO.c
 *
 * Created on September 8, 2016, 8:07 PM
 */

#include "IO.h"
#include "IO_timer.h"
#include "IO_CAN.h"
#include "IO_I2C.h"
#include "IO_UART.h"

int i;
void IO_init()
{
    //Initialize the IO layer
    IO_timer_init(IO_TIMER_4, IO_TIMER_1MS);
    io_can_init();
    io_i2c_init();
    IO_UART_initUART(IO_UART_CHANNEL2, IO_UART_BAUD_9600);
}

void IO_1ms()
{
    //Run any IO specific 1ms cyclic tasks
}

void IO_10ms()
{
    //Run any IO specific 10ms cyclic tasks
    io_i2c_stateMachine();
    IO_UART_processState();
}

void IO_100ms()
{
    //Run any IO specific 100ms cyclic tasks
}
