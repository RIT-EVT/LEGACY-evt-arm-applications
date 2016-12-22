/*
 * File:    MC_USART.c
 * Created: 11/10/2016
*/

#include "MC_USART.h"

/* ========================================================================
 * Module Function Definitions
 * ========================================================================
*/

/* Opens and configures a USART channel by setting the appropriate bits in
 * the special function registers. Currently supports two channels.
*/
int MC_USART_openUSART(MC_USART_CHANNEL_E channel, uint8_t config)
{

    /* Calculation of value to go into SPBRG special function register. */
    const uint8_t spbrg = CALC_SPBRG(USART_BAUDRATE, GLOBAL_FREQUENCY);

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
            TRISCbits.TRISC6 = 0;   /* Set USART1_RX as Output. */
            TRISCbits.TRISC7 = 1;   /* Set USART1_TX as Input. */

            if (TXSTA1bits.SYNC && !TXSTA1bits.CSRC)
            {
                /* For Synchronous Slave Mode, Set USART1_RX as Input. */
                TRISCbits.TRISC6 = 1;
            }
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
            TRISDbits.TRISD6 = 0;   /* Set USART2_RX as Output. */
            TRISDbits.TRISD7 = 1;   /* Set USART2_TX as Input. */

            if (TXSTA2bits.SYNC && !TXSTA2bits.CSRC)
            {
                /* For Synchronous Slave Mode, Set USART2_RX as Input. */
                TRISDbits.TRISD6 = 1;
            }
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
            if (TXSTA1bits.TX9)      /* In 9-Bit Mode. */
            {
                TXSTA1bits.TX9D = 0;
                if (USART1_Status.TX_NINE)
                {
                    TXSTA1bits.TX9D = 1;
                }
            }

            TXREG1 = data;
        }

        case MC_USART_CHANNEL2:
        {
            if (TXSTA2bits.TX9)      /* In 9-Bit Mode. */
            {
                TXSTA2bits.TX9D = 0;
                if (USART2_Statis.TX_NINE)
                {
                    TXSTA2bits.TX9D = 1;
                }
            }

            TXREG2 = data;
        }

        default:
        {
            /* Channel specified incorrectly. */
        }
    }

}

/* Reads data from the USART channel's hardware data buffer. */
uint8_t MC_USART_readData(MC_USART_CHANNEL_E channel)
{
    switch (channel)
    {
        case MC_USART_CHANNEL1:
        {
            uint8_t data;

            // USART1_Status.val &= 0xF2; 	/* Clear Previous Status Flags. */

            if (RCSTA1bits.RX9)   /* In 9-Bit Mode. */
            {
                // USART1_Status.RX_NINE = 0;
                if (RCSTA1bits.RX9D)
                {
                    // USART1_Status.RX_NINE = 1;
                }

            }
            if (RCSTA1bits.FERR)
            {
                // USART1_Status.FRAME_ERROR = 1;
            }
            if (RCSTA1bits.OERR)
            {
                // USART1_Status.OVERRUN_ERROR = 1;
            }

            data = RCREG1;

            return data;
        }

        case MC_USART_CHANNEL2:
        {
            uint8_t data;

            // USART2_Status.val &= 0xF2; 	/* Clear Previous Status Flags. */

            if (RCSTA2bits.RX9)    /* In 9-Bit Mode. */
            {
                // USART2_Status.RX_NINE = 0;
                if (RCSTA2bits.RX9D)
                {
                    // USART2_Status.RX_NINE = 1;
                }

            }
            if (RCSTA2bits.FERR)
            {
                // USART2_Status.FRAME_ERROR = 1;
            }
            if (RCSTA2bits.OERR)
            {
                // USART2_Status.OVERRUN_ERROR = 1;
            }

            data = RCREG2;

            return data;
        }

        default:
        {
            /* Invalid channel. Return an error? */
        }
    }
}

/* Checks the USART registers to determine if a byte of data has been
 * received.
*/
bool MC_USART_dataReady(MC_USART_CHANNEL_E channel)
{
    switch (channel)
    {
        case MC_USART_CHANNEL1:
        {
            if (PIR1bits.RC1IF)
            {
                return true; /* Data is Ready. */
            }
            else
            {
                return false; /* There is no Ready Data. */
            }
        }
        case MC_USART_CHANNEL2:
        {
            if (PIR3bits.RC2IF)
            {
                return true; /* Data is Ready. */
            }
            else
            {
                return false; /* There is no Ready Data. */
            }
        }
        default:
        {
            /* Invalid channel. */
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
        }
        default:
        {
            /* Invalid channel. */
        }
    }
}

/* Checks whether a USART channel is currently open. */
bool MC_USART_channelOpen(MC_USART_CHANNEL_E channel)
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
        }
        default:
        {
            /* Invalid channel. */
        }
    }
}