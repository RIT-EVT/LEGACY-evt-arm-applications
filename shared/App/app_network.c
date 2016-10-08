/* 
 * File:   app_network.c
 * Author: Derek Gutheil <dkg8689@rit.edu>
 *
 * Created on October 8, 2016
 */

#include "app_network.h"
#include "app_network_stateMachine.h"
 
/* ===========================================================================================================================
 * Private module variables
 * ===========================================================================================================================
*/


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
    //once all that is done...
    app_network_setTransition(APP_NETWORK_TRANSITION_INIT_SUCCESS);
}
void app_network_isolated()
{
    //do stuff for the network isolated state here!
    
    //check to see if the GTW has made contact with us
    //if so...
    app_network_setTransition(APP_NETWORK_TRANSITION_GTW_CONT);
}
void app_network_negotiations()
{
    //do stuff for the network negotiations state here!
    
    //Talk with the GTW about my data types...

    //Did the GTW tell me to start transmitting?
    //if so...
    app_network_setTransition(APP_NETWORK_TRANSITION_GTW_TRANS);
    
    //what if the GTW told me to be quiet?
    //app_network_setTransition(APP_NETWORK_TRANSITION_GTW_QUIET);

    //actually I haven't heard from the GTW in some time...
    //app_network_setTransition(APP_NETWORK_TRANSITION_TIME_OUT);

}
void app_network_networked()
{
    //do stuff for the networked state here!
    
    //check if the other apps if they have data they want me to send...
    
    //Did the GTW tell me to be quiet?
    app_network_setTransition(APP_NETWORK_TRANSITION_GTW_QUIET);

    //actually I haven't heard from the GTW in some time...
    //app_network_setTransition(APP_NETWORK_TRANSITION_TIME_OUT);
}
void app_network_quiet()
{
    //do stuff for the networked state here!
    
    //Actually this state pretty much does nothing
    
    //Did the GTW tell me to start transmitting?
    //if so...
    //app_network_setTransition(APP_NETWORK_TRANSITION_GTW_TRANS);
   
    //actually I haven't heard from the GTW in some time...
    app_network_setTransition(APP_NETWORK_TRANSITION_TIME_OUT);
}