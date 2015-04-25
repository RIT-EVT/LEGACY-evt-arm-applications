/* 
 * File:   interrupts.h
 * Author: derekkg
 *
 * Created on April 21, 2015, 12:17 AM
 */

#ifndef INTERRUPTS_H
#define	INTERRUPTS_H

#include "config.h"
#include "serial.h"
#include "CANInterface.h"
#include "Timers_Driver.h"

void initInterrupts();
void interrupt ISR();
void interruptHandler();

#endif	/* INTERRUPTS_H */

