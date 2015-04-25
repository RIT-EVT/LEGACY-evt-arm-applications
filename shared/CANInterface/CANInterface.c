/*
 * File:   CANInterface.c
 * Author: Derek Gutheil (dkg8689@rit.edu)
 *
 * Created on April 18, 2015, 1:22 PM
 */

#include "CANInterface.h"
#include <stdio.h>

void matchMessage(Message CANMessage)
{
    #if MESSAGE_DEBUG
        printf("Device ID: 0x%x \r\n", CANMessage.deviceID);
        printf("Message ID: 0x%x \r\n", CANMessage.messageID);
    #endif //MESSAGE_DEBUG

    if (CANMessage.deviceID == GTW)
    {
        printf("Device ID: Gateway \r\n");
        switch (CANMessage.messageID)
        {
        case REQUEST_STOP_TRANSMIT:
            //do something
            printf("Message ID: REQUEST_STOP_TRANSMIT \r\n");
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
            printf("Message ID: gtw update notifier \r\n");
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

void getMessage()
{
    CANMessage messages[2];
    Message recievedMessage;
    if (CANRXMessageIsPending() != 0)
        {
            size_t numMessages = CANGet(messages, CANRXMessageIsPending());
            for(int i = 0; i < numMessages; i++)
            {
                recievedMessage.deviceID = EXTRACT_DEVICE_ID(messages[i].addr);
                recievedMessage.messageID = EXTRACT_MESSAGE_ID(messages[i].addr);
                recievedMessage.dataLen = messages[i].numBytes;
                for(int j = 0; j<recievedMessage.dataLen; j++)
                {
                    recievedMessage.data[j] = messages[i].data[j];
                }

                matchMessage(recievedMessage);
            }
        }
}

void ISR_RXB0IF()
{
    printf("new message derek from RXB0IF! \r\n");
    getMessage();
}

void ISR_RXB1IF()
{
    printf("new message derek from RXB1IF! \r\n");
    getMessage();
}

void messageMatchDemo()
{
    printf("Welcome to the CAN demo. Send a CAN message and we will try to match it! \r\n");
    while(1)
    {
        getMessage();
    }
}