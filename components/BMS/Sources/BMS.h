/* 
 * File:   BMS.h
 * Author: James Moretti
 */

#ifndef BMS_H
#define	BMS_H

#include "config.h"
#include "../../../shared/timer/timer.h"
#include "CANInterface.h"

/*
 * Struct to represent a single cell of a battery
 */
typedef struct {
    int mVolts;
    int timeStarted;
    unsigned int discharge:1;
} Cell;

/*********************************************************************************
 * Name        : balanceCells
 * Description : Balances voltage of charging battery cells by discharging high voltage cells
 * Pre         : Timer is set up, Array of cell values needs to be populated.
 * @param      : Array of battery cells
 * @return     : None
 *
 * The idea here is that some cells will charge faster than others. To keep all
 * the cells at a similar charge, we bleed off some of the charge in the cells that
 * have charged faster (i.e. those with significantly higher voltage).
 *
 * The algorithm works as follows:
 * 1. Determine the cell with the lowest voltage.
 * 2. For each cell that isn't already discharging, mark the cell if its voltage
 *      is greater than the lowest cell voltage + some threshold.
 *      Save the current clock time to this cell.
 * 3. For each cell that is discharging, check if the minimum discharge time has
 *      elapsed since it started discharging. If so, stop discharging.
 *********************************************************************************/
void balanceCells(Cell*);

/********************************************************************************
 * Name         : minVoltage
 * Description  : Helper function that finds the lowest voltage in an array of cells.
 * Pre          :
 * @param       : Array of battery cells
 * @return      : Lowest cell voltage in array
 *
 * We ignore cells that are currently discharging because each cell's voltage reading
 * drops by an inconsistent and variable amount when discharging. We cannot accurately
 * account for this voltage drop, so we ignore discharging cells altogether.
 **********************************************************************************/
int minVoltage(Cell*);

//Transmits cell voltages from the stored data structure over CAN using the message ID DATA_XX
void transmitCells();

//Collects new cell data from the LTC, balances the cells, and writes discharge values to the LTC
void runBalance();

#endif	/* BMS_H */