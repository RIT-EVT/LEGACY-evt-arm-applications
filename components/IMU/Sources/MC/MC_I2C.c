/*
 * File:    MC_I2C.c
 * Author:  Braeden Morrison <bjm4184@rit.edu>
 * Date:    11/4/16
 */

#include "MC_I2C.h"

/* =============================================================================
 * Public Enumerated type definitions
 * =============================================================================
 */

/* ===========================================================================================================================
 * Private module variables
 * ===========================================================================================================================
 */
bool I2CTransmit;
uint8_t I2CBaudRegisterVal;
uint8_t I2CSlaveAddress;

/* ===========================================================================================================================
 * Private module function declarations
 * ===========================================================================================================================
 */

/* ===========================================================================================================================
 *  Module function definitions
 * ===========================================================================================================================
 */

/* Initializes the MSSP for I2C communications. */
int MC_I2C_Init()
{
    /*Set the direction of the SDA and SCL pins*/
    TRISC3 = 1;
    TRISC4 = 1;

    /*Set the config registers to 0 so that we can set the bits we want
     * while keeping the others clear.
     */
    SSPCON1 = 0x0;
    SSPCON2 = 0x0;

    /*Disable and clear interrupts from the MSSP*/
    PIE1bits.SSPIE = 0;
    PIR1bits.SSPIF = 0;

    /*Disable slew rate control*/
    SSPSTATbits.SMP = 1;

    /*Disable SMBus specific inputs*/
    SSPSTATbits.CKE = 0;

    /*Default to 7-bit address slave mode*/
    SSPCON1bits.SSPM = 0x6;

    /*Assumes an FOSC of 8MHz
     *Should *hopefully* produce data frequency of 100KHz*/
    I2CBaudRegisterVal = 0x13;

    /*Initial slave address*/
    I2CSlaveAddress = 0x1C;

    /*Enable the MSSP and configure the SDA and SDL pins*/
    SSPCON1bits.SSPEN = 1;
}

/* The MSSP cannot generate arbitrary baud rates and so the baud gets
 * rounded down to the next highest baud.*/
int MC_I2C_SetBaud(uint16_t baud)
{
    /*TODO: Figure out what clock we're using and perform the calculations
     *      required to convert our desired baud rate into an appropriate
     *      value for the SSPADD register.
     */
    return 0;
}

/* Sets the MSSP to master transmit mode and generates a START bit. 
 * Requires that the P bit in the SSPSTAT register is set, indicating
 * the last thing sent on the bus was a STOP bit.*/
int MC_I2C_START()
{
    /*Make sure that last thing on the lines was a STOP */
    if (SSPSTATbits.P != 1)
    {
        /* Return an error code here to indicate that
         * We cannot START because the lines are not
         * inactive*/
        return -1;
    }

    /*Load the baud rate for the next transfer*/
    SSPADD = I2CBaudRegisterVal; /* this may need to be a line later*/
    
    /*MSSP Mode select as master*/
    /*clock = FOSC/(4 * (SSPADD + 1))*/
    SSPCON1bits.SSPM = 0x8;
    /*Send the START bit*/
    SSPCON2bits.SEN = 1;
    return 0;
}

int MC_I2C_reSTART()
{
    if (SSPCON1bits.SSPM != 0x8)
    {
        /* The SSP is not currently in master mode, does not control
         * the bus and thus cannot legally generate a repeated START
         * condition.
         */
        return -1;
    }
    /*Set the condition for a repeated start*/
    SSPCON2bits.RSEN = 1;
    return 0;
}

int MC_I2C_STOP()
{
    if (SSPCON1bits.SSPM != 0x8)
    {
        /* The SSP is not currently in mater mode, does not control
         * the bus and thus cannot legally generate a STOP condition.
         */
        return -1;
    }
    /* Generate STOP condition */
    SSPCON2bits.PEN = 1;
    /* Restore SSPADD to the slave address */
    SSPADD = I2CSlaveAddress;
    /* Return to 7-bit slave mode */
    SSPCON1bits.SSPM = 0x6;
    return 0;
}

int MC_I2C_ACK()
{
    /*TODO: Add checks to ensure that a receive has completed and that the
     *      Buffer Full (BF) flag in SSPSTAT is clear indicating that the 
     *      results of the receive have been read.
     */

    /*Set the MSSP to send an ACK*/
    SSPCON2bits.ACKDT = 0;

    /*Send the ACK bit*/
    SSPCON2bits.ACKEN = 1;
}

int MC_I2C_NACK()
{
    /*TODO: Add checks to ensure that a receive has completed and that the
     *      Buffer Full (BF) flag in SSPSTAT is clear indicating that the 
     *      results of the receive have been read.
     */
    
    /*Set the MSSP to send a NACK*/
    SSPCON2bits.ACKDT = 1;

    /*Send the NACK bit*/
    SSPCON2bits.ACKEN = 1;
}

int MC_I2C_Tx(uint8_t data)
{
    /* Check that we are transmitting and the buffer is not full */
    if (I2CTransmit && !SSPSTATbits.BF)
    {
        SSPBUFbits.SSPBUF = data;
        return 0;
    } else
    {
        /* The buffer was full or the PIC wasn't set to perform a transmit. */
        return -1;
    }
}

int MC_I2C_Rx(uint8_t *data)
{
    /* TODO: Check to make sure RCEN is set in SSPCON2, the PIC is not doing
     *       a transmit, and the BF flag in SSPSTAT is set.
     */

    *data = SSPBUFbits.SSPBUF;
    return 0;
}