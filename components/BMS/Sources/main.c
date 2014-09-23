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

const char * welcomeData[80] = "Welcome!\0";
void main(void)
{
    serialInit();
    serialPutString(welcomeData);
    serialDemo(); // just a demo of uart. Blocking.
    
    //Main program loop
    while(1)
    {
    }
}