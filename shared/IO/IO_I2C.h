/*
 * File:    IO_I2C.h
 * Date:    12/30/16
 */

#ifndef IO_I2C_H
#define IO_I2C_H

#include<xc.h>
#include<stdint>


/* Possible states during an I2C transaction, as per SM diagrams */
typedef enum IO_I2C_STATE_E 
{
	IO_I2C_INITIALIZE = 1;
	IO_I2C_DEQUEUE_TRB = 2;
	IO_I2C_CHECK_TX_ACK = 3;
	IO_I2C_TRANSFER_READ = 4;
	IO_I2C_TRANSFER_WRITE = 5;
	IO_I2C_IDLE = 6;
	
} IO_I2C_STATE_E;

/* Transaction Request Block: Packages the data for a single I2C transaction */
typedef struct IO_I2C_TRB_S
{
	uint16_t address;
	uint8_t	WriteReq
	uint8_t	length;
	uint8_t *pbuffer;
	
} IO_I2C_TRB_S;

/* Queue structure for all I2C transactions */
/* TODO: Determine if there needs to be a limited size queue,
         and if so, how large to keep it */
typedef struct IO_I2C_TX_QUEUE_S
{
    IO_I2C_TRB	*pTRB_list[]
	uint8_t		TxQFull
	uint8_t		TxQEmpty
	
} IO_I2C_TX_QUEUE_S;

/*Function Prototypes*/

void IO_I2C_Init();
void IO_I2C_stateMachine();
void IO_I2C_processState();
void IO_I2C_exitState();

#endif
