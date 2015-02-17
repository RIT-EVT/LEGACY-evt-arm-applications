/*
 * File:   Timers.h
 * Author: Garrett Edwards
 *
 * Created: 02/14/15
 */

#ifndef TIMERS_H
#define	TIMERS_H

#include <stdio.h>
#include <string.h>
#include "config.h"

#define INTERRUPTS_PER_MS

void inittimer();
void interrupt ISR();

/***********************************************************************************
* Name        : getTimePassed()
* Description : Returns the time in milliseconds passed since the last call.
* Pre         : None
* @param      : None
* @return     : None
***********************************************************************************/
int getTimePassed();

#endif	/* TIMERS_H */

