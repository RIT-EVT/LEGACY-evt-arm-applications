/*
 * File:    IO_I2C.h
 * Date:    12/30/16
 */

#ifndef IO_I2C_H
#define IO_I2C_H

#include<xc.h>
#include "EVT_std_includes.h"

/* =============================================================================
 * Public Enumerated type definitions
 * =============================================================================
 */

/* Return status for higher layers using the I2C protocol */
typedef enum io_i2c_status_E
{
    IO_I2C_MISSING_ACK = -1,
    IO_I2C_IDLE = 0,
    IO_I2C_NOT_IDLE = 1

} io_i2c_status_E;

/* =============================================================================
 * Public Structure definitions
 * =============================================================================
 */

/* =============================================================================
 * Public function declarations
 * =============================================================================
 */

/* Name:
 *      io_i2c_init
 * Parameters:
 *      NONE
 * Returns:
 *      VOID
 * Description
 *      Initialize the IO layer of the I2C protocol. Sets baud rate
 *      and initializes local variables and the FIFO queue.
 */
void io_i2c_init();

/* Name:
 *      io_i2c_stateMachine
 * Parameters:
 *      NONE
 * Returns:
 *      VOID
 * Description
 *      Function to be called by higher layers to complete
 *      one full iteration of the I2C state machine. If there are
 *      pending data transfers, one transfer will take place per
 *      iteration of the state machine
 */
void io_i2c_stateMachine();

/* Name:
 *      io_i2c_read
 * Parameters:
 *      addr: UNSHIFTED I2C address of slave device to be read from
 *      numBytes: Desired number of bytes to be read from slave
 *      *pbuffer: Pointer to a byte array that stores the read data
 * Returns:
 *      VOID
 * Description:
 *      Shifts the given address and sets the first bit to a 1, indicating
 *      a read as per the I2C protocol. Successively calls io_i2c_createTRB()
 *      and io_i2c_enqueueTRB() to create a new transaction block and place it
 *      on the active queue of pending data transmissions.
 */
void io_i2c_read(uint8_t addr, uint8_t numBytes, uint8_t *pbuffer);

/* Name:
 *      io_i2c_write
 * Parameters:
 *      addr: UNSHIFTED I2C address of slave device to be written to
 *      numBytes: Desired number of bytes to be written to slave
 *      *pbuffer: Pointer to a byte array that stores the write data
 * Returns:
 *      VOID
 * Description:
 *      Shifts the given address and sets the first bit to a 0, indicating
 *      a write as per the I2C protocol. Successively calls io_i2c_createTRB()
 *      and io_i2c_enqueueTRB() to create a new transaction block and place it
 *      on the active queue of pending data transmissions.
 */
void io_i2c_write(uint8_t addr, uint8_t numBytes, uint8_t *pbuffer);

/* Name:
 *      io_i2c_getStatus
 * Parameters:
 *      NONE
 * Returns:
 *      io_i2c_status_E: Current status of the I2C state machine
 * Description
 *      Used for error checking purposes to examine the current status
 *      of the I2C state machine
 */
io_i2c_status_E io_i2c_getStatus();

#endif
