/* 
 * File:   app_network_stateMachine.h
 * Author: Derek Gutheil <dkg8689@rit.edu>
 *
 * Created on October 8, 2016
 */

#ifndef APP_NETWORK_STATEMACHINE_H
#define APP_NETWORK_STATEMACHINE_H

#include <EVT_includes.h>

/* ===========================================================================================================================
 * Public Enumerated type definitions
 * ===========================================================================================================================
*/
typedef enum app_network_state_E
{
	APP_NETWORK_INIT          = 0,
	APP_NETWORK_ISOLATED      = 1,
	APP_NETWORK_NEGOTIATIONS  = 2,
	APP_NETWORK_NETWORKED     = 3,
	APP_NETWORK_QUIET         = 4,
	APP_NETWORK_NUM_STATES
} app_network_state_E;

typedef enum app_network_state_transition_E //Available transitions
{
    APP_NETWORK_TRANSITION_NONE			 	= 0,
    APP_NETWORK_TRANSITION_INIT_SUCCESS     = 1, //Completed initialization routines
    APP_NETWORK_TRANSITION_GTW_CONT         = 2, //GTW establishes communications and is in the process or establishing data structures to be transfered
    APP_NETWORK_TRANSITION_TIME_OUT         = 3, //Some time period has passed with silence from the GTW
    APP_NETWORK_TRANSITION_GTW_TRANS        = 4, //The GTW has issued a "Begin Transmitting" Message
    APP_NETWORK_TRANSITION_GTW_QUIET        = 5, //The GTW has issued a "CAN Quiet" Message
} app_network_state_transition_E;


/* ===========================================================================================================================
 * Public Structure definitions
 * ===========================================================================================================================
*/



/* ===========================================================================================================================
 * Public function declarations
 * ===========================================================================================================================
*/
void app_network_stateMachine();
void app_network_initState();
void app_network_processState();
void app_network_exitState();

app_network_state_E app_network_getState();
app_network_state_transition_E app_network_getTransition();
int app_network_setTransition(app_network_state_E transition);


#endif    /* APP_NETWORK_STATEMACHINE_H */