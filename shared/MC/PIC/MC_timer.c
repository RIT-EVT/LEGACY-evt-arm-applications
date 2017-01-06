/* 
 * File:   MC_timer.c
 * Author: Derek Gutheil <dkg8689@rit.edu>
 *
 * Created on September 9, 2016, 8:07 PM
 */
#include "MC_timer.h"
#include "plib/timers.h" //included for the OpenTimer4 function. Function in implemented in t4open.c though
#include "xc.h"

void MC_timer_init(MC_timers timer){    
    switch (timer)
    {
        case MC_TIMER_1:
            //TODO: Derek Gutheil
            break;
        case MC_TIMER_2:
            //TODO: Derek Gutheil
            break;
        case MC_TIMER_3:
            //TODO: Derek Gutheil
            break;
        case MC_TIMER_4:
            /* Timer frequency is defined as follows:
             * 
             * FreqT = (1/PreScaler) * (FreqOSC/4) * (1/PostScaler)
             * 
             * With FreqOSC being the frequency of the internal or external oscillator,
             * PreScaler is the first argument, and Post is the second
             */
            OpenTimer4( T4_PS_1_4 & T4_POST_1_2 );
            break;    
    }
}

void MC_timer_set_interrupt_value(MC_timers timer, unsigned int interrupt_value)
{
    switch (timer)
    {
        case MC_TIMER_1:
            //TODO: Derek Gutheil. Have to figure out how to set it to 8/16 bit mode. Then convert the int to 2 bytes, and put it in the right registers?
            TMR1 = interrupt_value;
            break;
        case MC_TIMER_2:
            //TODO: Derek Gutheil. Have to figure out how to set it to 8/16 bit mode. Then convert the int to 2 bytes, and put it in the right registers?
            TMR2 = interrupt_value;
            break;
        case MC_TIMER_3:
            //TODO: Derek Gutheil. Have to figure out how to set it to 8/16 bit mode. Then convert the int to 2 bytes, and put it in the right registers?
            TMR3 = interrupt_value;
            break;
        case MC_TIMER_4:
            PR4bits.PR4 = interrupt_value;
            break;    
    }
}