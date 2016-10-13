/* 
 * File:   app_network_stateMachine.c
 * Author: Derek Gutheil <dkg8689@rit.edu>
 *
 * Created on October 8, 2016
 */

#include "app_network_stateMachine.h"
#include "app_network.h"
 
/* ===========================================================================================================================
 * Private module variables
 * ===========================================================================================================================
*/
app_network_state_E currentState = APP_NETWORK_INIT;
app_network_state_E nextState = APP_NETWORK_INIT;
bool stateChanged = false;

app_network_state_transition_E transitionReason;


/* ===========================================================================================================================
 * Private module function declarations
 * ===========================================================================================================================
*/


/* ===========================================================================================================================
 *  Module function definitions
 * ===========================================================================================================================
*/

void app_network_stateMachine()
{
    
    //entry functions --------------------------------------------------------------
    if (stateChanged)
    {
        app_network_initState();
        stateChanged = false;
    }
    else
    {
        // There was no state change, don't run the entry functions
    }

    //periodic functions -----------------------------------------------------------
    app_network_processState();
    

    //exit functions ---------------------------------------------------------------
    if (stateChanged)
    {
        app_network_exitState();
    }
    else
    {
        // There was no state change, don't run the exit functions
    }
    
}


void app_network_initState()
{
    //kick off any asynchronous tasks for each state
    switch(currentState)
    {
        case APP_NETWORK_INIT:
            //update: don't do anything, the app will enter its init on its own
            //app_network_init(); //open CAN, start listening for other devices, etc.
            break;
        case APP_NETWORK_ISOLATED:
            //start listening for GTW? might have already happened
            break;
        case APP_NETWORK_NEGOTIATIONS:
            app_network_startNegotiations();
            break;
        case APP_NETWORK_NETWORKED:
            app_network_beginTransmitting();
            break;
        case APP_NETWORK_QUIET:
            app_network_stopTransmitting();
            break;

        /*
         * We should never get here
        */
        default:
            break;
    }
}


void app_network_processState()
{
    
    switch(currentState)
    {
        case APP_NETWORK_INIT:
            
            //check to see if the init functions are done
            if (app_network_getInitSuccess())
            {
                //This state is over, lets get out of here!
                nextState = APP_NETWORK_ISOLATED;
                
                //this is just for debugging purposes, serves no practical purpose
                transitionReason = APP_NETWORK_TRANSITION_INIT_SUCCESS;
            }
            break;
            
        case APP_NETWORK_ISOLATED:
            
            //check to see if we have heard from the GTW
            if (app_network_isGTWPresent())
            {
                //This state is over, lets get out of here!
                nextState = APP_NETWORK_NEGOTIATIONS;
                
                //this is just for debugging purposes, serves no practical purpose
                transitionReason = APP_NETWORK_TRANSITION_GTW_CONT;
            }
            break;
            
        case APP_NETWORK_NEGOTIATIONS:
            
            //check to see if the GTW has told us to start transmitting
            if (app_network_getTransmitRequestStatus())
            {
                //This state is over, lets get out of here!
                nextState = APP_NETWORK_NETWORKED;
                
                //this is just for debugging purposes, serves no practical purpose
                transitionReason = APP_NETWORK_TRANSITION_GTW_TRANS;
            }
            else if (app_network_getQuietRequestStatus())
            {
                //This state is over, lets get out of here!
                nextState = APP_NETWORK_QUIET;
                
                //this is just for debugging purposes, serves no practical purpose
                transitionReason = APP_NETWORK_TRANSITION_GTW_QUIET;
            }
            else if (app_network_isGTWPresent() == false)
            {
                //GTW has left the bus, lets go back to isolated
                nextState = APP_NETWORK_ISOLATED;
                
                //this is just for debugging purposes, serves no practical purpose
                transitionReason = APP_NETWORK_TRANSITION_TIME_OUT;
            }
            break;
            
        case APP_NETWORK_NETWORKED:
            
            //check to see if the GTW has told us to go quiet
            if (app_network_getQuietRequestStatus())
            {
                //This state is over, lets get out of here!
                nextState = APP_NETWORK_QUIET;
                
                //this is just for debugging purposes, serves no practical purpose
                transitionReason = APP_NETWORK_TRANSITION_GTW_QUIET;
            }
            else if (app_network_isGTWPresent() == false)
            {
                //GTW has left the bus, lets go back to isolated
                nextState = APP_NETWORK_ISOLATED;
                
                //this is just for debugging purposes, serves no practical purpose
                transitionReason = APP_NETWORK_TRANSITION_TIME_OUT;
            }
            break;

        case APP_NETWORK_QUIET:
            
            //check to see if the GTW has told us to start transmitting
            if (app_network_getTransmitRequestStatus())
            {
                //This state is over, lets get out of here!
                nextState = APP_NETWORK_NETWORKED;
                
                //this is just for debugging purposes, serves no practical purpose
                transitionReason = APP_NETWORK_TRANSITION_GTW_TRANS;
            }
            else if (app_network_isGTWPresent() == false)
            {
                //GTW has left the bus, lets go back to isolated
                nextState = APP_NETWORK_ISOLATED;
                
                //this is just for debugging purposes, serves no practical purpose
                transitionReason = APP_NETWORK_TRANSITION_TIME_OUT;
            }
            break;
            
        default:
            /*
             * We should never get here, if we do we set the state enum to an illegal value, reset it to a safe state
            */
            break;
    }
    
    //if we changed the state, make sure we let the exit and entry functions know!
    if (currentState != nextState)
    {
        stateChanged = true;
    }
    
}

void app_network_exitState()
{
    switch(currentState)
    {
        case APP_NETWORK_INIT:

            break;
        case APP_NETWORK_ISOLATED:

            break;
        case APP_NETWORK_NEGOTIATIONS:

            break;
        case APP_NETWORK_NETWORKED:

            break;
        case APP_NETWORK_QUIET:

            break;

        /*
         * We should never get here
        */
        default:
            break;
    }
    
    
    //update the current state to the next desired state!
    currentState = nextState;
}




//a couple of getters
//might get rid of these
app_network_state_E app_network_getState()
{
    return currentState;
}

app_network_state_transition_E app_network_getTransition()
{
    return transitionReason;
}