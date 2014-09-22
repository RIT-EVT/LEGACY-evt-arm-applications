/*
 * File:   main.c
 * Author: derekkg
 *
 * Created on September 20, 2014, 1:37 PM
 */

#include "config.h"
#include <xc.h>
#include <pic18.h>
#include <delays.h>
#include <portb.h>
#include <usart.h>
#include <stdio.h>
#include <stdlib.h>

/* PIC Configuratings */
//__CONFIG(OSC, HS)
//#pragma config WDT = OFF
//#pragma config PBADEN = OFF
//#pragma config LVP = OFF
//#pragma config PWRT = ON
//#pragma config DEBUG= OFF

/* UART Global variables */
char message; // Used for receiving commands from the computer

void main(void)
{
    // Set all of PORTC as outputs. TX and RX must be set as outputs first
    TRISC=0x00;

    // Configure UART
    Open1USART(USART_TX_INT_OFF & USART_RX_INT_OFF & USART_ASYNCH_MODE &USART_EIGHT_BIT & USART_CONT_RX & USART_BRGH_HIGH, 51);
    Delay1KTCYx(4);
    while(1)
    {
        while(!DataRdy1USART());
        message=Read1USART();
        putc1USART(message);
        Delay1KTCYx(4);
    }
}

