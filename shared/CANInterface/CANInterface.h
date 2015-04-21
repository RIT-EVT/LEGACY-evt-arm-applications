/*
 * File:   CANInterface.h
 * Author: Derek Gutheil (dkg8689@rit.edu)
 *
 * Created on April 18, 2015, 1:22 PM
 */
#include "CANMessages.h"
#include "CANDriver.h"
#include "serial.h"

#define EXTRACT_DEVICE_ID(ID) ( (unsigned char)((((unsigned int)ID) >> 7) & ((unsigned int)0b00001111) ) )
#define EXTRACT_MESSAGE_ID(ID) ( (unsigned char)(((unsigned int)ID) & ((unsigned int)0b01111111)) )

//matches the can message against what it is defined
void matchMessage(Message CANMessage);
void messageMatchDemo();

