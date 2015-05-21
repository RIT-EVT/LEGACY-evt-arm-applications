/* 
 * File:   CANDriver.h
 * Author: Wheeler
 *
 * Created on November 6, 2014, 8:40 PM
 */

#ifndef CANDRIVER_H
#define	CANDRIVER_H

#include "config.h"
#include <stdio.h>
#include <stdbool.h>
#include "serial.h"

#define TRIS_READ 1
#define TRIS_WRITE 0

#define STANDARD_ID 0
#define EXTENDED_ID 1


// This section is dedicated to setting up the function mode register CANCON
#define CONFIG_MODE 0b100
#define LISTEN_ONLY_MODE 0b011
#define LOOPBACK_MODE 0b010
#define DISABLED_MODE 0b001
#define NORMAL_MODE 0b000

// This section is dedicated to setting up the operational mode register ECANCON
#define LEGACY_MODE 0b00
#define ENHANCE_LEGACY_MODE 0b01
#define ENHANCED_FIFO_MODE 0b10

// This section is dedicated to the constants that are needed to calculate the
// baud rate configuration registers.

// 250 kb/s
#define BITRATE 250000
#define NUM_Tq 16
#define NOMINAL_BIT_TIME 1/BITRATE

#define BAUD_RATE_PRESCALER (FREQUENCY/(2*BITRATE*NUM_Tq)) - 1
#define Tq (2*(BAUD_RATE_PRESCALER + 1))/FREQUENCY

// The following are all relative to Tq
#define SYNC_SEGMENT 1

// These two combined need to greater than or equal to PHASE_SEGMENT_2
#define PROPOGATION_SEGMENT 2
#define PHASE_SEGMENT_1 8

// Needs to be greater than or equal to than SYNC_JUMP_WIDTH
#define PHASE_SEGMENT_2 5

#define SYNC_JUMP_WIDTH 2

// 1 = programmable, 0 = max of PHEG1 or IPT
#define PHASE_SEGMENT_2_SELECT 1

// 1 = sample bus 3 times prior to sample point.
// 0 = sample bus once at sample point.
#define NUM_SAMPLES 0

// 1 = disable CAN bus activity wake up feature.
// 0 = enable
#define WAKE_UP_DISABLED 1

// 1 = Use CAN bus line filter for wake up
// 0 = Don't use
#define WAKE_UP_FILTER 1

#define PACK_ADDR(low0_2, high3_10) ( (((unsigned int)high3_10) << 3) | (((unsigned int)low0_2) & (unsigned int)(0x7))  )
#define EXTRACT_ADDR_LOW0_2(ID) ( (unsigned char)(((unsigned int)ID) & ((unsigned int)0x7) ) )
#define EXTRACT_ADDR_HIGH3_10(ID) ( (unsigned char)(((unsigned int)ID) >> 3) )


typedef struct CANMessage{
    unsigned int addr;
    unsigned char addr0_2;
    unsigned char addr3_10;
    unsigned char data[8];
    unsigned char numBytes;
    unsigned char priority;
} CANMessage;

//This bool is used to determine whether we should be sending BMS data over CAN or not
bool CAN_transmitData;
//The message buffer. This size is just an optimization thing.
//We should theoretically never really fill this thing, so it shouldn't be an issue to keep it reasonably small
CANMessage CAN_messageBuffer[6];
//The buffer index points to the next open spot to put a message into
int CAN_bufferIndex;

//useAltCAN == 0, use default CAN pins, CANTX->RB2, CANRX->RB3
//useAltCAN == 1, use default CAN pins, CANTX->RC6, CANRX->RC7
void CANInit(unsigned char useAltCAN);

CANMessage packMessage(unsigned char* in, unsigned char numBytes, int inIndex);

char CANSend(unsigned char* in, int size);

char CANPut(CANMessage data);

char CANRXMessageIsPending();

size_t CANGetBuffers(CANMessage* messages, char bufferBitString);

void CANGetBuffer0(CANMessage* message);
CANMessage CANGetBuffer1();

bool CANRetrieveMessage();
bool CANGetMessage(CANMessage* message);
void CANMessageCopy(CANMessage* dest, CANMessage* source);

void CANTXDemo();
void CANRXDemo();
void CANPackMessageDemo();


#endif	/* CANDRIVER_H */

