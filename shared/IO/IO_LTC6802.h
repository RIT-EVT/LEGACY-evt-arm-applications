/* 
 * File:   IO_LTC6802.h
 *
 * Created on March 31, 2016, 10:07 PM
 */

#ifndef IO_LTC6802_H
#define IO_LTC6802_H

#include "EVT_std_includes.h"

/* ===========================================================================================================================
 * Public precompiler definitions
 * ===========================================================================================================================
*/

/* ===========================================================================================================================
 * Public Enumerated type definitions
 * ===========================================================================================================================
 */


/* ===========================================================================================================================
 * Public Structure definitions
 * ===========================================================================================================================
 */

 
/* CELL VOLTAGES */
typedef union {
    struct {
        uint16_t value;
    };
    struct {
        uint8_t lowBits;
        uint8_t highBits;
    };
} io_ltc6802_cellV;

typedef struct io_ltc6802_voltageData
{
    io_ltc6802_cellV *allCellVoltages;
    uint8_t           length;
    
} io_ltc6802_voltageData;


/* ===========================================================================================================================
 * Public function declarations
 * ===========================================================================================================================
 */
void io_ltc6802_updateDischargeStatus(uint16_t *cells);
void io_ltc6802_setNumBoards(uint8_t numBoards);
io_ltc6802_cellV* io_ltc6802_getCellVoltages();
void io_ltc6802_stateMachine();
void io_ltc6802_init();
void io_ltc6802_setTOS(uint8_t tos);
void io_ltc6802_setVMODE(uint8_t vmode);

/* For board validation */
void io_ltc6802_testLTC();

#endif    /* IO_LTC6802_H */

