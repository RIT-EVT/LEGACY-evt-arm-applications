/*
 * File:    IO_I2C.c
 * Date:    12/30/16
 */

#include "IO_I2C.h"
#include "MC_I2C.h"

/* =============================================================================
 * Private Module constant definitions
 * =============================================================================
 */

#define PIC_SLAVE_ADDR      (0x01)  /* If we ever use slave mode in the future*/
#define I2C_MAX_QSIZE       (20)
#define I2C_ADDR_READ_BIT   (1)
#define I2C_ADDR_WRITE_BIT  (0)

/* =============================================================================
 * Private Enumerated type definitions
 * =============================================================================
 */

/* Possible states during an I2C transaction, as per SM diagrams */
typedef enum i2c_state_E 
{
    I2C_IDLE,
    I2C_STAGE_TRANSFER,
    I2C_TRANSFER_READ,
    I2C_TRANSFER_WRITE
	
} i2c_state_E;

/* Return status codes for FIFO queue operations */
typedef enum i2c_queue_status_E
{
    IO_I2C_QUEUE_OP_SUCCESS = 0,
    IO_I2C_QUEUE_FULL = 1,
    IO_I2C_QUEUE_EMPTY = 2,

} i2c_queue_status_E;

/* Definitions of read/write transaction types within a TRB */
typedef enum i2c_request_type_E
{
    I2C_WRITE_REQ,
    I2C_READ_REQ

} i2c_request_type_E;

/* =============================================================================
 * Private structure definitions
 * =============================================================================
 */

/* Transaction Request Block: Packages the data for a single I2C transaction
 * We are assuming that by creating the TRB, the higher layer with which it
 * is associated already has a predefined memory space for its data buffer 
 */
typedef struct i2c_trb_S
{
    uint8_t             address;
    i2c_request_type_E  requestType; /* 1 = Read, 0 = Write */
    uint16_t            length;
    uint8_t             *pbuffer;
	
} i2c_trb_S;

/* Queue structure for all I2C transactions */
typedef struct i2c_tx_queue_S
{
    i2c_trb_S       TRBList[I2C_MAX_QSIZE];
    uint8_t			numInQueue;
    uint8_t			frontPos;
    uint8_t			backPos;

} i2c_tx_queue_S;

/* =============================================================================
 * Private module variables
 * =============================================================================
 */
bool I2CStateChanged;
int I2CNumRead;
int I2CNumWritten;
i2c_state_E I2CCurrentState;
i2c_state_E I2CNextState;
i2c_trb_S I2CCurrentTRB;
io_i2c_status_E I2CCurrentStatus;
static i2c_tx_queue_S I2CTxQueue;

/* =============================================================================
 * Private module function declarations
 * =============================================================================
 */
void IO_I2C_processState();
i2c_trb_S IO_I2C_createTRB(uint8_t addr, uint16_t numBytes, uint8_t *pbuffer);
i2c_queue_status_E IO_I2C_enqueueTRB(i2c_trb_S* newTransaction);
i2c_queue_status_E IO_I2C_dequeueTRB();

/* =============================================================================
 * Private module function definitions
 * =============================================================================
 */

/* Initialize IO layer of I2C protocol */
void IO_I2C_init()
{
    /* Set baud rate */
    MC_I2C_SetBaud(MC_I2C_100KHZ);
    
    /* Initialize local variables */
    I2CStateChanged = false;
    I2CNumRead = 0;
    I2CNumWritten = 0;
    I2CCurrentState = I2C_IDLE;
    I2CNextState = I2C_IDLE;
    
    /* Initialize I2C Queue */
    I2CTxQueue.numInQueue = 0;
    I2CTxQueue.frontPos = 0;
    I2CTxQueue.backPos = 0;
    
}

/* Function that is called during each iteration of Task Manager */
void IO_I2C_stateMachine() 
{
    /* Do one full run-through of the state machine to transmit one
     * full set of data from the queue */
    do
    {
        /* Tasks related to current state */
        IO_I2C_processState();
        if (I2CStateChanged) 
        {
            /* Prep the next state */
            I2CCurrentState = I2CNextState;
            I2CStateChanged = false;
        }
    }while(I2CCurrentState != I2C_IDLE);

}

/* Perform tasks necessary for completion of each state */
void IO_I2C_processState() 
{ 
    switch (I2CCurrentState) 
    {       
        case I2C_IDLE:
            I2CCurrentStatus = IO_I2C_IDLE;
            /* If a TRB has not been created then remain at idle state */
            if (I2CTxQueue.numInQueue != 0) 
            {
                I2CNextState = I2C_STAGE_TRANSFER;
                I2CStateChanged = true;
            }
            break;

        case I2C_STAGE_TRANSFER:
            I2CCurrentStatus = IO_I2C_STATUS_OK;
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
                    MC_I2C_Tx(I2CCurrentTRB.address);
                    I2CNextState = I2C_STAGE_TRANSFER;
                    I2CStateChanged = true;
                }
                else
                {
                    I2CCurrentState = IO_I2C_TX_NOT_RDY;
                }
            }
            else 
            {
                /* I2C lines currently active, cannot conduct transmission */
                I2CCurrentStatus = IO_I2C_LINE_BUSY;
            }

            /* Wait for the line to become open */
            while(!MC_I2C_IsIdle());
            /* Check if Tx is complete */
            while (!MC_I2C_TxComplete());
            /* Check if ACK was received */
            if (MC_I2C_ACKReceived()) 
            {
                /* Check if TRB is a read (1 = Read, 0 = Write) */
                if (I2CCurrentTRB.requestType == I2C_READ_REQ) 
                {
                    I2CNextState = I2C_TRANSFER_READ;
                    I2CStateChanged = true;
                } 
                else
                {
                    I2CNextState = I2C_TRANSFER_WRITE;
                    I2CStateChanged = true;
                }
            } 
            else 
            {
                /* No ACK received */
                I2CCurrentStatus = IO_I2C_MISSING_ACK;
            }

            break;

        case I2C_TRANSFER_READ:
            I2CCurrentStatus = IO_I2C_STATUS_OK;
            /* Read and store a new byte of data */
            MC_I2C_BeginRx();
            while (!MC_I2C_RxRdy());
            I2CCurrentTRB.pbuffer[I2CNumRead] = MC_I2C_Rx();

            /* Increment number of bytes read */
            I2CNumRead++;

            /* At the end of transaction? */
            if (I2CNumRead == I2CCurrentTRB.length) 
            {
                /* Yes - Finish transfer and reset byte counter */
                MC_I2C_STOP();
                I2CNumRead = 0;
                I2CNextState = I2C_IDLE;
                I2CStateChanged = true;
            } 
            else 
            {
                /* No - Generate ACK */
                MC_I2C_ACK();
            }

            break;

        case I2C_TRANSFER_WRITE:
            I2CCurrentStatus = IO_I2C_STATUS_OK;
            if (MC_I2C_TxRdy()) 
            {
                /* Send next byte of data */
                MC_I2C_Tx(I2CCurrentTRB.pbuffer[I2CNumWritten]);
                /* Wait for the line to become idle */
                while(!MC_I2C_IsIdle());
                /* Check if Tx is complete */
                while (!MC_I2C_TxComplete());
                    /* Increment number of bytes written */
                    I2CNumWritten++;

                    /* At the end? */
                    if (I2CNumWritten == I2CCurrentTRB.length) 
                    {
                        /* Yes - finish transfer and reset byte counter */
                        MC_I2C_STOP();
                        I2CNumWritten = 0;
                        I2CNextState = I2C_IDLE;
                        I2CStateChanged = true;
                    } 
                    else 
                    {
                        /* No - Check ACK received */
                        if (!MC_I2C_ACKReceived()) 
                        {
                            /* Tansfer failed */
                            I2CCurrentStatus = IO_I2C_MISSING_ACK;
                        }
                    }
                }
            else 
            {
                /* Not ready yet, wait to transmit */
                I2CCurrentStatus = IO_I2C_TX_NOT_RDY;
            }

            break;
    }
}

/* Function to be called from higher layers to perform a read operation */
void IO_I2C_read(uint8_t addr, uint8_t numBytes, uint8_t *pbuffer) 
{
    uint8_t readAddr;
    readAddr = ((addr << 1) + I2C_ADDR_READ_BIT);
    i2c_trb_S newTRB = IO_I2C_createTRB(readAddr, numBytes, pbuffer);
    IO_I2C_enqueueTRB(&newTRB);

}

/* Function to be called from higher layers to perform a write operation */
void IO_I2C_write(uint8_t addr, uint8_t numBytes, uint8_t *pbuffer) 
{
    uint8_t writeAddr = ((addr << 1) + I2C_ADDR_WRITE_BIT);
    i2c_trb_S newTRB = IO_I2C_createTRB(writeAddr, numBytes, pbuffer);
    IO_I2C_enqueueTRB(&newTRB);
}

/* Creates a transaction request block to encapsulate one I2C transaction */

/* Assumes the address is pre-adjusted for read and write operations*/
i2c_trb_S IO_I2C_createTRB(uint8_t addr, uint16_t numBytes, uint8_t *pbuffer) 
{
    i2c_trb_S newTRB;
    newTRB.address = addr;
    if (addr & 1) 
    {
        newTRB.requestType = I2C_READ_REQ;
    } else 
    {
        newTRB.requestType = I2C_WRITE_REQ;
    }
    newTRB.length = numBytes;
    newTRB.pbuffer = pbuffer;

    return newTRB;
}

/* Inserts 1 new Transaction Request Block to the end of the queue */
i2c_queue_status_E IO_I2C_enqueueTRB(i2c_trb_S *newTransaction)
{
    i2c_queue_status_E returnStatus;
    
    /* Can't enqueue into a full queue */
    if (I2CTxQueue.numInQueue == I2C_MAX_QSIZE)
    {
        returnStatus = IO_I2C_QUEUE_FULL;
    }
    /* Enqueue the transaction block and increment the front position */
    I2CTxQueue.TRBList[I2CTxQueue.frontPos] = *newTransaction;
    I2CTxQueue.frontPos++;
    I2CTxQueue.numInQueue++;

    if (I2CTxQueue.frontPos == I2C_MAX_QSIZE)
    {
        I2CTxQueue.frontPos = 0;
    }

    return returnStatus;
}

/* Dequeue 1 Transaction Request Block from the front of the queue */
i2c_queue_status_E IO_I2C_dequeueTRB()
{
    i2c_queue_status_E returnStatus;
    
    /* Can't dequeue from an empty queue */
    if (I2CTxQueue.numInQueue == 0) 
    {
        returnStatus = IO_I2C_QUEUE_EMPTY;
    }
    /*Dequeue the next transaction block and decrement the exit position */
    I2CCurrentTRB = I2CTxQueue.TRBList[I2CTxQueue.backPos];
    I2CTxQueue.backPos++;
    I2CTxQueue.numInQueue--;

    if (I2CTxQueue.backPos == I2C_MAX_QSIZE)
    {
        I2CTxQueue.backPos = 0;
    }

    return returnStatus;
}

/* Returns the current module status for error checking in higher layers */
io_i2c_status_E IO_I2C_getStatus() 
{
    return I2CCurrentStatus;
}

/* TEMPORARY FUNCTION FOR THE SAKE OF DEBUGGING*/
/* RETURNS THE CURRENT STATE OF THE STATE MACHINE*/
i2c_state_E IO_I2C_getState() 
{
    return I2CCurrentState;
}

