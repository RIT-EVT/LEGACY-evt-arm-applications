/*
 * File:   CANInterface.h
 * Author: Derek Gutheil (dkg8689@rit.edu)
 *
 * Created on April 18, 2015, 1:22 PM
 */

#ifndef CANMESSAGES_H
#define	CANMESSAGES_H

#include "CANMessages.h"
#include "CANDriver.h"
#include "serial.h"
#include <stdbool.h>


#define EXTRACT_DEVICE_ID(ID) ( (unsigned char)((((unsigned int)ID) >> 7) & ((unsigned int)0b00001111) ) )
#define EXTRACT_MESSAGE_ID(ID) ( (unsigned char)(((unsigned int)ID) & ((unsigned int)0b01111111)) )
#define PACK_ADDR_SEND(deviceID, messageID) ( (((unsigned int)deviceID) << 7) | (((unsigned int)messageID) & (unsigned int)(0x7F))  )

//This bool is used to determine whether we should be sending BMS data over CAN or not
bool CAN_transmitData;

/***********************************************************************************
* Name        : CANInterfaceInit
* Description : initializes the CAN bus and sets up defualt values for interface specific variables
* Pre         : CANInit exists
* @param      : None
* @return     : None
***********************************************************************************/
void CANInterfaceInit();

//matches the can message against what it is defined
void matchMessage(Message CANMessage);
void receiveMessages();

//Fills out the Message with the most recent message in our message queue
//Returns the number of messages left in the queue
bool getMessage(Message* receivedMessage);
void sendMessage(unsigned char messageID, char * data, int dataLen);
void reportFirmwareVersion();
void reportDeviceName();
void reportDataTypes();
void sendValue(unsigned char messageID, int val);
void requestTransmitData();
void requestStopTransmit();
void messageMatchDemo();
void ISR_RXB0IF();
void ISR_RXB1IF();

void getMessagePollingDemo();

//don't forget structs go LSB first
typedef union intToChar
{
    int val;
    struct {
        char low;
        char high;
    };
} intToChar;

#endif //CANMESSAGES_H