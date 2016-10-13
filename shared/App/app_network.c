/* 
 * File:   app_network.c
 * Author: Derek Gutheil <dkg8689@rit.edu>
 *
 * Created on October 8, 2016
 */

#include "app_network.h"
#include "app_network_stateMachine.h"
 
/* ===========================================================================================================================
 * Public Enumerated type definitions
 * ===========================================================================================================================
*/
typedef enum app_network_GTWStatus_E
{
	APP_NETWORK_GTW_NO_CONTACT  = 0,
	APP_NETWORK_GTW_CONTACT     = 1,
	APP_NETWORK_GTW_TIMEDOUT    = 2,
	APP_NETWORK_GTW_NUM_STATES
} app_network_GTWStatus_E;



/* ===========================================================================================================================
 * Private module variables
 * ===========================================================================================================================
*/
bool initSuccess = false;
app_network_GTWStatus_E GTWStatus = APP_NETWORK_GTW_NO_CONTACT;

bool GTW_transmit_requested= false;
bool GTW_quiet_requested= false;

bool negotiate, transmit = false;


/* ===========================================================================================================================
 * Private module function declarations
 * ===========================================================================================================================
*/


/* ===========================================================================================================================
 *  Module function definitions
 * ===========================================================================================================================
*/
void app_network_init()
{
    //do stuff for the network init state here!
    //such as Initializing CAN communications (HW set up, data structures, etc.)
    
    //This is gonna be tricky, we are going to have to ask the other apps for a data structure that has all the data types they are going to send.
    //Then we will have to store that in some internal structure
    
    //start a timer to use for the GTW timeout
    
    //if this has been done, lets set a flag saying so
    initSuccess = true;
}

void app_network()
{
    //listen for the GTW
    //if (IO_Network_isGTWPresent())
    //{
    GTWStatus == APP_NETWORK_GTW_CONTACT;
    //}
    //Check if the timer has expired
    // if it has, set GTWStatus to timeout
    // if it has not, check for a message from the GTW
            // If there is a message, reset the timer
            // If there is not, do nothing
    
    
    //check the transmit status
    //if yes:
        //ask the apps for updates
    //if not:
        //do nothing
    
    
    //update the requests from GTW...
    //if (IO_Network_transmit_requested())
        GTW_transmit_requested = true;
        GTW_quiet_requested= false;
    //else if (IO_Network_transmit_requested() == false)
        GTW_transmit_requested = false;
        GTW_quiet_requested= true;
}



bool app_network_getInitSuccess()
{
    return initSuccess;
}

bool app_network_isGTWPresent()
{
    if(GTWStatus == APP_NETWORK_GTW_CONTACT)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool app_network_getTransmitRequestStatus()
{
    return GTW_transmit_requested;
}

bool app_network_getQuietRequestStatus()
{
    return GTW_quiet_requested;
}

bool app_network_startNegotiations()
{
    negotiate = true;
    return true;
}

bool app_network_beginTransmitting()
{
    transmit = true;
    return true;
}

bool app_network_stopTransmitting()
{
    transmit = false;
    return true;
}