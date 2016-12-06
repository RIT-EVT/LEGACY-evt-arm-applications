/*
 * File:    MC_USART.c
 * Author:  Shane Snover <sws7379@rit.edu>
 * Created: 11/10/2016
 * Revised: 11/17/2016
*/

#include <p18cxxx.h>
#include "MC_USART.h"

/* ========================================================================
 * Module Function Definitions
 * ========================================================================
*/
void MC_USART_openUSART(int channel, uint8_t config)
{

	// Calculation of value to go into SPBRG special function register.
	const uint8_t spbrg = CALC_SPBRG(USART_BAUDRATE, FREQUENCY);

	switch (channel)
	{
		case 1:
			TXSTA1 = 0;		// Reset USART1 registers to POR state
			RCSTA1 = 0;

			if (config & 0x01)	// Sync or Async Operation
			{
				TXSTA1bits.SYNC = 1;
			}

			if (config & 0x02)	// 8-Bit or 9-Bit Mode
			{
				TXSTA1bits.TX9 = 1;
				RCSTA1bits.RX9 = 1;
			}

			if (config & 0x04)	// Master or Slave (Sync Operation Only)
			{
				TXSTA1bits.CSRC = 1;
			}

			if (config & 0x08)	// Continuous or Single Reception
			{
				RCSTA1bits.CREN = 1;
			}
			else
			{
				RCSTA1bits.SREN = 1;
			}

			if (config & 0x10) 	// Baud Rate Select (Async Operation Only)
			{
				TXSTA1bits.BRGH = 1;
			}
			else
			{
				TXSTA1bits.BRGH = 0;
			}

			if (config & 0x40) 	// Interrupt on Receipt
			{
				PIE1bits.RC1IE = 1;
			}
			else
			{
				PIE1bits.RC1IE = 0;
			}

			if (config & 0x80)	// Interrupt on Transmission
			{
				PIE1bits.TX1IE = 1;
			}
			else
			{
				PIE1bits.TX1IE = 0;
			}

			SPBRG1 = spbrg;		// Write Baud Rate to SPBRG

			TXSTA1bits.TXEN = 1;	// Enable Transmitter
			RCSTA1bits.SPEN = 1;	// Enable Receiver
			TRISCbits.TRISC6 = 0;
			TRISCbits.TRISC7 = 1;

			if (TXSTA1bits.SYNC && !TXSTA1bits.CSRC)	// Synchronous Slave Mode
			{
				TRISCbits.TRISC6 = 1;
			}

		case 2:
			TXSTA2 = 0;		// Reset USART1 registers to POR state
			RCSTA2 = 0;

			if (config & 0x01)	// Sync or Async Operation
			{
				TXSTA2bits.SYNC = 1;
			}

			if (config & 0x02)	// 8-Bit or 9-Bit Mode
			{
				TXSTA2bits.TX9 = 1;
				RCSTA2bits.RX9 = 1;
			}

			if (config & 0x04)	// Master or Slave (Sync Operation Only)
			{
				TXSTA2bits.CSRC = 1;
			}

			if (config & 0x08)	// Continuous or Single Reception
			{
				RCSTA2bits.CREN = 1;
			}
			else
			{
				RCSTA2bits.SREN = 1;
			}

			if (config & 0x10) 	// Baud Rate Select (Async Operation Only)
			{
				TXSTA2bits.BRGH = 1;
			}
			else
			{
				TXSTA2bits.BRGH = 0;
			}

			if (config & 0x40) 	// Interrupt on Receipt
			{
				PIE3bits.RC2IE = 1;
			}
			else
			{
				PIE3bits.RC2IE = 0;
			}

			if (config & 0x80)	// Interrupt on Transmission
			{
				PIE3bits.TX2IE = 1;
			}
			else
			{
				PIE3bits.TX2IE = 0;
			}

			SPBRG2 = spbrg;		// Write Baud Rate to SPBRG

			TXSTA2bits.TXEN = 1;	// Enable Transmitter
			RCSTA2bits.SPEN = 1;	// Enable Receiver
			TRISDbits.TRISD6 = 0;
			TRISDbits.TRISD7 = 1;

			if (TXSTA2bits.SYNC && !TXSTA2bits.CSRC)	// Synchronous Slave Mode
			{
				TRISDbits.TRISD6 = 1;
			}

		default:
			// Do nothing, return an error?
	}
}

void MC_USART_writeData(int channel, uint8_t data)
{
	switch (channel)
	{
		case 1:
			if (TXSTA1bits.TX9) 	// In 9-Bit Mode
			{
				TXSTA1bits.TX9D = 0;
				if (USART1_Status.TX_NINE)
				{
					TXSTA1bits.TX9D = 1;
				}
			}

			TXREG1 = data;
		case 2:
			if (TXSTA2bits.TX9)
			{
				TXSTA2bits.TX9D = 0;
				if (USART2_Statis.TX_NINE)
				{
					TXSTA2bits.TX9D = 1;
				}
			}

			TXREG2 = data;
		default:
			// Do nothing, return an error?
	}
}

uint8_t MC_USART_readData(int channel)
{
	switch (channel)
	{
		case 1:
			uint8_t data;

			USART1_Status.val &= 0xF2; 	// Clear Previous Status Flags

			if (RCSTA1bits.RX9)
			{
				USART1_Status.RX_NINE = 0;
				if (RCSTA1bits.RX9D)
				{
					USART1_Status.RX_NINE = 1;
				}

			}
			if (RCSTA1bits.FERR)
			{
				USART1_Status.FRAME_ERROR = 1;
			}
			if (RCSTA1bits.OERR)
			{
				USART1_Status.OVERRUN_ERROR = 1;
			}

			data = RCREG1;

			return data;

		case 2:
			uint8_t data;

			USART2_Status.val &= 0xF2; 	// Clear Previous Status Flags

			if (RCSTA2bits.RX9)
			{
				USART2_Status.RX_NINE = 0;
				if (RCSTA2bits.RX9D)
				{
					USART2_Status.RX_NINE = 1;
				}

			}
			if (RCSTA2bits.FERR)
			{
				USART2_Status.FRAME_ERROR = 1;
			}
			if (RCSTA2bits.OERR)
			{
				USART2_Status.OVERRUN_ERROR = 1;
			}

			data = RCREG2;

			return data;

		default:
			// Do nothing, return an error?
	}
}

bool MC_USART_dataReady(int channel)
{
	switch (channel)
	{
		case 1:
			if (PIR1bits.RC1IF)
			{
				return true;	// Data is Ready
			}
			else
			{
				return false;	// There is no Ready Data
			}
		case 2:
			if (PIR3bits.RC2IF)
			{
				return true;	// Data is Ready
			}
			else
			{
				return false;	// There is no Ready Data
			}
		default:
			// Do nothing, return an error?
	}
}

bool MC_USART_channelBusy(int channel)
{
	switch (channel)
	{
		case 1:
			if (TXSTA1bits.TRMT) // If Transmit Shift Register is Empty
			{
				return false;	// Channel is Idle
			}
			else
			{
				return true;	// Channel is Busy
			}
		case 2:
			if (TXSTA2bits.TRMT) // If Transmit Shift Register is Empty
			{
				return false;	// Channel is Idle
			}
			else
			{
				return true;	// Channel is Busy
			}
		default:
			// Do nothing, return an error?
	}
}
