/* 
 * File:   IO_GPIO_test.c
 *
 * Created on December 8, 2016, 2:52 PM
 */

#include "IO_GPIO_test.h"
#include "MC_board.h"
#include "MC_GPIO.h"

/* ===========================================================================================================================
 * Private module variables
 * ===========================================================================================================================
*/
uint8_t i;
/* ===========================================================================================================================
 * Private module function declarations
 * ===========================================================================================================================
*/

/* ===========================================================================================================================
 *  Module function definitions
 * ===========================================================================================================================
*/
uint8_t IO_GPIO_test_init()
{
    MC_pin_setDirection(MC_BOARD_LED4, MC_PIN_OUTPUT);
    i = 0;
    return 0;
}

uint8_t IO_GPIO_test_run()
{
    /* either one of the following work for this test */
    //MC_PIN_STATES_E prev = MC_GPIO_getOutputValue(MC_BOARD_CS_ADC);
    MC_PIN_STATES_E prev = MC_GPIO_read(MC_BOARD_LED4);
    
    MC_PIN_STATES_E next;
    
    if (i == 5)
    {
        //If CS_P is high, toggle CS_ADC
        next = !prev;
        i = 0;
    }
    else
    {
        //If CS_P is low, leave CS_ADC at the value it is
        next = prev;
        i++;
    }
        
    uint8_t error = MC_GPIO_write(MC_BOARD_LED4, next);
    return error;
}