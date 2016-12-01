/*
 * File:    MC_I2C.h
 * Author:  Braeden Morrison <bjm4184@rit.edu>
 * Date:    11/4/16
 */

#ifndef MC_I2C_H
#define MC_I2C_H
#include "MC.h"

/* Initializes the hardware for I2C.
 *
 * Returns:
 *  +   An error code based on the success of the initialization.
 *
 * Preconditions:
 *
 */
int MC_I2C_Init();

/* Sets the baud rate for the next I2C transmission.
 *
 * Parameters:
 *  baud - The desired frequency for I2C transmission in KHz.
 *          The actual baud rate will be the highest baud rate
 *          supported by the hardware that is lower than the
 *          specified baud rate.
 *
 * Postconditions:
 *  +   The virtual register for the baud rate is loaded with an appropriate
 *      value and the new baud rate will go into effect with the start
 *      of the next transmission.
 */
int MC_I2C_SetBaud(uint16_t baud);

/* Function for starting an I2C transfer.
 * 
 * Generates a START bit, asserting the PIC as the master of the I2C
 * bus. 
 *
 * Return:
 *  +   An error code indicating the success of the operation.
 *
 * Preconditions:
 *  +   The last bit sent on the I2C lines was a STOP bit,
 *      indicating that the bus currently has no master.
 */
int MC_I2C_START();

/* Function for initiating an I2C repeated START sequence.
 * 
 * Generates a repeated START condition, indicating the PIC
 * will be retaining control of the I2C lines.
 *
 * Return:
 *  +   An error code indicating the success of the operation.
 *
 * Preconditions:
 *  +   The PIC is the current master of the bus and has just
 *      completed a I2C transfer.
 */
int MC_I2C_reSTART();

/* Function for sending an I2C STOP bit and relinquishing
 * control of the bus. Causes the PIC to transition from
 * master mode to slave mode.
 *
 * Return:
 *  +   An error code indicating the success of the operation.
 *
 * Preconditions:
 *  +   The PIC is the master of the bus and has just finished an I2C transfer.  
 *
 * Postconditions:
 *  +   The PIC has relinquished ownership of the I2C bus.
 *  +   The PIC is in slave mode with a 7-bit slave address.
 */
int MC_I2C_STOP();

/* Sends an ACK on the I2C line, indicating that the PIC has successfully
 * received a byte of data.
 *
 * Return:
 *  +   An error code indicating the success of the operation
 *
 * Preconditions:
 *  +   An I2C receive has ended and the program has read the result from
 *      the data register.
 *
 */
int MC_I2C_ACK();

/*Function that sends a NACK on the I2C line,
 * indicating a failure to receive a byte of
 * data.
 *
 * Return:
 *  +   An error code indicating the success of the operation
 *
 * Preconditions:
 *  +   An I2C receive has ended and the program has read the result from
 *      the data register.
 */
int MC_I2C_NACK();

/* Begins the transmission of a single byte of data
 * on the I2C bus.
 * 
 * Parameter:
 * data - The byte to send over the I2C bus.
 *
 * Return:
 *  +   An error code indicating the success of the operation.
 *
 * Precondition:
 *  +   The I2C data register is empty (either the previous data Tx has
 *      completed or the result of the previous Rx has been read).
 */
int MC_I2C_Tx(uint8_t);

/* Reads a single byte from the I2C buffer in the PIC.
 *
 * Return:
 *  +   The byte stored in the SSPBUF register on the PIC.
 *
 * Preconditions:
 *  +   The PIC has I2C Rx enabled (RCEN in SSPCON2 is set).
 *  +   An I2C Rx has completed and the data register is full.
 */
int MC_I2C_Rx(uint8_t *data);

#endif
