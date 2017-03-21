/*
 * File:    IO_I2C.h
 * Date:    12/30/16
 */

#ifndef IO_I2C_H
#define IO_I2C_H

#include<xc.h>
#include "EVT_std_includes.h"

/* An arbitrary queue size limit, totally open for change */
#define I2C_MAX_QSIZE	20

/* Possible states during an I2C transaction, as per SM diagrams */
typedef enum IO_I2C_STATE_E 
{
	IO_I2C_INITIALIZE = 1,
	IO_I2C_DEQUEUE_TRB = 2,
	IO_I2C_STAGE_TRANSFER = 3,
	IO_I2C_TRANSFER_READ = 4,
	IO_I2C_TRANSFER_WRITE = 5,
	IO_I2C_IDLE = 6
	
} IO_I2C_STATE_E;

/* Return status for higher layers using the I2C protocol */
typedef enum I2C_STATUS_E
{
	I2C_Rx_NOT_RDY = -5,
	I2C_Tx_INCOMPLETE = -4,
	I2C_Tx_NOT_RDY = -3,
	I2C_MISSING_ACK = -2,
	I2C_LINE_BUSY = -1,
	I2C_IDLE = 0,
	I2C_DEQUEUE_SUCCESS = 1,
	I2C_TRANSFER_STAGED = 2,
	I2C_TRANSFER_SUCCESS = 3
	
} I2C_STATUS_E;

/* Transaction Request Block: Packages the data for a single I2C transaction */
/* We are assuming here that by creating the TRB, the higher layer with which it */
/* is associated already has a predefined memory space for its data buffer */
typedef struct IO_I2C_TRB_S
{
	uint8_t 		address;
	uint8_t			requestRW;	/* Read/write request: 1 = Read, 0 = Write */
	uint8_t			length;
	uint8_t 		*pbuffer;
	
} IO_I2C_TRB_S;

/* Queue structure for all I2C transactions */
/* TODO: Determine if there needs to be a limited size queue,
         and if so, how large to keep it. Currently set at a 
		 completely arbitrary number defined at the top of this file */
typedef struct IO_I2C_TX_QUEUE_S
{
    IO_I2C_TRB_S	TRBList[I2C_MAX_QSIZE];
	uint8_t			numInQueue;
	uint8_t			frontPos;
	uint8_t			backPos;
	
} IO_I2C_TX_QUEUE_S;

/* Possible return status messages for FIFO queue operations */
typedef enum IO_I2C_QUEUE_STATUS_E
{
	IO_I2C_QUEUE_OP_SUCCESS = 0,
	IO_I2C_QUEUE_FULL = 1,
	IO_I2C_QUEUE_EMPTY = 2,
	
} IO_I2C_QUEUE_STATUS_E;


/*Function Prototypes*/

void IO_I2C_Init();
void IO_I2C_stateMachine();
void IO_I2C_processState();
void IO_I2C_exitState();
IO_I2C_TRB_S IO_I2C_createTRB(uint8_t, uint8_t, uint8_t*);
IO_I2C_QUEUE_STATUS_E IO_I2C_enqueueTRB(IO_I2C_TRB_S);
IO_I2C_QUEUE_STATUS_E IO_I2C_dequeueTRB();
void IO_I2C_read(uint8_t, uint8_t, uint8_t*);
void IO_I2C_write(uint8_t, uint8_t, uint8_t*);
I2C_STATUS_E getStatus();
IO_I2C_STATE_E getState();
#endif
