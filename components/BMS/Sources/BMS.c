/*
 * File:   BMS.c
 * Author: James Moretti
 */
#include "BMS.h"

void balanceCells(Cell* battCell) {
    int i;
    int lowMV = minVoltage(battCell);

    // Find cells with high voltage. Stop discharging cells that have gone beyond discharge time
    for(i = 0; i < CELL_COUNT; i++) {
        if(battCell[i].discharge) { // Stop discharging cells
            if(getClockTime() - battCell[i].timeStarted > DISCHARGE_TIME_TICK) {
                battCell[i].discharge = 0;
            }
        }
        else { // Start discharging high voltage cells
            if(battCell[i].mVolts > lowMV + THRESHOLD_MV) {
                battCell[i].timeStarted = getClockTime();
                battCell[i].discharge = 1;
            }
        }
    }
}

int minVoltage(Cell* battCell) {
    int i;
    int min = battCell[0].mVolts;
    for(i = 1; i < CELL_COUNT; i++) {
        if(!battCell[i].discharge)
            if(battCell[i].mVolts < min)
                min = battCell[i].mVolts;
    }
    return min;
}

