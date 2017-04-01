/* 
 * File:   IO_timer.c
 * Author: Derek Gutheil <dkg8689@rit.edu>
 *
 * Created on September 9, 2016, 8:07 PM
 */
#include "IO_timer.h"
#include "MC_timer.h"

void IO_timer_init(IO_timer_E timer, IO_timer_interrupt_periods_E interrupt_value){
    MC_timer_init ((MC_timer_E)timer, (MC_timer_interrupt_periods_E)interrupt_value);
   // MC_timer_set_interrupt_value( (MC_timers)timer, (unsigned int)interrupt_value );
}

