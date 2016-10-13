/* 
 * File:   app_network.h
 * Author: Derek Gutheil <dkg8689@rit.edu>
 *
 * Created on October 8, 2016
 */

#ifndef APP_NETWORK_H
#define APP_NETWORK_H

#include <EVT_includes.h>

/* ===========================================================================================================================
 * Public Enumerated type definitions
 * ===========================================================================================================================
*/


/* ===========================================================================================================================
 * Public Structure definitions
 * ===========================================================================================================================
*/


/* ===========================================================================================================================
 * Public function declarations
 * ===========================================================================================================================
*/
void app_network_init();
void app_network();

bool app_network_getInitSuccess();
bool app_network_isGTWPresent();
bool app_network_getTransmitRequestStatus();
bool app_network_getQuietRequestStatus();
bool app_network_startNegotiations();
bool app_network_beginTransmitting();
bool app_network_stopTransmitting();



#endif    /* APP_NETWORK_H */