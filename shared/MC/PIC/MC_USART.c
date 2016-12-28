/*
 * File:    MC_USART.c
 * Created: 11/10/2016
*/

#include "MC_USART.h"

/* ========================================================================
 * Private Macro Definitions
 * ========================================================================
*/

/* Calculation of Byte in SPBRG Register. 
 * See Section 18.3 of PIC18F datasheet.
*/
#define CALC_SPBRG(baud, freq)       ((((freq)/(baud))/16)-1)

/* Internal CPU Clock Frequency */
/* TEMPORARY: REMOVE WITH IMPLEMENTATION OF IO_SERIAL */
#ifndef FREQUENCY
#define FREQUENCY        (8000000)
#endif

/* Default Baud Rate for USART */
/* TEMPORARY: REMOVE WITH IMPLEMENTATION OF IO_SERIAL */
#ifndef USART_BAUDRATE
#define USART_BAUDRATE   (9600)
#endif

/* ========================================================================
 * Module Function Definitions
 * ========================================================================
*/

/* Opens and configures a USART channel by setting the appropriate bits in
 * the special function registers. Currently supports two channels.
*/
void MC_USART_openUSART(MC_USART_CHANNEL_E channel, uint8_t config)
{

    /* Calculation of value to go into SPBRG special function register. */
    const uint8_t spbrg = CALC_SPBRG(USART_BAUDRATE, FREQUENCY);

    switch (channel)
    {
        case MC_USART_CHANNEL1:
        {
            /* Reset USART1 registers to POR state. */
            TXSTA1 = 0;
            RCSTA1 = 0;

            if (config & 0x01)
            {
                /* Enables Synchronous Mode. */
                TXSTA1bits.SYNC = 1;
            }

            if (config & 0x02)
            {
                /* Enables 9-Bit Mode. */
                TXSTA1bits.TX9 = 1;
                RCSTA1bits.RX9 = 1;
            }

            if (config & 0x04)
            {
                /* Enables Master Mode (Requires Synchronous Mode) */
                TXSTA1bits.CSRC = 1;
            }

            if (config & 0x08)
            {
                /* Enables Continuous Reception. */
                RCSTA1bits.CREN = 1;
            }
            else
            {
                /* Enables Single Reception. */
                RCSTA1bits.SREN = 1;
            }

            if (config & 0x10)
            {
                /* High Speed Baud Rate Select. */
                /* Unused in Asynchronous Mode. */
                TXSTA1bits.BRGH = 1;
            }
            else
            {
                /* Low Speed Baud Rate Select. */
                /* Unused in Asynchronous Mode. */
                TXSTA1bits.BRGH = 0;
            }

            if (config & 0x40)
            {	
                /* Enables Interrupt Trigger on Receipt. */
                PIE1bits.RC1IE = 1;
            }
            else
            {
                /* Disables Interrupt Trigger on Receipt. */
                PIE1bits.RC1IE = 0;
            }

            if (config & 0x80)
            {
                /* Enables Interrupt Trigger on Transmit. */
                PIE1bits.TX1IE = 1;
            }
            else
            {
                /* Disables Interrupt Trigger on Transmit. */
                PIE1bits.TX1IE = 0;
            }

            SPBRG1 = spbrg;	        /* Write Baud Rate to SPBRG. */

            TXSTA1bits.TXEN = 1;    /* Enable Transmitter. */
            RCSTA1bits.SPEN = 1;    /* Enable Serial Port. */
            TRISBbits.TRISB6 = 0;   /* Set USART1_RX as Output. */
            TRISBbits.TRISB7 = 1;   /* Set USART1_TX as Input. */

            if (TXSTA1bits.SYNC && !TXSTA1bits.CSRC)
            {
                /* For Synchronous Slave Mode, Set USART1_RX as Input. */
                TRISBbits.TRISB6 = 1;
            }
            break;
        }

        case MC_USART_CHANNEL2:
        {	
            /* Reset USART2 registers to POR state. */
            TXSTA2 = 0;
            RCSTA2 = 0;

            if (config & 0x01)
            {
                /* Enables Synchronous Mode. */
                TXSTA2bits.SYNC = 1;
            }

            if (config & 0x02)
            {
                /* Enables 9-Bit Mode. */
                TXSTA2bits.TX9 = 1;
                RCSTA2bits.RX9 = 1;
            }

            if (config & 0x04)
            {
                /* Enables Master Mode (Requires Synchronous Mode) */
                TXSTA2bits.CSRC = 1;
            }

            if (config & 0x08)
            {
                /* Enables Continuous Reception. */
                RCSTA2bits.CREN = 1;
            }
            else
            {
                /* Enables Single Reception. */
                RCSTA2bits.SREN = 1;
            }

            if (config & 0x10)
            {
                /* High Speed Baud Rate Select. */
                /* Unused in Asynchronous Mode. */
                TXSTA2bits.BRGH = 1;
            }
            else
            {
                /* Low Speed Baud Rate Select. */
                /* Unused in Asynchronous Mode. */
                TXSTA2bits.BRGH = 0;
            }

            if (config & 0x40)
            {	
                /* Enables Interrupt Trigger on Receipt. */
                PIE3bits.RC2IE = 1;
            }
            else
            {
                /* Disables Interrupt Trigger on Receipt. */
                PIE3bits.RC2IE = 0;
            }

            if (config & 0x80)
            {
                /* Enables Interrupt Trigger on Transmit. */
                PIE3bits.TX2IE = 1;
            }
            else
            {
                /* Disables Interrupt Trigger on Transmit. */
                PIE3bits.TX2IE = 0;
            }

            SPBRG2 = spbrg;	        /* Write Baud Rate to SPBRG. */

            TXSTA2bits.TXEN = 1;    /* Enable Transmitter. */
            RCSTA2bits.SPEN = 1;    /* Enable Serial Port. */
            TRISCbits.TRISC6 = 0;   /* Set USART2_RX as Output. */
            TRISCbits.TRISC7 = 1;   /* Set USART2_TX as Input. */

            if (TXSTA2bits.SYNC && !TXSTA2bits.CSRC)
            {
                /* For Synchronous Slave Mode, Set USART2_RX as Input. */
                TRISCbits.TRISC6 = 1;
            }
            break;
        }

        default:
        {
            /* Channel specified incorrectly. */
        }
    }

}

/* Sends a byte of data to the USART peripheral to be transmitted. If the
 * channel is set up for 9-bit mode, it will also set the additional bit.
*/
void MC_USART_writeData(MC_USART_CHANNEL_E channel, uint8_t data)
{
    switch (channel)
    {
        case MC_USART_CHANNEL1:
        {
            TXREG1 = data;
            break;
        }

        case MC_USART_CHANNEL2:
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

/* Reads data from the USART channel's hardware data buffer. 
 *
 * TODO: Figure out how errors should be done here. Leaning towards an enum
 *       just for different error types, however this contrasts directly with
 *       the direction we just decided on. My initial version returned the data
 *       but that allows no error resolution at all. Open to opinions here...
 */
uint8_t MC_USART_readData(MC_USART_CHANNEL_E channel)
{
    uint8_t data;

    switch (channel)
    {
        case MC_USART_CHANNEL1:
        {
            /* Received Data. */
            data = RCREG1;

            /* Frame Error? */
            if (RCSTA1bits.FERR)
            {
                return -1;
            }

            /* Overrun Error? */
            if (RCSTA1bits.OERR)
            {
                return -1;
            }
            break;
        }

        case MC_USART_CHANNEL2:
        {
            /* Received Data. */
            *data = RCREG2;

            /* Frame Error? */
            if (RCSTA2bits.FERR)
            {
                return -1;
            }

            /* Overrun Error? */
            if (RCSTA2bits.OERR)
            {
                return -1;
            }
            break;
        }

        default:
        {
            /* Invalid channel. */
        }
    }

    return data; 
}

/* Checks the USART registers to determine if a byte of data has been
 * received.
*/
int8_t MC_USART_dataReady(MC_USART_CHANNEL_E channel)
{
    switch (channel)
    {
        case MC_USART_CHANNEL1:
        {
            if (PIR1bits.RC1IF)
            {
                if (RCSTA1bits.FERR)
                {
                    /* Frame Error */
                    return -1;
                }
                if (RCSTA1bits.OERR)
                {
                    /* Overrun Error */
                    return -2;
                }
                /* Data is Ready */
                return 1;
            }
            else
            {
                /* There is no Ready Data. */
                return 0;
            }
            break;
        }
        case MC_USART_CHANNEL2:
        {
            if (PIR3bits.RC2IF)
            {
                if (RCSTA2bits.FERR)
                {
                    /* Frame Error */
                    return -1;
                }
                if (RCSTA2bits.OERR)
                {
                    /* Overrun Error */
                    return -2;
                }
                /* Data is Ready */
                return 1;            
            }
            else
            {
                /* There is no Ready Data */
                return 0;
            }
            break;
        }
        default:
        {
            /* Invalid channel. */
            return -3;
        }
    }
}

/* Checks the USART channel's hardware register to determine if the channel is
 * busy transmitting or is idle.
*/
bool MC_USART_channelBusy(MC_USART_CHANNEL_E channel)
{
    switch (channel)
    {
        case MC_USART_CHANNEL1:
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
        case MC_USART_CHANNEL2:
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

/* Checks whether a USART channel is currently open. */
bool MC_USART_isChannelOpen(MC_USART_CHANNEL_E channel)
{
    switch (channel)
    {
        case MC_USART_CHANNEL1:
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
        case MC_USART_CHANNEL2:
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