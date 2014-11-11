/*
 * File:   timer.h
 * Author: James Moretti
 *
 * Defines prototypes for our time keeping functions. This allows us to
 * implement the functions differently for different platforms
 * (e.g. for testing on windows vs production code on the PIC) while keeping
 * that different implementation completly invisible to production code.
 */

#ifndef TIMER_H
#define TIMER_H

/***********************
 * Returns the number of clock cycles since the device started.
 ***********************/
int getClockTime();

#endif	/* TIMER_H */

