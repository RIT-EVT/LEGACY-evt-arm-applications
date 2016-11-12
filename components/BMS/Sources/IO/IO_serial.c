/*
 * File:    IO_serial.c
 * Authors: Derek Gutheil <dkg8689@rit.edu>
 * 		    Shane Snover  <sws7379@rit.edu>
 * Created: 11/5/2016
 * Revised: 11/10/2016
*/

void IO_serial_init(int channel)
{
	// Calculation of value to go into SPBRG special function register.
	const uint8_t SPBRG = CALC_SPBRG(USART_BAUDRATE, FREQUENCY);

	switch (channel)
	// Set bits for the channel being initialized.
	{
		case SERIAL_CHANNEL1:
			/* Old Code:
			TRISCbits.TRISC6 = 0;
			TRISCbits.TRISC7 = 0;
			*/
			USART1_TX = OUTPUT;
			USART1_RX = OUTPUT;
			break;
		case SERIAL_CHANNEL2:
			/* Old Code:
			TRISBbits.TRISB6 = 0;
			TRISBbits.TRISB7 = 0;
			*/
			USART2_TX = OUTPUT;
			USART2_RX = OUTPUT;
			break;
		default:
			// Maybe return a 0 for failed?
			break;
	}

	MC_USART_openUSART(channel, USART_CONFIG, SPBRG);

	/* Old Code:
	OpenUSART(USART_TX_INT_OFF & USART_RX_INT_OFF & USART_ASYNCH_MODE & USART_EIGHT_BIT & USART_CONT_RX & USART_BRGH_HIGH, SPBRG, channel);
	printf("UART is initialized. Welcome to the EVT BMS \r\n");
	*/
}

void IO_serial_write(int channel, uint8_t data)
{
	MC_USART_writeData(channel, data);
}

uint8_t IO_serial_read(int channel)
{
	return MC_USART_readData(channel);
}

bool IO_serial_dataReady(int channel)
{
	return MC_USART_dataReady(channel);
}

bool IO_serial_channelBusy(int channel)
{
	return MC_USART_channelBusy(channel);
}

void BootloaderTest(int channel)
{
	return;
}

void SerialDemo(int channel)
{
	return;
}