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

/* CELL TEMPERATURES */
typedef struct {
    int extTemp1;
    int extTemp2;
    int intTemp;
} io_ltc6802_tempArray;

/* ===========================================================================================================================
 * Public function declarations
 * ===========================================================================================================================
 */
void io_ltc6802_writeConfig(ltc6802_config_reg_group_S *configReg, uint8_t numBoards);
void io_ltc6802_readConfig(ltc6802_config_reg_group_S *configRead, uint8_t numBoards);
void io_ltc6802_readCells(io_ltc6802_cellV *cellVoltages, uint8_t numBoards);
void io_ltc6802_readTemp(io_ltc6802_tempArray *temperatures, uint8_t numBoards);

#endif    /* IO_LTC6802_H */

