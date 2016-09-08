/* 
 * File:   app_stateMachine.h
 * Author: Derek Gutheil <dkg8689@rit.edu>
 *
 * Created on September 8, 2016, 8:07 PM
 */

#ifndef APP_STATEMACHINE_H
#define	APP_STATEMACHINE_H

enum app_state {
  STATE_INIT = 0,
  STATE_1 = 1,
  STATE_2 = 2,
  STATE_3 = 3,
  STATE_4 = 4,
  STATE_ERR = 5,
  NUM_STATES
};

enum app_state current_app_state;

void app_stateMachine_init();
void app_stateMachine_1ms();
void app_stateMachine_10ms();
void app_stateMachine_100ms();

#endif	/* APP_STATEMACHINE_H */