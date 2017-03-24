/* 
 * File:   IO_CAN.c
 * Author: Derek Gutheil <dkg8689@rit.edu>
 *
 * Created on September 8, 2016, 8:07 PM
 */

#include "IO_CAN.h"
#include "MC_CAN.h"
#include <string.h>

void IO_CAN_init()
{
    /* Set up MC CAN parameters */
    MC_CAN_setRequestedBaudrate(MC_CAN_BAUD_250K);
    MC_CAN_setRequestedOperatingMode(MC_CAN_LEGACY_MODE);
}

uint8_t IO_CAN_transmitMessage(IO_can_message_S * message)
{
    mc_can_frame_S MC_frame;
    MC_frame.address = message->address;
    MC_frame.numBytes = message->numBytes;
    MC_frame.priority = 0;
    
    //I think this will work. Should just make the target of the MC_frame data pointer the same as the message data pointer, which should work as MC_CAN_transmit copies the data before returning 
    //*(MC_frame.data) = message->data;
    
    //If not, this will definitely work (copy the data locally first)
    memcpy(MC_frame.data, message->data, message->numBytes );
    
    //Send it!
    return MC_CAN_transmit(&MC_frame);
}

void IO_CAN_getMessage(IO_can_message_S * returnMessage)
{
    mc_can_frame_S MC_frame;
    
    /* Retrieve the message */
    MC_CAN_getMessage(&MC_frame);
    
    /* Move its contents to our return message */
    returnMessage->address = MC_frame.address;
    returnMessage->numBytes = MC_frame.numBytes;
    memcpy(returnMessage->data, MC_frame.data, MC_frame.numBytes );
}


uint8_t IO_CAN_bufferIsEmpty()
{
    return MC_CAN_bufferIsEmpty();
}