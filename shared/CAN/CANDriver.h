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
#define CAN_BITRATE 250000
#define NUM_Tq 16
#define NOMINAL_BIT_TIME 1/CAN_BITRATE

#define BAUD_RATE_PRESCALER (FREQUENCY/(2*CAN_BITRATE*NUM_Tq)) - 1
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
//move to CANInterface


//The message buffer. This size is just an optimization thing.
//We should theoretically never really fill this thing, so it shouldn't be an issue to keep it reasonably small
CANMessage CAN_messageBuffer[6];
//The buffer index points to the next open spot to put a message into
int CAN_bufferIndex;

/***********************************************************************************
* Name        : CANInit
* Description : initializes the CAN on pins RB2 (TX) and RB3 (RX) at the buad rate specified by CAN_BITRATE
* Pre         : CAN_BITRATE is set
* @param      : None
* @return     : None
***********************************************************************************/
void CANInit();

/***********************************************************************************
* Name        : CANPackMessage
* Description : Returns a packed CANMessage from a char array input up to size numBytes offset by inIndex
* Pre         : None
* @param      : in : The pointer to the data array to be packed into the CANMessage
*               numBytes: How many bytes you want packed into this CANMessage
*               addr: The CANMessage's addr
*               inIndex: Index into the *in* data array to start packing from
* @return     : fully packed CANMessage
***********************************************************************************/
CANMessage CANPackMessage(unsigned char* in, unsigned char numBytes, unsigned char addr, int inIndex);


/***********************************************************************************
* Name        : CANSend
* Description : Sends as many CANMessages as it needs to to transmit the data array you give it
* Pre         : CANInit
* @param      : in : The pointer to the data array to be sent on the CAN bus
*               addr: The addr for the each CANMessage for this data
*               size: the size of the data array *in*
* @return     : Should return 0 if there is no error
***********************************************************************************/
char CANSend(unsigned char* in, unsigned char addr, int size);

/***********************************************************************************
* Name        : CANPut
* Description : Transmits a single CANMessage on the CAN bus
* Pre         : CANInit
* @param      : data: the CANMessage to be transmitted
* @return     : Should return 0 if there is no error
***********************************************************************************/
char CANPut(CANMessage data);

/***********************************************************************************
* Name        : CANRXMessageIsPending
* Description : Returns if there is a CAN message waiting in a hardware register to be read
* Pre         : CANInit
* @param      : None
* @return     : Returns: 0 -> No messages waiting
*                        1 -> RXB0 has a message to get
*                        2 -> RXB1 has a message to get
*                        3 -> RXB0 and RXB1 have messages to get
***********************************************************************************/
char CANRXMessageIsPending();

/***********************************************************************************
* Name        : CANGetBuffers
* Description : Gets the buffers and puts them at messages
* Pre         : CANInit
* @param      : messages: a pointer to a message array to be filled out from the hardware buffers
*               bufferBitString: a bitString defining which registers to check.
*                                Use the output of CANRXMessageIsPending() for this
* @return     : Size_t how many messages it got back
***********************************************************************************/
size_t CANGetBuffers(CANMessage* messages, char bufferBitString);

/***********************************************************************************
* Name        : CANGetBuffer0
* Description : Gets the RXB0 buffer and puts it at message
* Pre         : CANInit
* @param      : messages: a pointer to a message to be filled out from RXB0
* @return     : None
***********************************************************************************/
void CANGetBuffer0(CANMessage* message);

/***********************************************************************************
* Name        : CANGetBuffer1
* Description : Gets the RXB1 buffer and puts it at message
* Pre         : CANInit
* @param      : messages: a pointer to a message to be filled out from RXB1
* @return     : None
***********************************************************************************/
void CANGetBuffer1(CANMessage* message);

/***********************************************************************************
* Name        : CANRetrieveMessage
* Description : If there is a new message in hardware buffers, it moves it to the software buffer
* Pre         : CANInit
* @param      : None
* @return     : bool: false if there was no new message, true of there was and it was moved to the buffer
***********************************************************************************/
bool CANRetrieveMessage();

/***********************************************************************************
* Name        : CANGetMessage
* Description : Returns the newest message from the message buffer. Retrieves any new messages from hardware first
* Pre         : CANInit
* @param      : message: pointer to message to get populated by the buffer
* @return     : bool: false if there was no message in the buffer, true of there was and it was returned
***********************************************************************************/
bool CANGetMessage(CANMessage* message);

/***********************************************************************************
* Name        : CANMessageCopy
* Description : Internal function to copy a CANMessage from one mem location to another
* Pre         : None
* @param      : dest: location to be populated with by source
*               source: location to copy the message from
* @return     : None
***********************************************************************************/
void CANMessageCopy(CANMessage* dest, CANMessage* source);

/***********************************************************************************
* Name        : CANTXDemo
* Description : Demo function to show how to send a message.
*               Makes a message full of incrementing data and sends it
* Pre         : CANInit
* @param      : None
* @return     : None
***********************************************************************************/
void CANTXDemo();

/***********************************************************************************
* Name        : CANRXDemo
* Description : Demo function to show how to receive a message.
*               Simply replies to any CAN message with a duplicate
*               if CAN_DEBUG is 1, it will also print the message to serial
* Pre         : CANInit
* @param      : None
* @return     : None
***********************************************************************************/
void CANRXDemo();

/***********************************************************************************
* Name        : CANPackMessageDemo
* Description : Demo function to show how easy it is to send a message with CANSend, even if it is larger than 8 bytes.
* Pre         : CANInit
* @param      : None
* @return     : None
***********************************************************************************/
void CANPackMessageDemo();

#endif	/* CANDRIVER_H */

