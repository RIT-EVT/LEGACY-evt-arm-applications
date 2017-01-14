/*
 * File:    IO_I2C.c
 * Date:    12/30/16
 */

#include "IO_I2C.h"
#include "MC_I2C.h"

bool stateChanged;
int numRead;
int numWritten;
IO_I2C_STATE_E currentState;
IO_I2C_STATE_E nextState;
IO_I2C_TRB_S currentTRB;

static IO_I2C_TX_QUEUE	TxQueue;

/* IO_I2C_Init
 *
 * Set default values for all variables/states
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
			stateChanged = true;
			
			break;
			
		case IO_I2C_IDLE:
			/* If a TRB has not been created then remain at idle state */
			if (!TxQueue.TxQEmpty)
			{
				nextState = IO_I2C_DEQUEUE_TRB;
				stateChanged = true;
			}
			break;
			
		case IO_I2C_DEQUEUE_TRB:
			/* Dequeue the TRB */
			IO_I2C_dequeueTRB();
			/* Check if lines are active */
			if (MC_I2C_IsIdle())
			{
				/* Generate the START condition */
				MC_I2C_START();
				
				/* Transmit the address and stage the next state change */
				if (MC_I2C_TxRdy())
				{
					MC_I2C_Tx(currentTRB.address);
					nextState = IO_I2C_CHECK_TX_ACK;
					stateChanged = true;
				}
				
			}
			
			/* I2C lines currently active, cannot conduct transmission */
			
			break;
			
		case IO_I2C_CHECK_TX_ACK:
			/* Check if Tx is complete */
			if (MC_I2C_TxComplete())
			{
				/* Check if ACK was received */
				if (MC_I2C_ACKReceived())
				{
					/* Check if TRB is a read (1 = Read, 0 = Write) */
					if (currentTRB.requestRW)
					{
						nextState = IO_I2C_TRANSFER_READ;
						stateChanged = true;
					}
					else
					{
						nextState = IO_I2C_TRANSFER_WRITE;
						stateChanged = true;
					}
				}
			}
			else
			{
				/* Tx was incomplete or there was an error */
			}
			
				
			break;
			
		case IO_I2C_TRANSFER_READ:
			/* Read and store a new byte of data */
			MC_I2C_BeginRx();
			if (MC_I2C_RxRdy())
			{
				currentTRB.buffer[numRead] = MC_I2C_Rx();
				
				/* Increment number of bytes read */
				numRead++;
				
				/* At the end of transaction? */
				if (numRead == currentTRB.length)
				{
					/* Yes - Finish transfer */
					MC_I2C_STOP();
					nextState = IO_I2C_IDLE;
					stateChanged = true;
				}
				else
				{
					/* No - Generate ACK */
					MC_I2C_ACK();
				}
			}
			else
			{
				/* Not ready to receive yet */
			}
			
			break;
			
		case IO_I2C_TRANSFER_WRITE:
			if (MC_I2C_TxRdy())
			{
				/* Send next byte of data */
				MC_I2C_Tx(currentTRB.buffer[numWritten]);
				/* Check if Tx is complete */
				if (MC_I2C_TxComplete())
				{
					/* Increment number of bytes written */
					numWritten++;
					
					/* At the end? */
					if (numWritten == currentTRB.length)
					{
						/* Yes - finish transfer */
						MC_I2C_STOP();
						nextState = IO_I2C_IDLE;
						stateChanged = true;
					}
					else
					{
						/* No - Check ACK received */
						if (!MC_I2C_ACKReceived())
						{
							/* Tansfer failed */
						}	
					}
				}
			}
			else
			{
				/* Not ready yet, wait to transmit */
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

/* TODO: IMPLEMENT CIRCULAR FIFO QUEUE FOR TRB'S */

/* Inserts 1 new Transaction Request Block to the end of the queue */
void IO_I2C_enqueueTRB(IO_I2C_TRB_S newTransaction)
{
	
}


/* Dequeues 1 Transaction Request Block from the queue and re-aligns the queue */
void IO_I2C_dequeueTRB()
{
	
}

/* Check to see if transmission queue is at capacity */
bool IO_I2C_TxQFull()
{
	
}

/* Check to see if transmission queue is empty */
bool IO_I2X_TxQEmpty()
{
	
}

