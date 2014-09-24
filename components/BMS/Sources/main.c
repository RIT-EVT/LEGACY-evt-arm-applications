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
#include <usart.h>
#include <stdio.h>
#include <stdlib.h>
#include "serial.h"

void main(void)
{
    serialInit(); // Initializes serial to the baud rate specified by USART_BAUDRATE
    serialDemo(); // A demo of uart. infinitely Blocking.
    
    //Main program loop
    while(1)
    {
    }
}