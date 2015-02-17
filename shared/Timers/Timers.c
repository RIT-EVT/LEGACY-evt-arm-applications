/*
 * File:   Timers.c
 * Author: MarkSwamy
 *
 * Created on October 20, 2014, 8:00 PM
 */

#include <Timers.h>
#include <stdio.h>
#include <math.h>
#include "Timers.h"

int num_interrupts = 0;

void inittimer(){

    OpenTimer0(T0_PS_1_4 & T0_8BIT & TIMER_INT_ON & T0_EDGE_FALL & T0_SOURCE_INT);

    INTCONbits.PEIE = 1;
    INTCONbits.GIE = 1;

}

void interrupt ISR(){
    
    if (TMR0IF == 1){   //if overflow bit tripped
    
        ++interrupts;
        TMR0IF = 0;
    }
    
    if (num_interrupts == INTERRUPTS_PER_MS){   //1 ms has passed
    
        num_interrupts = 0;
    }
    
}

int getTimePassed(){
    
    return (interrupts / INTERRUPTS_PER_MS);    //exact time in ms
}

    //running 32 MHz clock
    //3200 cycles = 1 millisecond
    //at 1:32 prescale, 100 interrupts = 1 ms

















