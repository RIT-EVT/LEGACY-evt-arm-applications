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
    
    //test LED
    TRISB1 = 0;
    LATBbits.LATB1 = 0;
}

void ISR_TMR4IF()
{
    ++t4_interrupts;
/*
    if ( ! ( t4_interrupts % FREQ_1 )){
        LATBbits.LATB1 = !LATBbits.LATB1;   //flip LED
    }
*/
    //if ( ! (t4_interrupts % FREQ_2 ) ){ //etc
        //do something every FREQ_2
    //}

    if ( ! (t4_interrupts % BMS_FREQ ) ){ //etc
        //Run the BMS algorithm every BMS_freq
        runBalance();
    }

    if ( ! (t4_interrupts % MESSAGE_FREQ ) ){ //etc
        //Transmit a message every Message_freq
        transmitCells();
    }

}

unsigned long getTimePassed(){
    return t4_interrupts; //time in ms
}
