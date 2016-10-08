/* 
 * File:   app_BMS_stateMachine.h
 * Author: Derek Gutheil <dkg8689@rit.edu>
 *
 * Created on September 8, 2016, 8:07 PM
 */

#ifndef APP_BMS_STATEMACHINE_H
#define    APP_BMS_STATEMACHINE_H

enum app_BMS_state {
	STATE_INIT = 0,
	STATE_1 = 1,
	STATE_2 = 2,
	STATE_3 = 3,
	STATE_4 = 4,
	STATE_ERR = 5,
	NUM_STATES
};

enum app_BMS_state current_app_state;

void app_BMS_stateMachine_init();
void app_BMS_stateMachine_1ms();
void app_BMS_stateMachine_10ms();
void app_BMS_stateMachine_100ms();

#endif    /* APP_BMS_STATEMACHINE_H */