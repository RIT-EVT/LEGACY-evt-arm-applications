/*
 * File:   CANInterface.c
 * Author: Derek Gutheil (dkg8689@rit.edu)
 *
 * Created on April 18, 2015, 1:22 PM
 */

#include "CANInterface.h"
#include <stdio.h>

void CANInterfaceInit()
{
    CANInit();
    //init CAN_transmitData to false, so it only starts sending once the GTW requests it
    CAN_transmitData = false;
}

void matchMessage(Message CANMessage)
{
    #if MESSAGE_DEBUG
        printf("Device ID: 0x%x \r\n", CANMessage.deviceID);
        printf("Message ID: 0x%x \r\n", CANMessage.messageID);
    #endif //MESSAGE_DEBUG

    if (CANMessage.deviceID == GTW)
    {

        //printf("Device ID: Gateway \r\n");
        switch (CANMessage.messageID)
        {
        case GTW_REQUEST_STOP_TRANSMIT:
            requestStopTransmit();
            break;

        case GTW_REQUEST_TRANSMIT_DATA:
            requestTransmitData();
            break;

        case GTW_REQUEST_NAME_FIRMWARE_VERSION:
            //do something
            reportDeviceName();
            reportFirmwareVersion();
            break;

        case GTW_REQUEST_DEVICE_DATA_TYPES:
            //do something
            reportDataTypes();
            break;

        case GTW_RESET_ALL_DATA_SENDERS:
            //do something
            break;

        case GTW_UPDATE_NOTIFIER:
            //do something
            //printf("Message ID: gtw update notifier \r\n");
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

void receiveMessages()
{
    //printf("I got a message \r\n");
    Message receivedMessage;
    bool newMessage = getMessage(&receivedMessage);
    while(newMessage)
    {
        matchMessage(receivedMessage);
        newMessage = getMessage(&receivedMessage);
    }
}

bool getMessage(Message* receivedMessage)
{
    CANMessage message;
    bool newMessage = CANGetMessage(&message);
    if (newMessage)
    {
        receivedMessage->deviceID = EXTRACT_DEVICE_ID(message.addr);
        receivedMessage->messageID = EXTRACT_MESSAGE_ID(message.addr);
        receivedMessage->dataLen = message.numBytes;
        memcpy(receivedMessage->data, message.data, message.numBytes);
    }
    return newMessage;
}

void sendMessage(unsigned char messageID, char * data, int dataLen)
{
#if (CAN_EN)
    CANMessage message;
    message.addr = PACK_ADDR_SEND(BMS_1, messageID);
    memcpy(message.data, data, dataLen);
    message.numBytes = dataLen;

    //this is internal, and sets the priority of the CAN transmission. Does not affect the message in any way
    message.priority = 3;
    
    CANPut(message);
#endif
}

void sendValue(unsigned char messageID, int val)
{
    char data[2];
    intToChar convert;
    convert.val = val;
    data[0] = convert.high;
    data[1] = convert.low;
    sendMessage(messageID, data, 2);
}

void reportFirmwareVersion()
{
    unsigned char data[4] = "1.0\0";
    sendMessage(DS_FIRMWARE_VERSION, data, 3);
}

void reportDeviceName()
{
    unsigned char data[5] = "BMS1\0";
    sendMessage(DS_NAME, data, 4);
}

void reportDataTypes()
{
    //right now this only sets up the 12 cells
    char numCells = 24;
    unsigned char data[8];
    unsigned char data2[8];
    
    for(char i = 1; i < numCells+1; i++)
    {
        //send the name of the field--------------
        //set pos
        data[0] = i;
        //set the name/unit boolean
        data[1] = 1;
        //set the name
        unsigned char name[6] = "Cell";
        int j;
        for (j = 0; j < 4; j++)
        {
            data[2+j] = name[j];
        }
        data[6] = i;
        //memcpy(data[2], name, 5);
        sendMessage(DS_DATA_TYPE, data, 7);
        //----------------------------------------

        //send the unit of the field--------------
        //set pos
        data2[0] = i;
        //set the name/unit boolean
        data2[1] = 0;
        //set the name
        unsigned char unit[3] = "mV";
        for (j = 0; j < 2; j++)
        {
            data2[2+j] = unit[j];
        }
        //memcpy(data[2], name, 5);
        sendMessage(DS_DATA_TYPE, data2, 4);
        //----------------------------------------

    }
}

void requestTransmitData()
{
    CAN_transmitData = true;
}

void requestStopTransmit()
{
    CAN_transmitData = false;
}

void messageMatchDemo()
{
    //printf("Welcome to the CAN demo. Send a CAN message and we will try to match it! \r\n");
    while(1)
    {
        receiveMessages();
    }
}

void getMessagePollingDemo()
{
    TRISB0 = 0;
    Message receivedMessage;
    bool newMessage = getMessage(&receivedMessage);
    if (newMessage)
    {
        //just reply with it for now
        sendMessage(receivedMessage.messageID, receivedMessage.data, receivedMessage.dataLen);

        //just run some more tests
        if (receivedMessage.messageID == GTW_UPDATE_CHECKSUM)
        {
            //Toggle RB0 on if we get this specific message
            LATBbits.LATB0 = !LATBbits.LATB0;
        }
    }
}