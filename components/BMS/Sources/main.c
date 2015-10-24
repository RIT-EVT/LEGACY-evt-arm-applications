/*
 * File:   main.c
 * Author: derekkg
 *
 * Created on September 20, 2014, 1:37 PM
 */
#include "adc.h"
#include "config.h"
#include <xc.h>
#include "LED.h"
#include "serial.h"
#include "sensors.h"
#include "SPI_Driver.h"
#include "CANDriver.h"
#include "BatteryMonitorAndDischarger.h"
#include "ads1158.h"
#include "CANInterface.h"
#include "interrupts.h"

void init();

void main(void)
{
    /* Call all initialization functions */
    init();

    //Main program loop
    while(1)
    {
        //run the interrupt handler
        //interruptHandler();
        LTCDemo();
        //getMessagePollingDemo();
        //messageMatchDemo();

    }
}

void init()
{
    /* For now, UART can only be on if SPI is NOT on. See config.h for the SPI checking logic*/
#if (UART_EN)
    serialInit(1);
#endif

#if (SPI_EN)
    //initialize SPI, the LTC chip needs no initialization other than SPI being on
    SPIInit();
#endif

#if (CAN_EN)
    //initialize the CAN interface
    CANInterfaceInit();
#endif

    //turn the timer on
    //inittimer();

    //enable interrupts
    //initInterrupts();
    
}