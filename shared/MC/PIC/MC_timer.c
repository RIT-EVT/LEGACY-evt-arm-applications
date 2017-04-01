
 /*
 * File:   MC_timer.c
 *
 * Created on September 9, 2016, 8:07 PM
 * Edited on March 19, 2017 by Jacob Martinez & Joseph Rondinelli
 */
#include "MC_timer.h"
#include "timers.h" //included for the OpenTimer4 function. Function in implemented in t4open.c though
#include "EVT_std_includes.h"


uint8_t MC_timer_initSubFun(MC_timer_interrupt_periods_E interrupt_value);
uint8_t MC_timer_getStatus(MC_timer_E timer);


// Frequency is at 8 MHZ
uint8_t MC_timer_initSubFun(MC_timer_interrupt_periods_E interrupt_value)
{
    uint8_t returnVal = 0;
	switch(interrupt_value)
	{
    	case MC_TIMER_100US:
        	returnVal = 25;
        	break;
    	case MC_TIMER_200US:
        	returnVal = 50;
        	break;    	 
    	case MC_TIMER_300US:
        	returnVal = 75;
        	break;
    	case MC_TIMER_400US:
        	returnVal = 100;
        	break;
    	case MC_TIMER_500US:
        	returnVal = 125;
        	break;
    	case MC_TIMER_600US:
        	returnVal = 150;
        	break;
    	case MC_TIMER_700US:
        	returnVal = 175;
        	break;
    	case MC_TIMER_800US:
        	returnVal = 200;
        	break;
    	case MC_TIMER_900US:
        	returnVal = 225;
        	break;
    	case MC_TIMER_1MS:
        	returnVal = 250;
        	break;
       	 
    	//****** ADD more periods here****************
	}
    return returnVal;
}

  void MC_timer_init(MC_timer_E timer, MC_timer_interrupt_periods_E interrupt_value)
  {
	switch (timer)
	{
    	/*case MC_TIMER_1: // Look at datasheet to see if the first argument is the 8/16 bit option
        	if(MC_timer_initSubFun(interrupt_value) > MAX_8_BIT_PERIOD){ //16bit operation
            	OpenTimer1(T1_PS_1_8); //Need to '&' it with.
            	PR1bits.PR1 = MC_timer_initSubFun(interrupt_value); // NEEDS proper register
        	}
        	else{ //8bit operation
            	OpenTimer1(T1_PS_1_8); //Need to '&' it with.
            	PR1bits.PR1 = MC_timer_initSubFun(interrupt_value); // NEEDS proper register
        	}
        	break;
         * */
       	 
    	case MC_TIMER_2:
        	OpenTimer2(T2_PS_1_1 & T2_POST_1_8); //Do we need to '&' it with something
        	PR2bits.PR2 = MC_timer_initSubFun(interrupt_value);
        	break;

/*      case MC_TIMER_3:
        	if(MC_timer_initSubFun(interrupt_value) > MAX_8_BIT_PERIOD){ //16bit operation
            	OpenTimer3(T3_PS_1_8 & T3_SOURCE_FOSC_4, 0x00); //Need to '&' it with.
            	PR3bits.PR3 = MC_timer_initSubFun(interrupt_value); // NEEDS proper register
        	}
        	else{ //8bit operation
            	OpenTimer3(T3_PS_1_8 & T3_SOURCE_FOSC_4,0x00); //Need to '&' it with      16/8bit R/W operation ****
            	PR3bits.PR3 = MC_timer_initSubFun(interrupt_value); // NEEDS proper register
        	}
        	break;
       	 */
    	case MC_TIMER_4:
        	/* Timer frequency is defined as follows:
         	*
         	* FreqT = (1/PreScaler) * (FreqOSC/4) * (1/PostScaler)
         	*
         	* With FreqOSC being the frequency of the internal or external oscillator,
         	* PreScaler is the first argument, and Post is the second*/
        	PR4bits.PR4 = MC_timer_initSubFun(interrupt_value); 	 
       	    // FreqT = (1/PreScaler) * (FREQUENCY/4) * (1/PostScaler)
        	OpenTimer4(T4_PS_1_1 & T4_POST_1_8);
        	break;    
	}
}
  uint8_t MC_timer_getStatus(MC_timer_E timer)
  { // returns current count/ period of time accumulated
  	uint8_t returnVal = 0;
    switch(timer)
    {
 	 
      	//case MC_TIMER_1:
        //     	return TMR1; // 16bit return, ask if return H & L bits instead
      	//break;
      	case MC_TIMER_2:
          	returnVal = TMR2;
      	    break;
      //	case MC_TIMER_3:
       //   	return TMR3; // 16bit return
      //	break;

      	case MC_TIMER_4:
          	returnVal = TMR4;
      	    break;
  	}
    return returnVal;
  }