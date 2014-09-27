/*
 * File:   main.c
 * Author: derekkg
 *
 * Created on September 20, 2014, 1:37 PM
 */

#include "config.h"
#include <xc.h>
#include "LED.h"
#include "serial.h"
#include "sensors.h"

void main(void)
{
    //Demos that show the hardware that we currently have working
    //Comment out the ones you don't want

    //LED Demo
    //LEDDemo();

    //Serial Demo
    serialInit(); // Initializes serial to the baud rate specified by USART_BAUDRATE
    initPortA0();
    initAD();
    lm35Demo();
    serialDemo(); // A demo of uart. infinitely Blocking.
    
    //Main program loop
    while(1)
    {
    }
}