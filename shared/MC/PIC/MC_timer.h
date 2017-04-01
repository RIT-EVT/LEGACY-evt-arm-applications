/* 
 * File:   MC_timer.h
 * Author: Derek Gutheil <dkg8689@rit.edu>
 *
 * Created on September 9, 2016, 8:07 PM
 */

#ifndef MC_TIMER_H
#define MC_TIMER_H

typedef enum MC_timer_E {
  MC_TIMER_1 = 0,
  MC_TIMER_2 = 1,
  MC_TIMER_3 = 2,
  MC_TIMER_4 = 3,
  NUM_MC_TIMERS
} MC_timer_E;

typedef enum MC_timer_interrupt_periods_E {
  MC_TIMER_100US,
  MC_TIMER_200US,
  MC_TIMER_300US,
  MC_TIMER_400US,
  MC_TIMER_500US,
  MC_TIMER_600US,
  MC_TIMER_700US,
  MC_TIMER_800US,
  MC_TIMER_900US,
  MC_TIMER_1MS      
} MC_timer_interrupt_periods_E;

/* Name: 
 *      MC_timer_init
 * Parameters: 
 *      - timer: The enum of the timer to set up
 * Description:
 *      Set up a timer. This sets up and enables a timer.
 *      Default Timer frequencies are 4 micro seconds. 
 *      Modify interrupt frequency via MC_timer_set_interrupt_value
 */
void MC_timer_init(MC_timer_E timer, MC_timer_interrupt_periods_E interrupt_value);

/* Name: 
 *      MC_timer_set_interrupt_value
 * Parameters: 
 *      - timer: The enum of the timer to modify
 *      - interrupt_value: Value at which the count register will trigger the interrupt and reset to 0. 
 *                         timers 1,2,3: 16 bit register. Valid inputs are 1 - 65536
 *                         timer 4: 8 bit register. Valid inputs are 1 - 255
 * Description:
 *      Modifies the value of the counter register
 */
//void MC_timer_set_interrupt_value(MC_timers timer, unsigned int interrupt_value);
#endif    /* MC_TIMER_H */


