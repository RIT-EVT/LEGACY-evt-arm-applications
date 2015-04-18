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

void main(void)
{
    //inits
    //int channels[8];
    //int len;
    serialInit(1); // Initializes serial to the baud rate specified by USART_BAUDRATE
    //SPIInit();
    //serialInit(1);
    CANInit(0);

    //inittimer();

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

    CANMessage messages[2];
    Message recievedMessage;
    //Main program loop
    while(1)
    {
        //bootloaderTest();'
        //CANRXDemo();
        //ADCDemo(channels, len);
        //lm35Demo();
        //serialDemo(2);

        //printf("This is a test derek \r\n");
        //ADSDemo(); //infinitely blocking

        if (CANRXMessageIsPending() != 0)
        {
            size_t numMessages = CANGet(messages, CANRXMessageIsPending());
            for(int i = 0; i<numMessages; i++){
                recievedMessage.ID = messages[i].addr;
                recievedMessage.data = messages[i].data;
                recievedMessage.dataLen = messages[i].numBytes;
                matchMessage(recievedMessage);
            }
        }
    }
}