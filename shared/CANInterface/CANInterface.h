/*
 * File:   CANInterface.h
 * Author: Derek Gutheil (dkg8689@rit.edu)
 *
 * Created on April 18, 2015, 1:22 PM
 */
#include "CANMessages.h"
#include "CANDriver.h"
#include "serial.h"

//matches the can message against what it is defined
void matchMessage(Message CANMessage);
void messageMatchDemo();

