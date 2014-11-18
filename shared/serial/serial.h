/*
 * File:   serial.h
 * Author: derekkg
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
* @param      : None
* @return     : None
***********************************************************************************/
void serialInit();

/***********************************************************************************
* Name        : serialDemo
* Description : just a demo of uart, this is a blocking function. Start a terminal program on your PC
*               and type. Hit enter to clear the line
* Pre         : serialInit()
* @param      : None
* @return     : None
***********************************************************************************/
void serialDemo();

/* Just a test to make sure the bootloader PC app is working
 * Remove when the bootloader actually exists
 */
void bootloaderTest();

#endif	/* SERIAL_H */
