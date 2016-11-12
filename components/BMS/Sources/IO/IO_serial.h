/*
 * File:    IO_serial.h
 * Author:  Derek Gutheil <dkg8689@rit.edu>
 	        Shane Snover <sws7379@rit.edu>
 * Created: 11/5/2016
 * Revised: 11/10/2016
*/

/* ========================================================================
 * Notes
 * ========================================================================
 * To Do: Implement SerialDemo and BootloaderTest from previous
 * 		  architecture.
*/



#ifndef IO_SERIAL_H
#define IO_SERIAL_H

#include <EVT_types.h>
#include "MC_USART.h"

/* Calculation of Byte in SPBRG Register.
   See Section 18.3 */
#define CALC_SPBRG(baud, freq)  	((freq/baud)/16)-1

#define SERIAL_CHANNEL1 1
#define SERIAL_CHANNEL2 2
#define USART_CONFIG	USART_TX_INT_OFF & USART_RX_INT_OFF & USART_ASYNCH_MODE & USART_EIGHT_BIT & USART_CONT_RX & USART_BRGH_HIGH

/* ========================================================================
 * Public Function Declarations
 * ========================================================================
*/
void IO_serial_init(int channel);
void IO_serial_write(int channel, uint8_t data);
uint8_t IO_serial_read(int channel);
bool IO_serial_dataReady(int channel); // determines if data is available to read
bool IO_serial_channelBusy(int channel);

// Not Implemented
void BootloaderTest(int channel);
void SerialDemo(int channel);

#endif /* IO_SERIAL_H */