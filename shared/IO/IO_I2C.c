/*
 * File:    IO_I2C.c
 * Date:    12/30/16
 */

#include "IO_I2C.h"
#include "MC_I2C.h"

bool stateChanged;
int numRead;
int numWritten;
IO_I2C_STATE currentState;
IO_I2C_STATE nextState;

static IO_I2C_TX_QUEUE	TxQueue;

/* IO_I2C_Init
 *
 * This function initializes the virtual registers used
 * by the IO_I2C module.
 */
void IO_I2C_Init()
{
    stateChanged = false;
	
	numRead = 0;
	numWritten = 0;
	
	currentState = IO_I2C_INITIALIZE;
	nextState = IO_I2C_INITIALIZE;

}

/* IO_I2C_stateMachine
 *
 * Function that is called during each iteration of Task Manager 
 *
*/
void IO_I2C_stateMachine()
{
	if (stateChanged)
	{
		stateChanged = false;
	}
	
	/* Tasks related to current state */
	IO_I2C_processState();
	
	if (stateChanged)
	{
		IO_I2C_exitState();
		currentState = nextState;
	}
	
}

void IO_I2C_processState()
{
	/* Periodic tasks necessary for completion of each state */
	case (currentState)
	{
		case IO_I2C_INITIALIZE:
			
			nextState = IO_I2C_IDLE;
			
			break;
			
		case IO_I2C_IDLE:
			/* If a TRB has not been created then remain at idle state */
			if (!TxQueue.TxQEmpty)
			{
				nextState = IO_I2C_DEQUEUE_TRB;
			}
			break;
			
		case IO_I2C_DEQUEUE_TRB:
			/* Dequeue the TRB */
			
			/* Check if lines are active */
			if (MC_I2C_IsIdle())
			{
				/* Generate the START condition */
				
				/* Transmit the address */
				
				nextState = IO_I2C_CHECK_TX_ACK;
			}
			
			/* I2C lines currently active, cannot conduct transmission */
			
			break;
			
		case IO_I2C_CHECK_TX_ACK:
			/* Check if Tx is complete */
			
			/* Check if ACK was received */
			if (MC_I2C_ACKReceived())
			{
				/* Check if TRB is a write */
				if (TxQueue.pTRB_list[0].WriteReq)
				{
					/* Yes - Transmit first byte */
					nextState = IO_I2C_TRANSFER_WRITE;
				}
				else
				{
					/* No - Read mode */
					nextState = IO_I2C_TRANSFER_READ;
				}
			}
				
			break;
			
		case IO_I2C_TRANSFER_READ:
			/* Check if Rx is complete */
			
			/* Store the byte that was read */
			
			/* Increment number of bytes read */
			numRead++;
			
			/* At the end of TRB? */
			if (numRead == TxQueue.pTRB_list[0].length)
			{
				/* Yes - Finish transfer */
				MC_I2C_STOP();
				nextState = IO_I2C_IDLE;
			}
			else
			{
				/* No - Generate ACK */
				MC_I2C_ACK();
			}
			
			break;
			
		case IO_I2C_TRANSFER_WRITE:
			/* Check if Tx is complete */
			
			/* Increment number of bytes written */
			numWritten++;
			
			/* At the end? */
			if (numWritten == TxQueue.pTRB_list[0].length)
			{
				/* Yes - finish transfer */
				MC_I2C_STOP();
				nextState = IO_I2C_IDLE;
			}
			else
			{
				/* No - Check ACK received */
				if (MC_I2C_ACKReceived())
				{
					/* Yes - Transmit next byte */
				}
				else
				{
					/* No - transfer failed */
				}
					
			}
						
			break;
	}
}

void IO_I2C_exitState()
{
	/* 
	Perform any operations if necessary to stop/reset
	conditions on which the current state depends
	*/
	
	switch (currentState)
	{
		case IO_I2C_INITIALIZE:
			
			break;
		
		case IO_I2C_IDLE:
			
			break;
			
		case IO_I2C_DEQUEUE_TRB:
			
			break;
			
		case IO_I2C_CHECK_TX_ACK:
			
			break;
			
		case IO_I2C_TRANSFER_READ:
			/* Reset number of bytes read */
			numRead = 0;
			
			break;
			
		case IO_I2C_TRANSFER_WRITE:
			/* Reset number of bytes written */
			numWritten = 0;
			
			break;
	}	
}

