/*
 * File:   serial.h
 * Author: derekkg
 *
 * Created on September 22, 2014, 7:48 PM
 */

#ifndef SERIAL_H
#define	SERIAL_H

#include <usart.h>
#include <delays.h>

//this formula is taken from page 337 of the reference manual
#define CALC_SPBRG(baud, freq) ((freq/baud)/16)-1

/***********************************************************************************
* Name        : usartInit
* Description : initializes the UART on channel 1 at the buad rate specified by USART_BAUDRATE
* Pre         : USART_BAUDRATE is specified according to the chart on pages 338-340 of the reference manual
* @param      : None
* @return     : None
***********************************************************************************/
serialInit();

serialPutString(char * data);


/***********************************************************************************
* Name        : usartDemo
* Description : just a demo of uart, this is a blocking function. Start a terminal program on your PC
*               and type. Hit enter to clear the line
* Pre         : USART_BAUDRATE is specified according to the chart on pages 338-340 of the reference manual
* @param      : None
* @return     : None
***********************************************************************************/
serialDemo();


#endif	/* SERIAL_H */
