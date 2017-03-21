/*
 * File:    MC_CAN.h
 * Date:    1/7/16
 */

#ifndef MC_CAN_H
#define MC_CAN_H

#include "EVT_std_includes.h"
#include "MC_register_defaults.h"

/* ===========================================================================================================================
 * Public precompiler definitions
 * ===========================================================================================================================
*/

/* ===========================================================================================================================
 * Public Enumerated type definitions
 * ===========================================================================================================================
 */
typedef enum mc_can_baud_E
{
    MC_UART_BAUD_DEFAULT,
    MC_UART_BAUD_125K,
    MC_UART_BAUD_250K,
    MC_UART_BAUD_500K,
    MC_UART_BAUD_1M,
} mc_can_baud_E;


/* ===========================================================================================================================
 * Public Structure definitions
 * ===========================================================================================================================
 */
typedef struct mc_can_frame_S
{
    union
    {
        struct
        {
            uint16_t addr;
        };
        struct
        {
            uint8_t addr3_10     :8;
            uint8_t addr0_2      :3;
            uint8_t              :5;
        };
    };
    
    uint8_t data[8];
    /* numBytes must be <= 8! */
    uint8_t numBytes             :4;
    
    /*This field is internal, does not affect the structure of the message itself, only affects transmit priority*/
    uint8_t priority             :2;
} mc_can_frame_S;


/* ===========================================================================================================================
 * Public function declarations
 * ===========================================================================================================================
 */

/* Sets the CAN module to its default configuration.
 * 
 * All other MC_CAN functions are undefined until this is called.
 *
 * Undefined:
 *  +   This function has already been called.
 */
void MC_CAN_init(mc_can_baud_E baudrate);


uint8_t MC_CAN_Transmit(mc_can_frame_S data);

#endif  /* MC_CAN_H */
