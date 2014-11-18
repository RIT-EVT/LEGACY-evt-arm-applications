/*
 * File:   Timers.c
 * Author: MarkSwamy
 *
 * Created on October 20, 2014, 8:00 PM
 */

#include <Timers.h>
#include <stdio.h>
#include <math.h>
#include "Timers.h"


int i;

void inittimer(){

   // printf("Initializing timer...");
    //printf(" Choose your prescalar assignment n = 0 to 7 -> 1 : 2^n ")


   OpenTimer0(T0_PS_1_1 & T0_8BIT & TIMER_INT_ON & T0_EDGE_FALL & T0_SOURCE_INT);

    INTCONbits.PEIE = 1;
    INTCONbits.GIE = 1;
   
    
    /*/INTCONbits.TMR0IE = 1;
    T0CONbits.TMR0ON = 1;

   //RGPU = 1; //PORTB pull-up resistors are disabled
    //INTEDG = 0; //Set the interupt on the falling edge of clock
    T0CONbits.T0CS = 0; //Timer0 Clock Source Select Bit (0 is set to internal clock
    T0CONbits.T0SE = 0;// Use falling edge of clock.
    T0CONbits.PSA = 0; // Prescalar assignment bit (Prescaler is assigned to the TMR0 timer)
    T0CONbits.T0PS2 = 1; // Prescaler rate select bit
    T0CONbits.T0PS1 = 1; // Prescaler rate select bit
    T0CONbits.T0PS0 = 1; // Prescaler rate select bit*/


}

void interrupt ISR(){
    
    if (TMR0IF == 1){
        i = i+1; 
  TMR0IF == 0;
    }
                 } 
    
    
    
    
    //8 MHz default clock

    //TMR0ON = 1;

















