/*
 * File:   Timers_Driver.h
 * Author: MarkSwamy
 *
 * Created on October 20, 2014, 8:00 PM
 *
 * Modified: 02/14/15 by Garrett Edwards
 */

#ifndef TIMERS_H
#define	TIMERS_H

//#include <stdio.h>
#include "config.h"
#include "serial.h"
#include "BMS.h"

#define FREQ_1                      1
#define FREQ_2                      500 //millisecond value
#define MESSAGE_FREQ                1000 //ms value
#define BMS_FREQ                    200 //ms value for time between running BMS algorithm

void inittimer();

void ISR_TMR4IF();


/*******************************************************************************
* Name        : getTimePassed()
* Description : Returns the time in milliseconds passed since the last call.
* Pre         : Timer 4 is initialized
* @param      : None
* @return     : Unsigned long representing number of milliseconds
*******************************************************************************/
unsigned long getTimePassed();

#endif	/* TIMERS_H */

