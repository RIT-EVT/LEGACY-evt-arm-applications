/* 
 * File:   app.c
 * Author: Derek Gutheil <dkg8689@rit.edu>
 *
 * Created on September 8, 2016, 8:07 PM
 */

#include "app.h"
#include "app_BMS_stateMachine.h"

void app_init()
{
    //Initialize the app layer
}

void app_1ms()
{
    //Run any app specific 1ms cyclic tasks
    app_BMS_stateMachine_1ms();
}

void app_10ms()
{
    //Run any app specific 10ms cyclic tasks
    app_BMS_stateMachine_10ms();
}

void app_100ms()
{
    //Run any app specific 100ms cyclic tasks
    app_BMS_stateMachine_100ms();
}