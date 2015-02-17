/*
 * File:   Timers.c
 * Author: MarkSwamy
 *
 * Created on October 20, 2014, 8:00 PM
 *
 * Modified: 02/14/15 by Garrett Edwards
 */
 
#include <timers.h>
#include "Timers_Driver.h"

unsigned long t4_interrupts = 0; //will overflow in 49.7 days

void inittimer(){
    OpenTimer4( T4_PS_1_4 & T4_POST_1_2 ); // 16 prescale/4 due to input being osc_freq/4
    PR4bits.PR4 = 250;
    INTCONbits.PEIE = 1;
    INTCONbits.GIE = 1;
    
    //test LED
    TRISB1 = 0;
    LATBbits.LATB1 = 0;
}

void interrupt ISR(){
    if ( TMR4IF == 1 ){     //overflow bit
        ++t4_interrupts;
        TMR4IF = 0;
    }
    
    if ( ! ( t4_interrupts % FREQ_1 )){
        LATBbits.LATB1 = !LATBbits.LATB1;   //flip LED
    }
    
    /*
    if ( ! (t4_interrupts % FREQ_2 ) ){ //etc
    
        //do something every FREQ_2
    */
}
    

unsigned long getTimePassed(){
    return t4_interrupts; //time in ms
}



