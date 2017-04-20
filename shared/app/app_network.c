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
bool networkInitSuccess = false;
app_network_GTWStatus_E networkGTWStatus = APP_NETWORK_GTW_NO_CONTACT;

bool networkGTWTransmitRequested = false;
bool networkGTWQuietRequested = false;

bool networkNegotiate = false;
bool networkTransmit = false;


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
    networkInitSuccess = true;
}

void app_network()
{
    //listen for the GTW
    //if (IO_Network_isGTWPresent())
    //{
    networkGTWStatus = APP_NETWORK_GTW_CONTACT;
    //}
    //Check if the timer has expired
    // if it has, set networkGTWStatus to timeout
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
        networkGTWTransmitRequested = true;
        networkGTWQuietRequested= false;
    //else if (IO_Network_transmit_requested() == false)
        networkGTWTransmitRequested = false;
        networkGTWQuietRequested= true;
}



bool app_network_getInitSuccess()
{
    return networkInitSuccess;
}

bool app_network_isGTWPresent()
{
    if(networkGTWStatus == APP_NETWORK_GTW_CONTACT)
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
    return networkGTWTransmitRequested;
}

bool app_network_getQuietRequestStatus()
{
    return networkGTWQuietRequested;
}

bool app_network_startNegotiations()
{
    networkNegotiate = true;
    return true;
}

bool app_network_beginTransmitting()
{
    networkTransmit = true;
    return true;
}

bool app_network_stopTransmitting()
{
    networkTransmit = false;
    return true;
}


void app_network_1ms()
{
    app_network_BMS0_temp1();
    app_network_BMS0_temp2();
    app_network_BMS1_temp1();
    app_network_BMS1_temp2();
    app_network_BMS2_temp1();
    app_network_BMS2_temp2();
    app_network_BMS3_temp1();
    app_network_BMS3_temp2();
    app_network_BMS0_module_discharge();

    return;
}


void app_network_10ms()
{
    app_network_IMU_altimeter();

    return;
}


void app_network_100ms()
{
    app_network_IMU_accelerations();
    app_network_IMU_angular_positions();
    app_network_IMU_gyro();
    app_network_IMU_magnetometer();
    app_network_IMU_orientation();
    app_network_BMS0_module_voltages1();
    app_network_BMS0_module_voltages2();
    app_network_BMS0_module_voltages3();
    app_network_BMS0_module_voltages4();
    app_network_BMS0_module_voltages5();
    app_network_BMS0_module_voltages6();
    app_network_BMS0_pack_info();


    /* EXAMPLE
     * app_network_BMS0_module_voltages2();
    */
    return;
}


void app_network_BMS0_module_voltages2() 
{
    io_network_BMS0_module_voltages2_S data;
    uint16_t cell_voltages[30];
    app_BMS_getCellVoltages(&cell_voltages);

    data.module_v5 = cell_voltages[4];
    data.module_v6 = cell_voltages[5];
    data.module_v7 = cell_voltages[6];
    data.module_v8 = cell_voltages[7];

    io_network_processFrame(IO_NETWORK_BMS0_MODULE_VOLTAGES2, &data);
    return;
}