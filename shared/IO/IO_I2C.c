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
I2C_STATUS_E curStatus;

static IO_I2C_TX_QUEUE_S	TxQueue;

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

	TxQueue.numInQueue = 0;
	TxQueue.frontPos = 0;
	TxQueue.backPos = 0;
}

/* IO_I2C_stateMachine
 *
 * Function that is called during each iteration of Task Manager 
 *
*/
void IO_I2C_stateMachine()
{
	/* Tasks related to current state */
	IO_I2C_processState();
	
	if (stateChanged)
	{
		/* Exit tasks/cleanup work after each state finishes */
		IO_I2C_exitState();
		currentState = nextState;
		stateChanged = false;
	}
	
}

void IO_I2C_processState()
{
	/* Periodic tasks necessary for completion of each state */
	switch (currentState)
	{
		case IO_I2C_INITIALIZE:
			
			nextState = IO_I2C_IDLE;
			stateChanged = true;
			
			break;
			
		case IO_I2C_IDLE:
			/* If a TRB has not been created then remain at idle state */
			if (TxQueue.numInQueue != 0)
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
					nextState = IO_I2C_STAGE_TRANSFER;
					stateChanged = true;

				}
				
			}
			else
			{
				/* I2C lines currently active, cannot conduct transmission */
				curStatus = I2C_LINE_BUSY;
			}

			break;
			
		case IO_I2C_STAGE_TRANSFER:
			/* Check if Tx is complete */
			while (!MC_I2C_TxComplete());
//			if(MC_I2C_TxComplete())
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
				else
				{
					/* No ACK received */
					curStatus = I2C_MISSING_ACK;
				}
            }
//            else
//            {
//                curStatus = I2C_Tx_INCOMPLETE;
//            }
			break;
			
		case IO_I2C_TRANSFER_READ:
			/* Read and store a new byte of data */
			MC_I2C_BeginRx();
			while (!MC_I2C_RxRdy());
//            if(MC_I2C_RxRdy())
            {
				currentTRB.pbuffer[numRead] = MC_I2C_Rx();
				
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
//			else
//			{
//				/* Not ready to receive yet */
//				curStatus = I2C_Rx_NOT_RDY;
//			}
			
			break;
			
		case IO_I2C_TRANSFER_WRITE:
			if (MC_I2C_TxRdy())
			{
				/* Send next byte of data */
				MC_I2C_Tx(currentTRB.pbuffer[numWritten]);
				/* Check if Tx is complete */
				while (!MC_I2C_TxComplete());
//                if(MC_I2C_TxComplete())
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
							curStatus = I2C_MISSING_ACK;
						}	
					}
				}
//				else
//				{
//					/* Tx Incomplete */
//					curStatus = I2C_Tx_INCOMPLETE;
//				}
			}
			else
			{
				/* Not ready yet, wait to transmit */
				curStatus = I2C_Tx_NOT_RDY;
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
			
		case IO_I2C_STAGE_TRANSFER:
			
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


/* Function to be called from higher layers to perform a read operation */
void IO_I2C_read(uint8_t addr, uint8_t numBytes, uint8_t *pbuffer)
{
	uint8_t readAddr;
    readAddr = ((addr << 1) + 1);
	IO_I2C_TRB_S newTRB = IO_I2C_createTRB(readAddr, numBytes, pbuffer);
	IO_I2C_enqueueTRB(newTRB);
	
}

/* Function to be called from higher layers to perform a write operation */
void IO_I2C_write(uint8_t addr, uint8_t numBytes, uint8_t *pbuffer)
{
	uint8_t writeAddr = (addr << 1);
	IO_I2C_TRB_S newTRB = IO_I2C_createTRB(writeAddr, numBytes, pbuffer);
	IO_I2C_enqueueTRB(newTRB);
}

/* Creates a transaction request block to encapsulate one I2C transaction */
/* Assumes the address is pre-adjusted for read and write operations	  */
IO_I2C_TRB_S IO_I2C_createTRB(uint8_t addr, uint8_t numBytes, uint8_t *pbuffer)
{
	IO_I2C_TRB_S newTRB;
	newTRB.address = addr;
	if (addr & 1)
	{
		newTRB.requestRW = 1;
	}
	else
	{
		newTRB.requestRW = 0;
	}
	newTRB.length = numBytes;
	newTRB.pbuffer = pbuffer;
	
	return newTRB;
}

/* Inserts 1 new Transaction Request Block to the end of the queue */
IO_I2C_QUEUE_STATUS_E IO_I2C_enqueueTRB(IO_I2C_TRB_S newTransaction)
{
	/* Can't enqueue into a full queue */
	if (TxQueue.numInQueue == I2C_MAX_QSIZE)
	{
		return IO_I2C_QUEUE_FULL;
	}
	/* Enqueue the transaction block and increment the front position */
	TxQueue.TRBList[TxQueue.frontPos] = newTransaction;
	TxQueue.frontPos++;
	TxQueue.numInQueue++;
	
	if (TxQueue.frontPos == I2C_MAX_QSIZE)
	{
		TxQueue.frontPos = 0;
	}
	
	return IO_I2C_QUEUE_OP_SUCCESS;
}


/* Dequeue 1 Transaction Request Block from the front of the queue */
IO_I2C_QUEUE_STATUS_E IO_I2C_dequeueTRB()
{
	/* Can't dequeue from an empty queue */
	if (TxQueue.numInQueue == 0)
	{
		return IO_I2C_QUEUE_EMPTY;
	}
	/*Dequeue the next transaction block and decrement the exit position */
	currentTRB = TxQueue.TRBList[TxQueue.backPos];
	TxQueue.backPos++;
	TxQueue.numInQueue--;
	
	if (TxQueue.backPos == I2C_MAX_QSIZE)
	{
		TxQueue.backPos = 0;
	}
	
	return IO_I2C_QUEUE_OP_SUCCESS;
}

I2C_STATUS_E getStatus()
{
	return curStatus;
}

/* TEMPORARY FUNCTION FOR THE SAKE OF DEBUGGING*/
/* RETURNS THE CURRENT STATE OF THE STATE MACHINE*/
IO_I2C_STATE_E getState()
{
    return currentState;
}

