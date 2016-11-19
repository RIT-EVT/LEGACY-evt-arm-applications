/*
 * File:    MC_I2C.h
 * Author:  Braeden Morrison <bjm4184@rit.edu>
 * Date:    11/4/16
 */

#ifndef MC_I2C_H
#define MC_I2C_H
#include "MC.h"

/* Initializes the MSSP for I2C communications.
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
 *
 * Postconditions:
 *  +   The virtual register for the baud rate is loaded with
 *      the next transmission rate.
 */
int MC_I2C_SetBaud(uint16_t baud);

/* Function for starting an I2C transfer.
 * 
 * Sets the MSSP to be in master mode and generates a START
 * bit, which declares makes the PIC the master of the I2C
 * bus. 
 *
 * Return:
 *  +   An error code indicating the success of the operation.
 *
 * Preconditions:
 *  +   The last bit sent on the I2C lines was a STOP bit,
 *      indicating that the bus currently has no master.
 *      This is indicated by the P bit in the SSPSTAT register.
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
 *  +   The MSSP is in master I2C mode, as indicated by the
 *      value of SSPM in SSPCON1 and the PIC is the current
 *      master of the I2C bus.
 *
 * Postconditions:
 *  +   The PIC retains ownership of the I2C bus
 */
int MC_I2C_reSTART();

/* Function for ending a STOP I2C sequencing and relinquishing
 * control of the bus.
 * 
 * Generates a STOP bit and initiates the MSSP's transition
 * out of I2C master mode.
 *
 * Return:
 *  +   An error code indicating the success of the operation.
 *
 * Preconditions:
 *  +   The MSSP is in master I2C mode, as indicated by the
 *      value of SSPM in SSPCON1 and the PIC is the current
 *      master of the I2C bus.  
 *
 * Postconditions:
 *  +   The PIC has relinquished ownership of the I2C bus.
 *  +   The MSSP has transfered from I2C master mode to 7-bit
 *      address slave mode.
 */
int MC_I2C_STOP();

/*Function that sends an ACK on the I2C line,
 * indicating the successful receipt of a byte of
 * data.
 *
 * Return:
 *  +   An error code indicating the success of the operation
 *
 * Preconditions:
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
 *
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
 *
 * Postcondition:
 *  +   The data register has been loaded with the 'data' byte
 *      and will begin sending it whenever the PIC does that sort
 *      of thing.
 */
int MC_I2C_Tx(uint8_t);

/* Reads a single byte from the I2C buffer in the PIC.
 *
 * Return:
 *  +   The byte stored in the SSPBUF register on the PIC.
 *
 * Preconditions:
 *  +   The PIC is in Receive mode (RCEN in SSPCON2 is set).
 *  +   The BF flag is set in the SSPSTAT register
 */
int MC_I2C_Rx(uint8_t *data);

#endif
