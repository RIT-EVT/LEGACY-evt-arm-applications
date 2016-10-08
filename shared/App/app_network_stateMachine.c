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
app_network_state_E app_network_state_current;
app_network_state_transition_E app_network_state_transition;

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
    switch(app_network_state_current)
    {
        case APP_NETWORK_INIT:
            /*
             * Run all state specific code
            */
            app_network_init();

            /*
             * Process transitions out of this state
            */
            switch (app_network_state_transition)
            {
                case APP_NETWORK_TRANSITION_INIT_SUCCESS:
                    app_network_state_current = APP_NETWORK_ISOLATED;
                    break;
                default:
                    //NO change of state
                    break;
            }

            /*
             * This state is over, leave the whole state proccessing switch statement
            */
            break;
        case APP_NETWORK_ISOLATED:
            /*
             * Run all state specific code
            */
            app_network_isolated();

            /*
             * Process transitions out of this state
            */
            switch (app_network_state_transition)
            {
                case APP_NETWORK_TRANSITION_GTW_CONT:
                    app_network_state_current = APP_NETWORK_NEGOTIATIONS;
                    break;
                default:
                    //NO change of state
                    break;
            }

            /*
             * This state is over, leave the whole state proccessing switch statement
            */
            break;
        case APP_NETWORK_NEGOTIATIONS:
            /*
             * Run all state specific code
            */
            app_network_negotiations();

            /*
             * Process transitions out of this state
            */
            switch (app_network_state_transition)
            {
                case APP_NETWORK_TRANSITION_TIME_OUT:
                    app_network_state_current = APP_NETWORK_ISOLATED;
                    break;
                case APP_NETWORK_TRANSITION_GTW_TRANS:
                    app_network_state_current = APP_NETWORK_NETWORKED;
                    break;
                case APP_NETWORK_TRANSITION_GTW_QUIET:
                    app_network_state_current = APP_NETWORK_QUIET;
                    break;
                default:
                    //NO change of state
                    break;
            }

            /*
             * This state is over, leave the whole state proccessing switch statement
            */

            break;
        case APP_NETWORK_NETWORKED:
            /*
             * Run all state specific code
            */
            app_network_networked();

            /*
             * Process transitions out of this state
            */
            switch (app_network_state_transition)
            {
                case APP_NETWORK_TRANSITION_TIME_OUT:
                    app_network_state_current = APP_NETWORK_ISOLATED;
                    break;
                case APP_NETWORK_TRANSITION_GTW_QUIET:
                    app_network_state_current = APP_NETWORK_QUIET;
                    break;
                default:
                    //NO change of state
                    break;
            }

            /*
             * This state is over, leave the whole state proccessing switch statement
            */

            break;
        case APP_NETWORK_QUIET:
            /*
             * Run all state specific code
            */
            app_network_quiet();

            /*
             * Process transitions out of this state
            */
            switch (app_network_state_transition)
            {
                case APP_NETWORK_TRANSITION_TIME_OUT:
                    app_network_state_current = APP_NETWORK_ISOLATED;
                    break;
                case APP_NETWORK_TRANSITION_GTW_TRANS:
                    app_network_state_current = APP_NETWORK_NETWORKED;
                    break;
                default:
                    //NO change of state
                    break;
            }

            /*
             * This state is over, leave the whole state proccessing switch statement
            */
            break;
        
        /*
         * We should never get here, if we do we set the state enum to an illegal value, reset it to a safe state
        */
        default:
            app_network_state_current = APP_NETWORK_ISOLATED;
            break;
    }
}


app_network_state_E app_network_getState()
{
    return app_network_state_current;
}

app_network_state_transition_E app_network_getTransition()
{
    return app_network_state_transition;
}

int app_network_setTransition(app_network_state_transition_E transition)
{
    app_network_state_transition = transition;
    return 0;
}