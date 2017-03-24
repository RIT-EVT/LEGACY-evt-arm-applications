/* 
 * File:   IO.c
 *
 * Created on September 8, 2016, 8:07 PM
 */

#include "IO.h"
#include "IO_timer.h"
#include "IO_CAN.h"

int i;
void IO_init()
{
    //Initialize the IO layer

    IO_timer_init(IO_TIMER_4, IO_TIMER_1MS);
    IO_CAN_init();
    i = 0;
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
    IO_can_message_S test;
    test.address = i;
    test.numBytes = 8;
    test.data[0] = 0;
    test.data[1] = 1;
    test.data[2] = 2;
    test.data[3] = 3;
    test.data[4] = 4;
    test.data[5] = 5;
    test.data[6] = 6;
    test.data[7] = 7;
    
    IO_CAN_transmitMessage(&test);
    i++;

}