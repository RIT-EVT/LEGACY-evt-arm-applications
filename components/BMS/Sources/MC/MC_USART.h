/*
 * File:    MC_USART.h
 * Author:  Shane Snover <sws7379@rit.edu>
 * Created: 11/10/2016
 * Revised: 11/17/2016
*/

#ifndef MC_USART_H
#define MC_USART_H

#include <EVT_types.h>

/* Calculation of Byte in SPBRG Register. See Section 18.3 */
#define CALC_SPBRG(baud, freq)  	((freq/baud)/16)-1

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