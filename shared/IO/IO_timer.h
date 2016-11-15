/* 
 * File:   IO_timer.h
 * Author: Derek Gutheil <dkg8689@rit.edu>
 *
 * Created on September 9, 2016, 8:07 PM
 */

#ifndef IO_TIMER_H
#define    IO_TIMER_H

typedef enum {
  IO_TIMER_1 = 0,
  IO_TIMER_2 = 1,
  IO_TIMER_3 = 2,
  IO_TIMER_4 = 3,
  NUM_IO_TIMERS
} IO_timers;

typedef enum {
  IO_TIMER_100US = (unsigned int) 25,
  IO_TIMER_200US = (unsigned int) 50,
  IO_TIMER_500US = (unsigned int) 125,
  IO_TIMER_1MS   = (unsigned int) 250
} IO_timer_interrupt_periods;

/* Name: 
 *      IO_timer_init
 * Parameters: 
 *      - timer: The enum of the timer to set up
 *      - interrupt_value: Once the timer hits this value, it will trigger an interrupt.
 *                         The Timer ticks every 4 micro seconds (with an 8 MHz clock), so to figure out the real time that your interrupt will occur at use this formula:
 *                         Interrupt frequency = interrupt_value * 4 us
 *                         ex: 1ms = 250 * 4us
 * Description:
 *      Set up a timer. This sets up and turns on a timer.
 * */
void IO_timer_init(IO_timers timer, IO_timer_interrupt_periods interrupt_value);

#endif    /* IO_TIMER_H */
