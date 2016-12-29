/*
 * File:    MC_UART.c
 * Created: 11/10/2016
*/

#include "MC_UART.h"

/* ========================================================================
 * Private Macro Definitions
 * ========================================================================
*/

/* Calculation of Byte in SPBRG Register. 
 * See Section 22.2 of PIC18F datasheet.
*/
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
 * Module Function Definitions
 * ========================================================================
*/

/* Opens and configures a UART channel by setting the appropriate bits in
 * the special function registers. Currently supports two channels.
*/
void MC_UART_openUART(MC_UART_CHANNEL_E channel)
{

    /* Calculation of value to go into SPBRG special function register. */
    const uint8_t spbrg = CALC_SPBRG(UART_BAUDRATE, FREQUENCY);

    switch (channel)
    {
        case MC_UART_CHANNEL1:
        {
            /* Reset UART1 registers to POR state. */
            TXSTA1 = 0;
            RCSTA1 = 0;

            SPBRG1 = spbrg;	      /* Write Baud Rate to SPBRG. */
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

            SPBRG2 = spbrg;	      /* Write Baud Rate to SPBRG. */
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
int8_t MC_UART_dataReady(MC_UART_CHANNEL_E channel)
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
        case MC_UART_CHANNEL2:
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

/* Checks the configuration mode for a UART channel. */
MC_UART_CONFIG_S MC_UART_getConfig(MC_UART_CHANNEL_E channel)
{
    MC_UART_CONFIG_S config;

    switch (channel)
    {
        case MC_UART_CHANNEL1:
        {
            config.tx_interrupt = PIE1bits.TX1IE;
            config.rx_interrupt = PIE1bits.RC1IE;
            config.baud_rate_sel = TXSTA1bits.BRGH;
            config.rx_single = RCSTA1bits.SREN;
            config.rx_continuous = RCSTA1bits.CREN;
            config.master = TXSTA1bits.CSRC;
            config.nine_bit = TXSTA1bits.TX9 && RCSTA1bits.RX9;
            config.sync = TXSTA1bits.SYNC;

            break;
        }
        case MC_UART_CHANNEL2:
        {
            config.tx_interrupt = PIE3bits.TX2IE;
            config.rx_interrupt = PIE3bits.RC2IE;
            config.baud_rate_sel = TXSTA2bits.BRGH;
            config.rx_single = RCSTA2bits.SREN;
            config.rx_continuous = RCSTA2bits.CREN;
            config.master = TXSTA2bits.CSRC;
            config.nine_bit = TXSTA2bits.TX9 && RCSTA2bits.RX9;
            config.sync = TXSTA2bits.SYNC;

            break;
        }
        default:
        {
            /* Invalid channel. */
        }
    }

    return config;
}

/* Enables/disables the interrupt trigger when a byte is transmitted on the
 * UART channel specified.
 */
void MC_UART_setTransmitInterrupt(MC_UART_CHANNEL_E channel, uint8_t setting)
{
    switch (channel)
    {
        case MC_UART_CHANNEL1:
        {
            PIE1bits.TX1IE = setting;
            break;
        }
        case MC_UART_CHANNEL2:
        {
            PIE3bits.TX2IE = setting;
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
void MC_UART_setReceiveInterrupt(MC_UART_CHANNEL_E channel, uint8_t setting)
{
    switch (channel)
    {
        case MC_UART_CHANNEL1:
        {
            PIE1bits.RC1IE = setting;
            break;
        }
        case MC_UART_CHANNEL2:
        {
            PIE3bits.RC2IE = setting;
            break;
        }
        default:
        {
            /* Invalid channel. */
        }
    }
}

/* Changes the UART channel between High Speed mode and Low Speed mode. */
void MC_UART_setBaudRateSpeedSel(MC_UART_CHANNEL_E channel, uint8_t setting)
{
    switch (channel)
    {
        case MC_UART_CHANNEL1:
        {
            TXSTA1bits.BRGH = setting;
            break;
        }
        case MC_UART_CHANNEL2:
        {
            TXSTA2bits.BRGH = setting;
            break;
        }
        default:
        {
            /* Invalid channel. */
        }
    }
}

/* Changes a UART channel between continuous or single reception modes. */
void MC_UART_setReceptionMode(MC_UART_CHANNEL_E channel, uint8_t setting)
{
    switch (channel)
    {
        case MC_UART_CHANNEL1:
        {
            /* Enable/disable continuous reception. */
            RCSTA1bits.CREN = setting;
            /* Then do the opposite setting to single reception. */
            if (setting == 1)
            {
                RCSTA1bits.SREN = 0;
            }
            else if (setting == 0)
            {
                RCSTA1bits.SREN = 1;
            }
            break;
        }
        case MC_UART_CHANNEL2:
        {
            /* Enable/disable continuous reception. */
            RCSTA1bits.CREN = setting;
            /* Then do the opposite setting to single reception. */
            if (setting == 1)
            {
                RCSTA2bits.SREN = 0;
            }
            else if (setting == 0)
            {
                RCSTA2bits.SREN = 1;
            }
            break;
        }
        default:
        {
            /* Invalid channel. */
        }
    }
}

/* Changes the UART channel between master and slave mode. Requires
 * synchronous mode or this setting is ignored. */
void MC_UART_setMasterMode(MC_UART_CHANNEL_E channel, uint8_t setting)
{
    switch (channel)
    {
        case MC_UART_CHANNEL1:
        {
            /* Enables/Disables Master Mode */
            TXSTA1bits.CSRC = setting;
            if (TXSTA1bits.SYNC && !TXSTA1bits.CSRC)
            {
                /* For Synchronous Slave Mode, Set UART1_TX as Input. */
                TRISBbits.TRISB6 = 1;
            }
            else
            {
                /* Normally, keep TX as an output. */
                TRISBbits.TRISB6 = 0;
            }
            break;
        }
        case MC_UART_CHANNEL2:
        {
            /* Enables/Disables Master Mode */
            TXSTA2bits.CSRC = setting;
            if (TXSTA2bits.SYNC && !TXSTA2bits.CSRC)
            {
                /* For Synchronous Slave Mode, Set UART2_TX as Input. */
                TRISCbits.TRISC6 = 1;
            }
            else
            {
                /* Normally, keep TX as an output. */
                TRISCbits.TRISC6 = 0;
            }
            break;
        }
        default:
        {
            /* Invalid channel. */
        }
    }
}

/* Changes the UART channel between 8-bit and 9-bit mode. */
void MC_UART_setNineBitMode(MC_UART_CHANNEL_E channel, uint8_t setting)
{
    switch (channel)
    {
        case MC_UART_CHANNEL1:
        {
            /* Enables/Disables 9-Bit Mode */
            TXSTA1bits.TX9 = setting;
            RCSTA1bits.RX9 = setting;
            break;
        }
        case MC_UART_CHANNEL2:
        {
            /* Enables/Disables 9-Bit Mode */
            TXSTA2bits.TX9 = setting;
            RCSTA2bits.RX9 = setting;
            break;
        }
        default:
        {
            /* Invalid channel. */
        }
    }
}

/* Changes the UART channel between synchronous and aynchronous mode. */
void MC_UART_setSynchronousMode(MC_UART_CHANNEL_E channel, uint8_t setting)
{
    switch (channel)
    {
        case MC_UART_CHANNEL1:
        {
            /* Enables/Disables Synchronous Mode */
            TXSTA1bits.SYNC = setting;
            if (TXSTA1bits.SYNC && !TXSTA1bits.CSRC)
            {
                /* For Synchronous Slave Mode, Set UART1_TX as Input. */
                TRISBbits.TRISB6 = 1;
            }
            else
            {
                /* Normally, keep TX as an output. */
                TRISBbits.TRISB6 = 0;
            }
            break;
        }
        case MC_UART_CHANNEL2:
        {
            /* Enables/Disables Synchronous Mode */
            TXSTA2bits.SYNC = setting;
            if (TXSTA2bits.SYNC && !TXSTA2bits.CSRC)
            {
                /* For Synchronous Slave Mode, Set UART2_TX as Input. */
                TRISCbits.TRISC6 = 1;
            }
            else
            {
                /* Normally, keep TX as an output. */
                TRISCbits.TRISC6 = 0;
            }
            break;
        }
        default:
        {
            /* Invalid channel. */
        }
    }
}