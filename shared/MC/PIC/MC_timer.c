/* 
 * File:   MC_timer.c
 * Author: Derek Gutheil <dkg8689@rit.edu>
 *
 * Created on September 9, 2016, 8:07 PM
 * Edited on March 19, 2017 by Jacob Martinez & Joseph Rondinelli
 */
#include "MC_timer.h"
#include "plib/timers.h" //included for the OpenTimer4 function. Function in implemented in t4open.c though
#include "xc.h"
#include "MC_register_defaults.h"

uint8_t MC_timer_initSubFun(/*Change to enum */uint16_t intrpt_value);
// Frequency is at 8 MHZ
uint8_t MC_timer_initSubFun(uint16_t intrpt_value)
{
    switch(intrpt_value)
    {
        case IO_TIMER_100US:
            return 25;
            break;
        case IO_TIMER_200US:
            return 50;
            break;         
        case IO_TIMER_300US:
            return 75;
            break;
        case IO_TIMER_400US:
            return 100;
            break;
        case IO_TIMER_500US:
            return 125;
            break;
        case IO_TIMER_600US:
            return 150;
            break;
        case IO_TIMER_700US:
            return 175;
            break;
        case IO_TIMER_800US:
            return 200;
            break;
        case IO_TIMER_900US:
            return 225;
            break;
        case IO_TIMER_1M:
            return 250;
            break;                   
    }
            
    
}

  void MC_timer_init(MC_timer timer, MC_timer_interrupt_periods_E interrupt_value){  
      //Add MC_Timer enums 
      // Be explicit. Include pre and post.
    switch (timer)
    {
        case MC_TIMER_1:
            OpenTimer1(T1_PS_1_8); //Do we need to '&' it Yes. 
            // Look at datasheet to see if the first argument is the 8/16 bit option
            PR1bits.PR1 = MC_timer_initSubFun(interrupt_value); //Change to PRs???
            break;
            
        case MC_TIMER_2:
            OpenTimer2(T2_PS_1_1 & T2_POST_1_8); //Do we need to '&' it with something 
            PR2bits.PR2 = MC_timer_initSubFun(interrupt_value);
            break;
            
        case MC_TIMER_3:
            OpenTimer3(T3_PS_1_8); //Do we need to '&' it with something 
            PR3bits.PR3 = MC_timer_initSubFun(interrupt_value);//Change to PRs???
            break;
            
        case MC_TIMER_4:
            /* Timer frequency is defined as follows:
             * 
             * FreqT = (1/PreScaler) * (FreqOSC/4) * (1/PostScaler)
             * 
             * With FreqOSC being the frequency of the internal or external oscillator,
             * PreScaler is the first argument, and Post is the second*/
            PR4bits.PR4 = (uint8_t)interrupt_value; //??? PURPOSE ???
             
           // FreqT = (1/PreScaler) * (FREQUENCY/4) * (1/PostScaler)
            OpenTimer4(T4_PS_1_1 & T4_POST_1_8); //Do we need to '&' it with something 
            TMR4 = MC_timer_initSubFun(interrupt_value);
            break;    
    }
}
  // Add the timer get function and make sure the enums go larger than 1 ms.

  
  
  
  
  
  
 // Derek's Code

 /* void MC_timer_init(MC_timers timer){    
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
             Timer frequency is defined as follows:
             * 
             * FreqT = (1/PreScaler) * (FreqOSC/4) * (1/PostScaler)
             * 
             * With FreqOSC being the frequency of the internal or external oscillator,
             * PreScaler is the first argument, and Post is the second
             
            FreqT = (1/PreScaler) * (FREQUENCY/4) * (1/PostScaler)
            OpenTimer4( T4_PS_1_4 & T4_POST_1_2 );
            break;    
    }
}

void MC_timer_set_interrupt_value(MC_timers timer, uint16_t interrupt_value)
{
    switch (timer)
    {
        case MC_TIMER_1:
            
            TMR1 = interrupt_value;
            break;
        case MC_TIMER_2:
         
            TMR2 = interrupt_value;
            break;
        case MC_TIMER_3:
            
            TMR3 = interrupt_value;
            break;
        case MC_TIMER_4:
            PR4bits.PR4 = (uint8_t)interrupt_value;
            break;    
    }
}
 */