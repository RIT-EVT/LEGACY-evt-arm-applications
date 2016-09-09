/* 
 * File:   IO_timer.c
 * Author: Derek Gutheil <dkg8689@rit.edu>
 *
 * Created on September 9, 2016, 8:07 PM
 */
#include "IO_timer.h"
#include "HW_timer.h"
#include <timers.h> //included for the OpenTimer4 function. Function in implemented in t4open.c though
#include <xc.h>

void IO_timer_init(IO_timers timer, IO_timer_interrupt_periods interrupt_value){
    HW_timer_init( (HW_timers)timer );
    HW_timer_set_interrupt_value( (HW_timers)timer, (unsigned int)interrupt_value );
}

