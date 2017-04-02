/*
 * File: IO_networkManager.c
 * Created: 4/1/2017
 *
 * Responsible for collecting data from other applications and packaging the
 * data into formatted frames for transmission on the CAN bus.
*/

#include "IO_networkManager.h"
#include "IO_CAN.h"

/* ============================================================================
 * Enumerated Type Definitions
 * ============================================================================
*/


/* ============================================================================
 * Private Module Variables
 * ============================================================================
*/


/* ============================================================================
 * Private Module Function Declarations
 * ============================================================================
*/


/* ============================================================================
 * Module Function Definitions
 * ============================================================================
*/

/* Initializes the network manager IO layer. */
void io_networkManager_init()
{
    return;
}


/* Instructs the network manager to package a CAN data frame formatted based on
 * a CAN ID with data collected from an application. */
void io_networkManager_packageFrame(uint16_t id, uint8_t * data)
{
    return;
}
