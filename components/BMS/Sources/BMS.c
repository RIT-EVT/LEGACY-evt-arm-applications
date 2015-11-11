/*
 * File:   BMS.c
 * Author: James Moretti
 */
#include "BMS.h"
#include "LTC6802-1.h"
#include "Timers_Driver.h"

/* Global Variables ------------------------*/
Cell batteryCells[CELL_COUNT];
cellV cellVoltages[CELL_COUNT];
unsigned short dcc;

void balanceCells(Cell* battCell) {
    int i;
    int lowMV = minVoltage(battCell);

    // Find cells with high voltage. Stop discharging cells that have gone beyond discharge time
    for(i = 0; i < CELL_COUNT; i++) {
        if(battCell[i].discharge) { // Stop discharging cells
            if(getTimePassed() - battCell[i].timeStarted > DISCHARGE_TIME_MS) { //todo: convert DISCHARGE_TIME_MS to a variable to make it easier for josh to tune params
                battCell[i].discharge = 0;
            }
        }
        else { // Start discharging high voltage cells
            if(battCell[i].mVolts > lowMV + THRESHOLD_MV) { //todo: convert to param for tuning for Josh
                /*sendValue((i), 0xde);
                sendValue((i), lowMV);
                sendValue((i), THRESHOLD_MV);
                sendValue((i), lowMV + THRESHOLD_MV);
                sendValue((i), battCell[i].mVolts);
                sendValue((i), 0xed);
                */
                battCell[i].timeStarted = getTimePassed();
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
#if (DEBUG_BMS_CAN)
        Cell batteryCells[CELL_COUNT];
        for(int i = 0; i < CELL_COUNT; i++) {
            batteryCells[i].mVolts = i*100;
        }
#endif
        //actually send that data
        for(int i = 0; i < CELL_COUNT; i++) {
            sendValue((DS_DATA_START + i), batteryCells[i].mVolts);
            //sendValue((DS_DATA_START + i), i);
        }
    }
}

void runBalance()
{
    dcc = 0; //clear the dcc

    readCells(cellVoltages); //LTC function
    //transfer cell voltage value from the struct returned by the LTC to the Battery cells struct
    for (int i = 0; i < CELL_COUNT; i++)
    {
        batteryCells[i].mVolts = cellVoltages[i].Value;
    }

#if !(BALANCE_DISABLE)
    balanceCells(batteryCells);

    //build the dcc from the battery cells struct
    for (int i = 0; i < CELL_COUNT; i++)
    {
        dcc |= (unsigned short)(batteryCells[i].discharge << i);
    }
#endif

    //write the new dcc to the LTC to begin discharging
    writeConfig(dcc);
}