/*
 * File:   taskManager.c
 * Author: Derek Gutheil <dkg8689@rit.edu>
 *
 * Created on September 8, 2016
 */
#include "taskManager.h"
#include "interruptHandler.h"
#include "HW.h"
#include "IO.h"
#include "dev.h"
#include "app.h"

unsigned long milliseconds = 0; //will overflow in 49.7 days

void taskManager_init()
{
    HW_init();
    IO_init();
    dev_init();
    app_init();
    init_interruptHandler();
}

void taskManager()
{
    ++milliseconds;
    if ( ! (milliseconds % 1 ) )
    {
        //switch case to get to a 1ms period
        HW_1ms();
        IO_1ms();
        dev_1ms();
        app_1ms();
    }
    
    if ( ! (milliseconds % 10 ) )
    {
        //switch case to get to a 10ms period
        HW_10ms();
        IO_10ms();
        dev_10ms();
        app_10ms();
    }
    
    if ( ! (milliseconds % 100 ) )
    {
        //switch case to get to a 100ms period
        HW_100ms();
        IO_100ms();
        dev_100ms();
        app_100ms();
    }
}