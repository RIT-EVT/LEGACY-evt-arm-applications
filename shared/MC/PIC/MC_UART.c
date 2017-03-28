/*
 * File:    MC_UART.c
 * Created: 11/10/2016
 */

#include <stdio.h>
#include "MC_UART.h"
#include "MC_processor.h"
#include "plib/usart.h"

/* ========================================================================
 * Private Macro Definitions
 * ========================================================================
*/

#define FREQUENCY (8000000)

/* Calculation of Byte in SPBRG Register. 
 * See Section 22.2 of PIC18F datasheet.
*/
/* High Speed Mode (BRGH == 1) */
#define CALC_SPBRG(baud, freq)       ((((freq)/(baud))/16)-1)


/* ========================================================================
 * Private Module Variables
 * ========================================================================
*/
/* Tracks the assigned baud rate as it can be difficult to determine
 * the approximate baud rate when the microcontroller clock can vary. */
mc_uart_baud_E uart_baud_channel1 = MC_UART_BAUD_9600;
mc_uart_baud_E uart_baud_channel2 = MC_UART_BAUD_9600;

/* ========================================================================
 * Private Module Variables
 * ========================================================================
*/
/* Tracks the assigned baud rate as it can be difficult to determine
 * the approximate baud rate when the microcontroller clock can vary. */
mc_uart_baud_E uart_baud_channel1 = MC_UART_BAUD_9600;
mc_uart_baud_E uart_baud_channel2 = MC_UART_BAUD_9600;

/* ========================================================================
 * Module Function Definitions
 * ========================================================================
*/

uint8_t uart_calcBaudRate(mc_uart_baud_E baud);

/* Opens and configures a UART channel by setting the appropriate bits in
 * the special function registers. Currently supports two channels.
*/
void mc_uart_initUART(mc_uart_channel_E channel, mc_uart_channel_E baud)
{
    uint8_t spbrg, config;
    
    /* Determine the configuration for the UART channel */
    config = USART_TX_INT_OFF & USART_RX_INT_OFF & USART_ASYNCH_MODE & USART_EIGHT_BIT & USART_CONT_RX & USART_BRGH_HIGH;
    /* Calculate the value to store in the baud register */    
    spbrg = uart_calcBaudRate(baud);

    switch (channel)
    {
        case MC_UART_CHANNEL1:
            Open1USART(config, spbrg);
            uart_baud_channel1 = baud;
            break;

        case MC_UART_CHANNEL2:
            Open2USART(config, spbrg);
            uart_baud_channel2 = baud;
            break;

        default:
        {
            /* Invalid channel. */
        }
    }

}

void putch(unsigned char byte)
{
    while (mc_uart_channelBusy(MC_UART_CHANNEL2))
    {
        ; /* NULL statement */
    }
    mc_uart_writeData(MC_UART_CHANNEL2, byte);
}

void mc_uart_closeUART(mc_uart_channel_E channel)
{
    switch (channel)
    {
        case MC_UART_CHANNEL1:
            Close1USART();
            break;

        case MC_UART_CHANNEL2:
            Close2USART();
            break;

        default:
        {
            /* Invalid channel. */
        }
    }
}
/* Sends a byte of data to the UART peripheral to be transmitted. If the
 * channel is set up for 9-bit mode, it will also set the additional bit.
*/
void mc_uart_writeData(mc_uart_channel_E channel, uint8_t data)
{
    switch (channel)
    {
        case MC_UART_CHANNEL1:
            TXREG1 = data;
            break;

        case MC_UART_CHANNEL2:
            TXREG2 = data;
            break;

        default:
        {
            /* Invalid channel. */
        }
    }

}

/* Reads data from the UART channel's hardware data buffer. */
uint8_t mc_uart_readData(mc_uart_channel_E channel)
{
    uint8_t data;

    switch (channel)
    {
        case MC_UART_CHANNEL1:
            /* Received Data. */
            data = RCREG1;
            break;

        case MC_UART_CHANNEL2:
            /* Received Data. */
            data = RCREG2;
            break;
       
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
mc_uart_data_status_E mc_uart_dataReady(mc_uart_channel_E channel)
{
    switch (channel)
    {
        case MC_UART_CHANNEL1:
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
        case MC_UART_CHANNEL2:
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
        default:
        {
            /* Invalid channel. */
        }
    }
}

/* Checks the UART channel's hardware register to determine if the channel is
 * busy transmitting or is idle.
*/
bool mc_uart_channelBusy(mc_uart_channel_E channel)
{
    switch (channel)
    {
        case MC_UART_CHANNEL1:
            if (TXSTA1bits.TRMT) /* If Transmit Shift Register is Empty. */
            {
                return false; /* Channel is Idle. */
            }
            else
            {
                return true; /* Channel is Busy. */
            }
            break;

        case MC_UART_CHANNEL2:
            if (TXSTA2bits.TRMT) /* If Transmit Shift Register is Empty. */
            {
                return false; /* Channel is Idle. */
            }
            else
            {
                return true; /* Channel is Busy. */
            }
            break;
            
        default:
        {
            /* Invalid channel. */
        }
    }
}

/* Checks whether a UART channel is currently open. */
bool mc_uart_isChannelOpen(mc_uart_channel_E channel)
{
    switch (channel)
    {
        case MC_UART_CHANNEL1:
            if (RCSTA1bits.SPEN)
            {
                return true;
            }
            else
            {
                return false;
            }
            break;
   
        case MC_UART_CHANNEL2:
            if (RCSTA2bits.SPEN)
            {
                return true;
            }
            else
            {
                return false;
            }
            break;

        default:
        {
            /* Invalid channel. */
        }
    }
}

/* Enables the interrupt trigger when a byte is transmitted on the
 * UART channel specified.
 */
void mc_uart_setTransmitInterrupt(mc_uart_channel_E channel, mc_uart_interrupt_status_E status)
{
    switch (channel)
    {
        case MC_UART_CHANNEL1:
            PIE1bits.TX1IE = status;
            break;
            
        case MC_UART_CHANNEL2:
            PIE3bits.TX2IE = status;
            break;
        
        default:
        {
            /* Invalid channel. */
        }
    }
}

/* Checks if the interrupt trigger for a transmission on a given UART channel
 * is set.
 */
mc_uart_interrupt_status_E mc_uart_getTransmitInterrupt(mc_uart_channel_E channel)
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
void mc_uart_setReceiveInterrupt(mc_uart_channel_E channel, mc_uart_interrupt_status_E status)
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
mc_uart_interrupt_status_E mc_uart_getReceiveInterrupt(mc_uart_channel_E channel)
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

/* calculates the baud rate for a UART channel. */
uint8_t uart_calcBaudRate(mc_uart_baud_E baud)
{
    uint8_t spbrg;

    switch (baud)
    {
        case MC_UART_BAUD_9600:
            spbrg = CALC_SPBRG(9600, FREQUENCY);
            break;
        
        case MC_UART_BAUD_19200:
            spbrg = CALC_SPBRG(19200, FREQUENCY);
            break;
        
        case MC_UART_BAUD_38400:
            spbrg = CALC_SPBRG(38400, FREQUENCY);
            break;
        
        case MC_UART_BAUD_57600:
            spbrg = CALC_SPBRG(57600, FREQUENCY);
            break;

        case MC_UART_BAUD_115200:
            spbrg = CALC_SPBRG(115200, FREQUENCY);
            break;
            
        default:
        {
            /* Invalid option */
        }
    }
    
    return spbrg;
}

/* Gets the current baud rate for the UART channel. */
mc_uart_baud_E mc_uart_getBaudRate(mc_uart_channel_E channel)
{
    mc_uart_baud_E retBaud;
    
    switch (channel)
    {
        case MC_UART_CHANNEL1:
        {
            retBaud = uart_baud_channel1;
        }
        case MC_UART_CHANNEL2:
        {
            retBaud = uart_baud_channel2;
        }
        default:
        {
            /* Invalid channel. */
        }
    }
    return retBaud;
}
