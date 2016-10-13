/* 
 * File:   IO.c
 *
 * Created on September 8, 2016, 8:07 PM
 */

#include "IO.h"
#include "IO_timer.h"
#include "IO_GPIO_test.h"

void IO_init()
{
    //Initialize the IO layer
    
    IO_timer_init(IO_TIMER_4, IO_TIMER_1MS);
    IO_GPIO_test_init();
}

void IO_1ms()
{
    //Run any IO specific 1ms cyclic tasks
}

void IO_10ms()
{
    //Run any IO specific 10ms cyclic tasks
}

void IO_100ms()
{
    //Run any IO specific 100ms cyclic tasks
    IO_GPIO_test_run();
}