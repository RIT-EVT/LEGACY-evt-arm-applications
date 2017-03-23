/* 
 * File:   IO_CAN.c
 * Author: Derek Gutheil <dkg8689@rit.edu>
 *
 * Created on September 8, 2016, 8:07 PM
 */

#include "IO_CAN.h"
#include "MC_CAN.h"

void IO_CAN_init()
{
    MC_CAN_setRequestedBaudrate(MC_UART_BAUD_250K);
    MC_CAN_setRequestedOperatingMode(MC_CAN_LEGACY_MODE);
}