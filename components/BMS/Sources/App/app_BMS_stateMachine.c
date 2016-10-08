/* 
 * File:   app_BMS_stateMachine.c
 * Author: Derek Gutheil <dkg8689@rit.edu>
 *
 * Created on September 8, 2016, 8:07 PM
 */

#include "app_BMS_stateMachine.h"

void app_BMS_stateMachine_init()
{
    
}


void app_BMS_stateMachine_1ms()
{
    switch(current_app_state)
    {
        case STATE_INIT:
            //do app init stuff
            
            //for demo purposes, just move through the SM
            current_app_state = STATE_1;
            break;
        case STATE_1:
            //do State 1 specific stuff that needs to run every 1 ms
            
            //for demo purposes, just move through the SM
            current_app_state = STATE_2;
            break;
        case STATE_2:
            //do State 2 specific stuff that needs to run every 1 ms
            
            //for demo purposes, just move through the SM
            current_app_state = STATE_3;
            break;
        case STATE_3:
            //do State 3 specific stuff that needs to run every 1 ms
            break;
        
        /*etc*/    
            
        default:
            current_app_state = STATE_ERR;
            break;
    } //End of state machine 
}

void app_BMS_stateMachine_10ms()
{
    switch(current_app_state)
    {
        case STATE_INIT:
            //do app init stuff
            break;
        case STATE_1:
            //do State 1 specific stuff that needs to run every 10 ms
            break;
        case STATE_2:
            //do State 2 specific stuff that needs to run every 10 ms
            break;
        case STATE_3:
            //do State 3 specific stuff that needs to run every 10 ms
            break;
        
        /*etc*/    
            
        default:
            current_app_state = STATE_ERR;
            break;
    } //End of state machine 
}

void app_BMS_stateMachine_100ms()
{
    switch(current_app_state)
    {
        case STATE_INIT:
            //do app init stuff
            break;
        case STATE_1:
            //do State 1 specific stuff that needs to run every 100 ms
            break;
        case STATE_2:
            //do State 2 specific stuff that needs to run every 100 ms
            break;
        case STATE_3:
            //do State 3 specific stuff that needs to run every 100 ms
            break;
        
        /*etc*/    
            
        default:
            current_app_state = STATE_ERR;
            break;
    } //End of state machine 
}