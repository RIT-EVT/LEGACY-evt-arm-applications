/*
 * File:    I2C.c
 * Author:  Braeden Morrison <bjm4184@rit.edu>
 * 			John Jenco		 <jcj6110@rit.edu>
 * Date:    11/3/16
 */

#include "IO_I2C.h"

bool stateChanged = False;
IO_I2C_STATE currentState;
IO_I2C_STATE nextState;

/* IO_I2C_Init
 *
 * This function initializes the virtual registers used
 * by the IO_I2C module.
 */
int IO_I2C_Init()
{
    return 0;
}

/* IO_I2C_Read
 * 
 * A function that stages a single master I2C
 * read event, including the creation of the 8-bit slave
 * address from the 7-bit address, the transmission of
 * the 8-bit I2C address, and the reading of up to len
 * bytes of data.
 *
 * Precondition:
 *  IO_I2C_Init() must have already been called.
 *
 * Parameters:
 *  addr    - seven bit I2C address of slave device.
 *  buf     - memory buffer to store the data read in.
 *  len     - the number of bytes to read from the slave.
 *
 * Return:
 *  An error code that describes whether the I2C
 *  transmission was completed successfully or experienced
 *  an error.
 */
int IO_I2C_Read(uint8_t addr, void *buf, uint16_t len)
{
    /* Perform check the status register to make sure that
     * no other transfers going on and that it is okay to 
     * request a new transfer.
     */

    /*Store the address in the address virtual register*/
    addr <<= 1;
    addr += 1;
    /* *((uint8_t *) IO_I2C_VAddr) = addr; */

    /* Consider making some calls into the MC layer here in order to 
     * request a START condition and the transmission of addr.
     */

    /*Store the pointer to the buffer in the buffer virtual register*/
    /* *((uint8_t *) IO_I2C_VBuff) = buf; */

    /*Store the transfer length in the length virtual register*/
    /* *((uint16_t *) IO_I2C_VLen) = Len; */

    /* Modify the status that is currently in the virtual status register*/
    /*TODO: Determine status register format and set the transfer
     *      pending bit here so that state machine function will
     *      know to perform a transfer. Also set flags to make sure
     *      that no other code can request a transfer.
     */
    return 0;
}

/* IO_I2C_Write
 * 
 * A function that stages a single master I2C
 * write event, including the creation of the 8-bit slave
 * address from the 7-bit address, the transmission of
 * the 8-bit I2C address, and the transmission of up to len
 * bytes of data.
 *
 * Parameters:
 *  addr    - seven bit I2C address of slave device.
 *  buf     - memory buffer that containst the data to write.
 *  len     - the number of bytes to read from the slave.
 *
 * Return:
 *  An error code that describes whether the I2C
 *  transmission was completed successfully or experienced
 *  an error.
 */
int IO_I2C_Write(uint8_t addr, void *buf, uint16_t len)
{

    /* Perform check the status register to make sure that
     * no other transfers going on and that it is okay to 
     * request a new transfer.
     */

    /*Store the address in the address virtual register*/
    addr <<= 1;
    // *((uint8_t *) IO_I2C_VAddr) = addr;

    /* Consider making some calls into the MC layer here in order to 
     * request a START condition and the transmission of addr.
     */

    /*Store the pointer to the buffer in the buffer virtual register*/
    // *((uint8_t *) IO_I2C_VBuff) = buf;

    /*Store the transfer length in the length virtual register*/
    // *((uint16_t *) IO_I2C_VLen) = Len;

    /* Modify the status that is currently in the virtual status register*/
    /*TODO: Determine status register format and set the transfer
     *      pending bit here so that state machine function will
     *      know to perform a transfer. Also set flags to make sure
     *      that no other code can request a transfer.
     */
    return 0;
}

void IO_I2C_stateMachine()
{
    if (stateChanged)
    {
        stateChanged = False;
    }

    // Tasks related to current state
    IO_I2C_processState();

    if (stateChanged)
    {
        IO_I2C_exitState();
    }


}

void IO_I2C_processState()
{
    // Periodic tasks necessary for completion of each state
    switch (currentState)
    {
        case IO_I2C_INITIALIZE:
            IO_I2C_init();
            break;
        case IO_I2C_IDLE:
            // Nothing to do here?
            break;
        case IO_I2C_DEQUEUE_TRB:
            // Dequeue the TRB
            // Generate the START condition
            // Transmit the address
            break;

        case IO_I2C_CHECK_TX_ACK:
            // Check if Tx is complete
            // Check if ACK was received
            // Check if TRB is a write
            // Yes - Transmit first byte
            // No - Read mode
            break;

        case IO_I2C_TRANSFER_READ:
            // Check if Rx is complete
            // Store the byte that was read
            // Increment number read
            // At the end?
            // Yes - Finish transfer
            // No - Generate ACK
            break;

        case IO_I2C_TRANSFER_WRITE:
            // Check if Tx is complete
            // Increment number wrote
            // At the end?
            // Yes - finish transfer
            // No - Check ACK received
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
        case IO_I2C_DEQUEUE_TRB:

        case IO_I2C_CHECK_TX_ACK:

        case IO_I2C_TRANSFER_READ:

        case IO_I2C_TRANSFER_WRITE:

        default:
            break;
    }


}

void IO_I2C_init()
{

}




