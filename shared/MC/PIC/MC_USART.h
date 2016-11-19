/*
 * File:    MC_USART.h
 * Author:  Shane Snover <sws7379@rit.edu>
 * Created: 11/10/2016
 * Revised: 11/19/2016
*/

#ifndef MC_USART_H
#define MC_USART_H

#include <EVT_types.h>

/* Calculation of Byte in SPBRG Register. See Section 18.3 */
#define CALC_SPBRG(baud, freq)  	((freq/baud)/16)-1

/* ========================================================================
 * AND Masks for USART Config
 * ========================================================================
*/
#define USART_TX_INT_ON   		0b10000000  // Transmit interrupt on
#define USART_TX_INT_OFF  		0b01111111  // Transmit interrupt off

#define USART_RX_INT_ON   		0b01000000  // Receive interrupt on
#define USART_RX_INT_OFF  		0b10111111  // Receive interrupt off

#define USART_ADDEN_ON    		0b00100000  // Enables address detection
#define USART_ADDEN_OFF   		0b11011111  // Disables address detection

#define USART_BRGH_HIGH   		0b00010000  // High baud rate
#define USART_BRGH_LOW    		0b11101111  // Low baud rate

#define USART_CONT_RX     		0b00001000  // Continuous reception
#define USART_SINGLE_RX   		0b11110111  // Single reception

#define USART_SYNC_MASTER 		0b00000100  // Synchrounous master mode
#define USART_SYNC_SLAVE  		0b11111011  // Synchrounous slave mode

#define USART_NINE_BIT    		0b00000010  // 9-bit data
#define USART_EIGHT_BIT   		0b11111101  // 8-bit data

#define USART_SYNCH_MODE  		0b00000001  // Synchronous mode
#define USART_ASYNCH_MODE 		0b11111110  // Asynchronous mode


/* ========================================================================
 * Public Function Declarations
 * ========================================================================
*/
void MC_USART_openUSART(int channel, uint8_t config);
void MC_USART_writeData(int channel, uint8_t data);
uint8_t MC_USART_readData(int channel);
bool MC_USART_dataReady(int channel);
bool MC_USART_channelBusy(int channel)

#endif 	/* MC_USART_H */