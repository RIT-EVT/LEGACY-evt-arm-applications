/*
 * File:    MC_UART.c
 * Created: 11/10/2016
*/

#include "MC_UART.h"
#include "MC_processor.h"

/* ========================================================================
 * Private Macro Definitions
 * ========================================================================
*/

/* Calculation of Byte in SPBRG Register. 
 * See Section 22.2 of PIC18F datasheet.
*/
/* High Speed Mode (BRGH == 1) */
#define CALC_SPBRG(baud, freq)       ((freq/(16*baud))-1)


/* Internal CPU Clock Frequency */
/* TEMPORARY: REMOVE WITH IMPLEMENTATION OF IO_SERIAL */
#ifndef FREQUENCY
#define FREQUENCY        (8000000)
#endif

/* Default Baud Rate for UART */
/* TEMPORARY: REMOVE WITH IMPLEMENTATION OF IO_SERIAL */
#ifndef UART_BAUDRATE
#define UART_BAUDRATE   (9600)
#endif

/* ========================================================================
 * Private Module Variables
 * ========================================================================
*/
/* Tracks the assigned baud rate as it can be difficult to determine
 * the approximate baud rate when the microcontroller clock can vary. */
MC_UART_BAUD_E baud_channel1 = MC_UART_BAUD_DEFAULT;
MC_UART_BAUD_E baud_channel2 = MC_UART_BAUD_DEFAULT;

/* ========================================================================
 * Module Function Definitions
 * ========================================================================
*/

/* Opens and configures a UART channel by setting the appropriate bits in
 * the special function registers. Currently supports two channels.
*/
void MC_UART_initUART(MC_UART_CHANNEL_E channel)
{

    /*MC_UART_setBaudRate(channel, UART_BAUDRATE);*/

    switch (channel)
    {
        case MC_UART_CHANNEL1:
        {
            /* Reset UART1 registers to POR state. */
            TXSTA1 = 0;
            RCSTA1 = 0;

            TXSTA1bits.BRGH = 1;  /* Allows higher baud rates. See Table 22-4. */
            TXSTA1bits.TXEN = 1;  /* Enable Transmitter. */
            RCSTA1bits.CREN = 1;  /* Enable Receiver. */
            RCSTA1bits.SPEN = 1;  /* Enable Serial Port. */
            TRISBbits.TRISB6 = 0; /* Set UART1_TX as Output. */
            TRISBbits.TRISB7 = 1; /* Set UART1_RX as Input. */

            break;
        }

        case MC_UART_CHANNEL2:
        {	
            /* Reset UART2 registers to POR state. */
            TXSTA2 = 0;
            RCSTA2 = 0;

            TXSTA2bits.BRGH = 1;  /* Allows higher baud rates. See Table 22-4. */
            TXSTA2bits.TXEN = 1;  /* Enable Transmitter. */
            RCSTA2bits.CREN = 1;  /* Enable Receiver. */
            RCSTA2bits.SPEN = 1;  /* Enable Serial Port. */
            TRISCbits.TRISC6 = 0; /* Set UART2_TX as Output. */
            TRISCbits.TRISC7 = 1; /* Set UART2_RX as Input. */

            break;
        }

        default:
        {
            /* Invalid channel. */
        }
    }

}

void MC_UART_closeUART(MC_UART_CHANNEL_E channel)
{
    switch (channel)
    {
        case MC_UART_CHANNEL1:
            /* Reset UART1 registers to POR state. */
            TXSTA1 = 0;
            RCSTA1 = 0;

            break;

        case MC_UART_CHANNEL2:
            /* Reset UART2 registers to POR state. */
            TXSTA2 = 0;
            RCSTA2 = 0;
            
            break;

        default:
            /* Invalid channel. */
            ;
    }
}
/* Sends a byte of data to the UART peripheral to be transmitted. If the
 * channel is set up for 9-bit mode, it will also set the additional bit.
*/
void MC_UART_writeData(MC_UART_CHANNEL_E channel, uint8_t data)
{
    switch (channel)
    {
        case MC_UART_CHANNEL1:
        {
            TXREG1 = data;
            break;
        }

        case MC_UART_CHANNEL2:
        {
            TXREG2 = data;
            break;
        }

        default:
        {
            /* Invalid channel. */
            break;
        }
    }

}

/* Reads data from the UART channel's hardware data buffer. */
uint8_t MC_UART_readData(MC_UART_CHANNEL_E channel)
{
    uint8_t data;

    switch (channel)
    {
        case MC_UART_CHANNEL1:
        {
            /* Received Data. */
            data = RCREG1;

            break;
        }

        case MC_UART_CHANNEL2:
        {
            /* Received Data. */
            data = RCREG2;

            break;
        }

        default:
        {
            /* Invalid channel. */
        }
    }

    return data; 
}

/* Checks the UART registers to determine if a byte of data has been
 * received.
*/
MC_UART_DATA_STATUS_E MC_UART_dataReady(MC_UART_CHANNEL_E channel)
{
    switch (channel)
    {
        case MC_UART_CHANNEL1:
        {
            if (PIR1bits.RC1IF)
            {
                if (RCSTA1bits.FERR)
                {
                    /* Frame Error */
                    return MC_UART_FRAME_ERROR;
                }
                if (RCSTA1bits.OERR)
                {
                    /* Overrun Error */
                    return MC_UART_OVERRUN_ERROR;
                }
                /* Data is Ready */
                return MC_UART_DATA_READY;
            }
            else
            {
                /* There is no Ready Data. */
                return MC_UART_NO_DATA;
            }
            break;
        }
        case MC_UART_CHANNEL2:
        {
            if (PIR3bits.RC2IF)
            {
                if (RCSTA2bits.FERR)
                {
                    /* Frame Error */
                    return MC_UART_FRAME_ERROR;
                }
                if (RCSTA2bits.OERR)
                {
                    /* Overrun Error */
                    return MC_UART_OVERRUN_ERROR;
                }
                /* Data is Ready */
                return MC_UART_DATA_READY;            
            }
            else
            {
                /* There is no Ready Data */
                return MC_UART_NO_DATA;
            }
            break;
        }
        default:
        {
            /* Invalid channel. */
        }
    }
}

/* Checks the UART channel's hardware register to determine if the channel is
 * busy transmitting or is idle.
*/
bool MC_UART_channelBusy(MC_UART_CHANNEL_E channel)
{
    switch (channel)
    {
        case MC_UART_CHANNEL1:
        {
            if (TXSTA1bits.TRMT) /* If Transmit Shift Register is Empty. */
            {
                return false; /* Channel is Idle. */
            }
            else
            {
                return true; /* Channel is Busy. */
            }
            break;
        }
        case MC_UART_CHANNEL2:
        {
            if (TXSTA2bits.TRMT) /* If Transmit Shift Register is Empty. */
            {
                return false; /* Channel is Idle. */
            }
            else
            {
                return true; /* Channel is Busy. */
            }
            break;
        }
        default:
        {
            /* Invalid channel. */
            break;
        }
    }
}

/* Checks whether a UART channel is currently open. */
bool MC_UART_isChannelOpen(MC_UART_CHANNEL_E channel)
{
    switch (channel)
    {
        case MC_UART_CHANNEL1:
        {
            if (RCSTA1bits.SPEN)
            {
                return true;
            }
            else
            {
                return false;
            }
            break;
        }
        case MC_UART_CHANNEL2:
        {
            if (RCSTA2bits.SPEN)
            {
                return true;
            }
            else
            {
                return false;
            }
            break;
        }
        default:
        {
            /* Invalid channel. */
            break;
        }
    }
}

/* Enables the interrupt trigger when a byte is transmitted on the
 * UART channel specified.
 */
void MC_UART_setTransmitInterrupt(MC_UART_CHANNEL_E channel, MC_UART_INTERRUPT_STATUS_E status)
{
    switch (channel)
    {
        case MC_UART_CHANNEL1:
        {
            PIE1bits.TX1IE = status;
            break;
        }
        case MC_UART_CHANNEL2:
        {
            PIE3bits.TX2IE = status;
            break;
        }
        default:
        {
            /* Invalid channel. */
        }
    }
}

/* Checks if the interrupt trigger for a transmission on a given UART channel
 * is set.
 */
MC_UART_INTERRUPT_STATUS_E MC_UART_getTransmitInterrupt(MC_UART_CHANNEL_E channel)
{
    switch (channel)
    {
        case MC_UART_CHANNEL1:
        {
            return PIE1bits.TX1IE;
            break;
        }
        case MC_UART_CHANNEL2:
        {
            return PIE3bits.TX2IE;
            break;
        }
        default:
        {
            /* Invalid channel. */
        }
    }
}

/* Enables/disabled the receive trigger when a byte is received on the UART
 * channel specified.
 */
void MC_UART_setReceiveInterrupt(MC_UART_CHANNEL_E channel, MC_UART_INTERRUPT_STATUS_E status)
{
    switch (channel)
    {
        case MC_UART_CHANNEL1:
        {
            PIE1bits.RC1IE = status;
            break;
        }
        case MC_UART_CHANNEL2:
        {
            PIE3bits.RC2IE = status;
            break;
        }
        default:
        {
            /* Invalid channel. */
        }
    }
}

/* Checks if the interrupt trigger for a received byte on a UART channel is
 * set.
 */
MC_UART_INTERRUPT_STATUS_E MC_UART_getReceiveInterrupt(MC_UART_CHANNEL_E channel)
{
    switch (channel)
    {
        case MC_UART_CHANNEL1:
        {
            return PIE1bits.RC1IE;
        }
        case MC_UART_CHANNEL2:
        {
            return PIE3bits.RC2IE;
        }
        default:
        {
            /* Invalid channel. */
        }
    }
}

/* Configures the baud rate for a UART channel. */
void MC_UART_setBaudRate(MC_UART_CHANNEL_E channel, MC_UART_BAUD_E baud)
{
    uint8_t spbrg;

    switch (baud)
    {
        case MC_UART_BAUD_9600:
        {
            spbrg = CALC_SPBRG(9600, FREQUENCY);
            break;
        }
        case MC_UART_BAUD_19200:
        {
            spbrg = CALC_SPBRG(19200, FREQUENCY);
            break;
        }
        case MC_UART_BAUD_38400:
        {
            spbrg = CALC_SPBRG(38400, FREQUENCY);
            break;
        }
        case MC_UART_BAUD_57600:
        {
            spbrg = CALC_SPBRG(57600, FREQUENCY);
            break;
        }
        case MC_UART_BAUD_115200:
        {
            spbrg = CALC_SPBRG(115200, FREQUENCY);
        }
        default:
        {
            break;
        }
    }

    switch (channel)
    {
        case MC_UART_CHANNEL1:
        {
            baud_channel1 = baud;
            SPBRG1 = spbrg;
            break;
        }
        case MC_UART_CHANNEL2:
        {
            baud_channel2 = baud;
            SPBRG2 = spbrg;
            break;
        }
        default:
        {
            /* Invalid channel. */
        }
    }
}

/* Gets the current baud rate for the UART channel. */
MC_UART_BAUD_E MC_UART_getBaudRate(MC_UART_CHANNEL_E channel)
{

    switch (channel)
    {
        case MC_UART_CHANNEL1:
        {
            return baud_channel1;
        }
        case MC_UART_CHANNEL2:
        {
            return baud_channel2;
        }
        default:
        {
            /* Invalid channel. */
        }
    }
}

/* Quick and dirty test for the functionality of the functions in this
 * module.
 */
void MC_UART_test()
{
    TRISA = 0x00; /* Set Port A pins to outputs. */
    PORTA = 0x00; /* Set all outputs to logic low. */

    MC_UART_initUART(MC_UART_CHANNEL1);
    

    PORTAbits.RA0 = 1; /* Init Checkpoint. */

    bool send_flag = false;
    

    while (send_flag == false)
    {
        MC_UART_writeData(MC_UART_CHANNEL1, '*');
        while (MC_UART_channelBusy(MC_UART_CHANNEL1))
        {
            send_flag = false;
        }
        send_flag = true;
    }

    PORTAbits.RA1 = 1; /* Write Data Checkpoint. */

    bool rx_flag = false;

    while (rx_flag == false)
    {
        if (MC_UART_dataReady(MC_UART_CHANNEL1))
        {
            uint8_t data = MC_UART_readData(MC_UART_CHANNEL1);
            if (data == '*')
            {
                PORTAbits.RA2 = 1; /* Read Data Checkpoint. */
            }
            rx_flag = true;
        }
    }

    while (!MC_UART_getTransmitInterrupt(MC_UART_CHANNEL1))
    {
        MC_UART_setTransmitInterrupt(MC_UART_CHANNEL1, MC_UART_INTERRUPT_ENABLED);
    }

    PORTAbits.RA3 = 1; /* TX Interrupt Checkpoint. */

    while (!MC_UART_getReceiveInterrupt(MC_UART_CHANNEL1))
    {
        MC_UART_setReceiveInterrupt(MC_UART_CHANNEL1, MC_UART_INTERRUPT_ENABLED);
    }

    PORTAbits.RA1 = 0; /* RX Interrupt Checkpoint. */

    TRISC = 0x00; /* Set Port C bits to output. */
    PORTC = 0x00; /* Port C to logic low. */

    uint16_t test_baud1 = MC_UART_getBaudRate(MC_UART_CHANNEL1);
    uint8_t test_spbrg1 = CALC_SPBRG(test_baud1, FREQUENCY);
    PORTC = test_spbrg1; /* Should be 0b00110011 */

    MC_UART_writeData(MC_UART_CHANNEL1, test_spbrg1);

    MC_UART_setBaudRate(MC_UART_CHANNEL1, 2*UART_BAUDRATE);

    uint16_t test_baud2 = MC_UART_getBaudRate(MC_UART_CHANNEL1);
    uint8_t test_spbrg2 = CALC_SPBRG(test_baud2, FREQUENCY);
    PORTC = test_spbrg2; /* Should be 0b00011001 */

}