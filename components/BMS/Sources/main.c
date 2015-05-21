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

void main(void)
{
    //inits
    //int channels[8];
    //int len;
    serialInit(1); // Initializes serial to the baud rate specified by USART_BAUDRATE
    //SPIInit();
    CANInit(0);
    //CANInit(1); //CAN init that uses alternate CAN pins

    //inittimer();
    //initInterrupts();

    //initPortA0();
    //initAD();

    //Demos that show the hardware that we currently have working
    //Comment out the ones you don't want

    //LED Demo
    //LEDDemo();

    //Serial Demo
   /*/ serialInit(); // Initializes serial to the baud rate specified by USART_BAUDRATE
    initPortA0();
    initAD();
    lm35Demo();
    serialDemo(); // A demo of uart. infinitely Blocking.*/
    //inittimer();
    //lm35Demo();
    //serialDemo(1); // A demo of uart. infinitely Blocking.

    //len = 8;
    //int channels[8] = {0,1,2,3,4,8,9,10};
    //printf("ADC Demo has BEGUN\n\r");
    //initAD(channels, len);

    //Main program loop
    printf("Welcome derek!\r\n");
    while(1)
    {
        //interruptHandler();
        //printf("starting shit\n\r");
        //CANPackMessageDemo();
        //__delay_ms(1);
        //bootloaderTest();
        CANRXDemo();
        //CANTXDemo();
        //ADCDemo(channels, len);
        //lm35Demo();
        //serialDemo(2);

        //printf("This is a test derek \r\n");
        //ADSDemo(); //infinitely blocking
        //messageMatchDemo(); //infinitely Blocking
    }
}