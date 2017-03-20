/* 
 * File:   MC.c
 * Author: Derek Gutheil <dkg8689@rit.edu>
 *
 * Created on September 8, 2016, 8:07 PM
 */

#include "MC.h"
#include "MC_CAN.h"

void MC_init()
{
    //Initialize the HW layer
}

void MC_1ms()
{
    //Run any HW specific 1ms cyclic tasks
}

void MC_10ms()
{
    MC_CAN_MESSAGE_S test_message;
    test_message.addr = 0xB54A;
    test_message.numBytes = 5;
    //Run any HW specific 10ms cyclic tasks
}

void MC_100ms()
{
    //Run any HW specific 100ms cyclic tasks
}