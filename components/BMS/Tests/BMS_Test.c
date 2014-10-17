/*
 * File:   BMS_Test.c
 * Author: James Moretti
 *
 * Created on October 20, 2014
 *
 * Creates a and simulates virtual battery cell.
 * Provides a virtual environment we can test cell balancing functions in.
 */

#define UNIT_TESTING // Stops us from including micro controller code

#include <stdio.h>
#include <stdlib.h>
#include "../Sources/BMS.h"

#define NUM_CELLS (12)          // Number of cells in the battery
#define CHARGE_MOD_VARIANCE (20)// Used for charge scalar between (100 - this)% and 100%
#define MAX_VOLTAGE (4200)      // In mV
#define CHARGE_INCREMENT (20)  /* Amount of charge to add to battery per cycle, in mV.
                                  We scale this amount by te charge modifier for each cell,
                                  so smaller values will produce less variance while larger
                                  values will make the cell seem less balanced.
                                  This is purely a simulation issue.*/

// Defines for colored text
#define COLOR_RED       "\x1b[31m"
#define COLOR_YELLOW    "\x1b[33m"
#define COLOR_GREEN     "\x1b[32m"
#define COLOR_RESET     "\x1b[0m"

// Prototypes
void buildBattery(Cell*, float*);
void printCellVoltages(Cell*);
void printChargeMods(float*);
void chargeBattery(Cell*, float*);
char isBatteryCharged(Cell*);

int main(int argc, char** argv) {
    Cell battery[NUM_CELLS];
    float chargeRateMod[NUM_CELLS];
    srand( 100 ); // Hardcoded random value for consistency.

    // Initialize battery cell data
    buildBattery(battery, chargeRateMod);

    // Print initial values of the battery
    printCellVoltages(battery);
    printChargeMods(chargeRateMod);

    // Charge cells over time
    while(!isBatteryCharged(battery)) {
        chargeBattery(battery, chargeRateMod);  // Add charge
        balanceCells(battery);

        printCellVoltages(battery);
    }

    printCellVoltages(battery);

    return (EXIT_SUCCESS);
}

// initialize our virtual battery and random charge rate modifiers
void buildBattery(Cell* bat, float* cmod) {
    int i;
    for(i = 0; i < NUM_CELLS; i++) {
        bat[i].mVolts = 0;  //Initialize all cells to no charge
        bat[i].discharge = 0;
        cmod[i] = ((100.0f - CHARGE_MOD_VARIANCE) + (rand() % CHARGE_MOD_VARIANCE)) / 100.0f;
    }
}

// Print out battery cells in a readable way
// Red: discharging (aka not charging)
// Yellow: currently balancing
void printCellVoltages(Cell* bat) {
    printf("===Cell=Voltages==========================\n");
    int i;
    for(i = 0; i < NUM_CELLS; i++) {
        if(bat[i].discharge)
            printf(COLOR_RED);
        else
            printf(COLOR_YELLOW);
        printf("[%d]", bat[i].mVolts);
    }
    printf(COLOR_RESET);
    printf("\n");
    printf("==========================================\n");
    printf("\n");
}

// Print out battery cell charging scalars in a readable way
void printChargeMods(float* cmod) {
    printf("===Charge=Mods============================\n");
    int i;
    for(i = 0; i < NUM_CELLS; i++) {
        printf("[%.2f]", cmod[i]);
    }
    printf("\n");
    printf("==========================================\n");
    printf("\n");
}

// Add a constant amount of charge to each cell, scaling that amount by
// the individual cell's slightly variant charge rate
void chargeBattery(Cell* bat, float* cmod) {
    int i;
    for(i = 0; i < NUM_CELLS; i++) {
        if(!bat[i].discharge){
            bat[i].mVolts += CHARGE_INCREMENT * cmod[i];
        }
    }
}

// Check if battery is fully charged. Battery is fully charged if any cell exceeds MAX_VOLTAGE
char isBatteryCharged(Cell* bat) {
    int i;
    for(i = 0; i < NUM_CELLS; i++) {
        if(bat[i].mVolts >= MAX_VOLTAGE)
            return 1;
    }
    return 0;
}
