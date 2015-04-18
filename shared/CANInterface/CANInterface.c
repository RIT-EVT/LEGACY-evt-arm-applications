/*
 * File:   CANInterface.c
 * Author: Derek Gutheil (dkg8689@rit.edu)
 *
 * Created on April 18, 2015, 1:22 PM
 */

#include "CANInterface.h"

void matchMessage(Message CANMessage)
{
    if (CANMessage.deviceID == GTW)
    {
        printf("Message ID: 0x%x /r/n", CANMessage.messageID);
        switch (CANMessage.messageID)
        {
        case REQUEST_STOP_TRANSMIT:
            //do something
            break;

        case REQUEST_TRANSMIT_DATA:
            //do something
            break;

        case REQUEST_NAME_FIRMWARE_VERSION:
            //do something
            break;

        case REQUEST_DEVICE_DATA_TYPES:
            //do something
            break;

        case RESET_ALL_DATA_SENDERS:
            //do something
            break;

        case GTW_UPDATE_NOTIFIER:
            //do something
            break;
        
        case GTW_UPDATE_DATA:
            //do something
            break;
        
        case GTW_UPDATE_CHECKSUM:
            //do something
            break;
        
        default:
            //do something
            break;
        }
    }   
}

