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


void transmitCells()
{
    if (CAN_transmitData) //if the GTW has told us to transmit data
    {
        //just init a fake cell array to send data
        Cell battCell[CELL_COUNT];
        for(int i = 0; i < CELL_COUNT; i++) {
            battCell[i].mVolts = i*100;
        }

        //actually send that data
        for(int i = 0; i < CELL_COUNT; i++) {
            sendValue((DATA_01 + i), battCell[i].mVolts);
        }
    }
}
