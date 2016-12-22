/*
 * File:    MC_I2C.c
 * Date:    11/4/16
 */

#include "MC_I2C.h"
#include "IO_timer.h"

/* =============================================================================
 * Private Module constant definitions
 * =============================================================================
 */
#define SSPM_I2C_7Bit_SLAVE     (0x06)
#define SSPM_I2C_MASTER         (0x08)

/*Assumes an FOSC of 8MHz
 *Should *hopefully* produce data frequency of 100KHz*/
#define BAUD_REGISTER_100KHZ    (0x13)

/* ===========================================================================================================================
 * Private module variables
 * ===========================================================================================================================
 */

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
void MC_I2C_Init()
{
    /*Set the direction of the SDA pin*/
    TRISC3 = 1;
    /*Set the direction of the SCL pin*/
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
    SSPCON1bits.SSPM = SSPM_I2C_7BIT_SLAVE;

    /*Load an initial value for the baud register*/
    I2CBaudRegisterVal = BAUD_REGISTER_100KHZ;

    /*Initial slave address*/
    I2CSlaveAddress = MC_I2C_DEFAULT_SLAVE_ADDRESS;
    
    /*Enable the MSSP and configure the SDA and SDL pins*/
    SSPCON1bits.SSPEN = 1;
}

MC_I2C_BAUD_E MC_I2C_SetBaud(MC_I2C_BAUD_E baud)
{
    /*TODO: Get this puppy working as advertised. */
    
    I2CBaudRegisterVal = BAUD_REGISTER_100KHZ;

    return MC_I2C_100KHz;
}

/* Sets the MSSP to master transmit mode and generates a START bit. 
 * Requires that the P bit in the SSPSTAT register is set, indicating
 * the last thing sent on the bus was a STOP bit.*/
void MC_I2C_START()
{
    /*Load the baud rate for the next transfer*/
    SSPADD = I2CBaudRegisterVal; /* this may need to be a line later*/
    
    /*MSSP Mode select as master*/
    /*clock = FOSC/(4 * (SSPADD + 1))*/
    SSPCON1bits.SSPM = SSPM_I2C_MASTER;

    /*Send the START bit*/
    SSPCON2bits.SEN = 1;
    
    while (SSPCON2bits.SEN) 
    {
        ; /* Wait for the START condition to finish. */
    }
    return 0;
}

void MC_I2C_reSTART()
{
    /*Set the condition for a repeated start*/
    SSPCON2bits.RSEN = 1;
    while (SSPCON2bits.RSEN)
    {
        ; /* Wait for repeated START condition to finish. */
    }
}

void MC_I2C_STOP()
{
    /* Generate STOP condition */
    SSPCON2bits.PEN = 1;
    while (SSPCON2bits.PEN)
    {
        ; /* Wait for STOP condition to finish */
    }
    
    /* Restore SSPADD to the slave address */
    SSPADD = I2CSlaveAddress;
    /* Return to 7-bit slave mode */
    SSPCON1bits.SSPM = SSPM_I2C_7BIT_SLAVE;
}

void MC_I2C_ACK()
{
    /*Set the MSSP to send an ACK*/
    SSPCON2bits.ACKDT = 0;

    /*Send the ACK bit*/
    SSPCON2bits.ACKEN = 1;
    while (SSPCON2bits.ACKEN)
    {
        ; /* Wait for the ACK to finish */
    }
}

void MC_I2C_NACK()
{
    /*Set the MSSP to send a NACK*/
    SSPCON2bits.ACKDT = 1;

    /*Send the NACK bit*/
    SSPCON2bits.ACKEN = 1;
    while (SSPCON2bits.ACKEN) 
    {
        ; /* Wait for the NACK to finish. */
    }
}

int MC_I2C_Tx(uint8_t data)
{
    /* Write to the SSP data buffer */
    SSPBUFbits.SSPBUF = data;

    /* Check to see if a write collision occured. */
    if (SSPCON1bits.WCOL)
    {
        return -1;
    }

    return 0;
}

uint8_t MC_I2C_Rx()
{
    /* Read from the SSP data buffer */
    return SSPBUFbits.SSPBUF;
}

bool MC_I2C_TxRdy()
{
    /* Check that the SSP data buffer is empty */
    return (bool) !(SSPSTATbits.BF);
}

bool MC_I2C_RxRdy()
{
    /* Check that the SSP data buffer is full */
    return (bool) SSPSTATbits.BF;
}

bool MC_I2C_TxComplete()
{
    /* See if we're in master mode */
    if (SSPCON1.SSPM == SSPM_I2C_MASTER)
    {
        /* If we're in master mode we just need to check the BF flag. */
        return (bool) !(SSPSTATbits.BF);
    }

    /* Currently only master mode is supported. */

    else
    {
        /* This mode is invalid or not supported. */
        return false;
    }
}

bool MC_I2C_AckReceived()
{
    return (bool) !(SSPCON2bits.ACKSTAT);
}

void MC_I2C_RxEnable()
{
    /* Enables the Receiver for a single byte */
    SSPCON2.RCEN = 1;
}

void MC_I2C_TxEnable()
{
    /* The PIC doesn't require you to enable Tx. Only Rx. */
    return;
}

bool MC_I2C_IsIdle()
{
    /* Checks that the I2C module is not in the process of
     *  +   an ACK/NACK
     *  +   a receive
     *  +   a STOP condition
     *  +   a repeated START condition
     *  +   a START condition
     *  +   a transmit
     */
    return (bool) !((SSPCON2 & 0x1F) || (SSPSTATbits.R_W))
}

bool MC_I2C_IsMaster()
{
    return (bool) (SSPCON1bits.SSPM == SSPM_I2C_MASTER);
}
