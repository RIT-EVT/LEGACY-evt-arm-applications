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
bool isMaster;
bool transmit;
bool dataRdy;
uint8_t baud_register_val;
uint8_t slave_address;

/* ===========================================================================================================================
 * Private module function declarations
 * ===========================================================================================================================
 */


/* ===========================================================================================================================
 *  Module function definitions
 * ===========================================================================================================================
 */       
int MC_I2C_Init()
{
    TRISC3 = 1;
    TRISC4 = 1;
    
    SSPCON1 = 0x0;
    SSPCON2 = 0x0;
    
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
    baud_register_val = 0x13;
    
    /*Initial slave address*/
    slave_address = 0x1C;
    
    /*Enable the MSSP and configure the SDA and SDL pins*/
    SSPCON1bits.SSPEN = 1;
}

int MC_I2C_SetBaud(uint16_t baud)
{
    /*TODO: Figure out what clock we're using and how it's set.*/
    return 0;
}

int MC_I2C_START()
{
    /*Make sure that last thing on the lines was a STOP*/
    if(SSPSTATbits.P != 1){
        /* Return an error code here to indicate that
         * We cannot START because the lines are not
         * inactive*/
        return -1;
    }
    
    /*Load the baud rate for the next transfer*/
    SSPADD = baud_register_val; /* this may need to be a line later*/
    /*MSSP Mode select as master*/
    /*clock = FOSC/(4 * (SSPADD + 1))*/
    SSPCON1bits.SSPM = 0x8;
    /*Send the START bit*/
    SSPCON2bits.SEN = 1;
    return 0;
}

int MC_I2C_reSTART()
{
    if (SSPCON1bits.SSPM != 0x8) {
        /* The SSP is not currently in mater mode, does not control
         * the line and thus cannot legally generate a repeated START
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
    if (SSPCON1bits.SSPM != 0x8) {
        /* The SSP is not currently in mater mode, does not control
         * the line and thus cannot legally generate a STOP condition.
         */
        return -1;
    }
    /* Generate STOP condition */
    SSPCON2bits.PEN = 1;
    /* Restore SSPADD to the slave address */
    SSPADD = slave_address;
    /* Return to 7-bit slave mode */
    SSPCON1bits.SSPM = 0x6;
    return 0;
}

int MC_I2C_ACK()
{
    /* TODO: check for whatever makes the PIC ready for an ACK/NACK */
    
    /*Set the MSSP to send an ACK*/
    SSPCON2bits.ACKDT = 0;

    /*Send the ACK bit*/
    SSPCON2bits.ACKEN = 1;
}

int MC_I2C_NACK()
{
    /* TODO: check for whatever makes the PIC ready for an ACK/NACK */
    
    /*Set the MSSP to send a NACK*/
    SSPCON2bits.ACKDT = 1;

    /*Send the NACK bit*/
    SSPCON2bits.ACKEN = 1;
}

int MC_I2C_Tx(uint8_t data)
{    
    /* Check that we are transmitting and the buffer is not full */
    if(transmit && !SSPSTATbits.BF) {
        SSPBUFbits.SSPBUF = data;
        return 0;
    }
    else {
    /* The buffer was full and you shouldn't have called this function */
        return -1;
    }
}

int MC_I2C_Rx(uint8_t *data)
{
    /* TODO: Add precondition checks */
    
    *data = SSPBUFbits.SSPBUF;
    return 0;
}