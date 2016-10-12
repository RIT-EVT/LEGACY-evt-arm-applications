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
	APP_NETWORK_NUM_STATES
} app_network_GTWStatus_E;


/* ===========================================================================================================================
 * Private module variables
 * ===========================================================================================================================
*/
bool initSuccess = false;
app_network_GTWStatus_E GTWStatus = APP_NETWORK_GTW_NO_CONTACT;

bool GTW_transmit = false;
bool GTW_quiet = false;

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
    
    //check to see the transmit status
    
    //if (IO_Network_transmit())
        GTW_transmit = true;
        GTW_quiet = false;
    //else if (IO_Network_transmit() == false)
        GTW_transmit = false;
        GTW_quiet = true;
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

bool app_network_getTransmitStatus()
{
    return GTW_transmit;
}

bool app_network_getQuietStatus()
{
    return GTW_quiet;
}