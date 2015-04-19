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
    //printf("ID: 0x%x \r\n", CANMessage.ID);
    /*printf("Device ID: 0x%x \r\n", CANMessage.deviceID);
    printf("Message ID: 0x%x \r\n", CANMessage.messageID);
    if (CANMessage.deviceID == GTW)
    {
        printf("Gateway sent this!");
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
     */
}



void bin16(unsigned n)
{
    unsigned i;
    for (i = 1 << 15; i > 0; i = i / 2)
        (n & i)? printf("1"): printf("0");
    printf("\r\n");
}
void bin8(unsigned n)
{
    unsigned i;
    for (i = 1 << 7; i > 0; i = i / 2)
        (n & i)? printf("1"): printf("0");
    printf("\r\n");
}
void bin3(unsigned n)
{
    unsigned i;
    for (i = 1 << 2; i > 0; i = i / 2)
        (n & i)? printf("1"): printf("0");
    printf("\r\n");
}
void bin5(unsigned n)
{
    unsigned i;
    for (i = 1 << 4; i > 0; i = i / 2)
        (n & i)? printf("1"): printf("0");
    printf("\r\n");
}

void messageMatchDemo()
{
    CANMessage messages[2];
    Message recievedMessage;
    printf("Welcome to the CAN demo. Send a CAN message and we will try to match it! \r\n");
    while(1)
    {
        if (CANRXMessageIsPending() != 0)
        {
            printf("I see a can message! \r\n");
            size_t numMessages = CANGet(messages, CANRXMessageIsPending());
            printf("got messages from CANGet, here is the size: %d \r\n", numMessages);

            printf("0 IDL: %x \r\n", RXB0SIDLbits.SID);
            printf("0 IDH: %x \r\n", RXB0SIDH);
            
            
            for(int i = 0; i<numMessages; i++)
            {
                //recievedMessage.ID = messages[i].addr;
                recievedMessage.addr = 0;
                recievedMessage.addr0_2 = RXB0SIDLbits.SID;
                recievedMessage.addr3_10 = RXB0SIDH;
                messages[i].extra = 0b11011;

                printf("addr0-2: 0x%x \r\n", messages[i].addr0_2);
                printf("addr3-10: 0x%x \r\n", messages[i].addr3_10);

                printf("addr: 0x%x \r\n", messages[i].addr);

                bin3(messages[i].addr0_2);
                bin8(messages[i].addr3_10);
                bin5(messages[i].extra);
                bin16(messages[i].addr);

                printf("addr0-2: 0x%x \r\n", recievedMessage.addr0_2);
                printf("addr3-10: 0x%x \r\n", recievedMessage.addr3_10);
                printf("addr: 0x%x \r\n", recievedMessage.addr);

                if (messages[i].addr == 0xff)
                {
                    printf("first part");
                }

                if (recievedMessage.addr == 0xff)
                {
                    printf("second part");
                }
/*
                recievedMessage.dataLen = messages[i].numBytes;
                for(int j = 0; j<recievedMessage.dataLen; j++)
                {
                    recievedMessage.data[j] = messages[i].data[j];
                }
                matchMessage(recievedMessage);
 */
            }
        }
    }
}