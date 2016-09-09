/* 
 * File:   HW_timer.h
 * Author: Derek Gutheil <dkg8689@rit.edu>
 *
 * Created on September 9, 2016, 8:07 PM
 */

#ifndef HW_TIMER_H
#define	HW_TIMER_H

typedef enum {
  HW_TIMER_1 = 0,
  HW_TIMER_2 = 1,
  HW_TIMER_3 = 2,
  HW_TIMER_4 = 3,
  NUM_HW_TIMERS
} HW_timers;

/* Name: 
 *      HW_timer_init
 * Parameters: 
 *      - timer: The enum of the timer to set up
 * Description:
 *      Set up a timer. This sets up and enables a timer.
 *      Default Timer frequencies are 4 micro seconds. 
 *      Modify interrupt frequency via HW_timer_set_interrupt_value
 */
void HW_timer_init(HW_timers timer);

/* Name: 
 *      HW_timer_set_interrupt_value
 * Parameters: 
 *      - timer: The enum of the timer to modify
 *      - interrupt_value: Value at which the count register will trigger the interrupt and reset to 0. 
 *                         timers 1,2,3: 16 bit register. Valid inputs are 1 - 65536
 *                         timer 4: 8 bit register. Valid inputs are 1 - 255
 * Description:
 *      Modifies the value of the counter register
 */
void HW_timer_set_interrupt_value(HW_timers timer, unsigned int interrupt_value);
#endif	/* HW_TIMER_H */
