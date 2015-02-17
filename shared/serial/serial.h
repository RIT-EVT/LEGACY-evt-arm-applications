/*
 * File:   serial.h
 * Author: Derek Gutheil (dkg8689@rit.edu)
 *
 * Created on September 22, 2014, 7:48 PM
 */

#ifndef SERIAL_H
#define	SERIAL_H

#include "config.h"
#include <stdio.h>
#include <string.h>
#include <usart.h>

//this formula is taken from page 337 of the reference manual
#define CALC_SPBRG(baud, freq) ((freq/baud)/16)-1

/***********************************************************************************
* Name        : serialInit
* Description : initializes the UART on channel 1 at the buad rate specified by USART_BAUDRATE
* Pre         : USART_BAUDRATE and FREQUENCY are set
* @param      : Channel, the usart channel number (1 or 2, pins RC6+7 and RB6+7 respectively)
* @return     : None
***********************************************************************************/
void serialInit(int channel);

/***********************************************************************************
* Name        : serialDemo
* Description : just a demo of uart, this is a blocking function. Start a terminal program on your PC
*               and type. Hit enter to clear the line
* Pre         : serialInit()
* @param      : Channel, the usart channel number (1 or 2, pins RC6+7 and RB6+7 respectively)
* @return     : None
***********************************************************************************/
void serialDemo(int channel);

/* Just a test to make sure the bootloader PC app is working
 * Remove when the bootloader actually exists
 */
void bootloaderTest(int channel);

/*These are all redirect functions that simply call the correct UART function based on the channel parameter*/
void OpenUSART(unsigned char config,  unsigned int spbrg, int channel);
unsigned DataRdyUSART(int channel);
unsigned BusyUSART(int channel);
void WriteUSART(char data, int channel);

/***********************************************************************************
* Name        : ReadUSART
* Description : A redirect function like those above, however, this one also incorporates
*               calling and waiting on DataRdyUSART(). This function is blocking
* Pre         : serialInit()
* @param      : Channel, the usart channel number (1 or 2, pins RC6+7 and RB6+7 respectively)
* @return     : The read char
***********************************************************************************/
char ReadUSART(int channel);

#endif	/* SERIAL_H */
