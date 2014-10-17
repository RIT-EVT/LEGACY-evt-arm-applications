/*
 * File:   BMS_Test.c
 * Author: James Moretti
 *
 * This is the implementation of timer for testing on windows.
 */

#include "../../../shared/timer/timer.h"
#include <x86intrin.h>

#define PIK_CLOCKS_PER_SEC (8000000)  // 8Mhz

int getClockTime() {
    return __rdtsc();
}