/* 
 * File:   Timer_Test.c
 * Author: James Moretti
 */

#include <stdio.h>
#include "../../../shared/timer/timer.h"

#include <math.h>       /* sqrt */

// Stolen directly from cplusplus.com. Sue me.
int frequency_of_primes (int n) {
    int i,j;
    int freq=n-1;
    for (i=2; i<=n; ++i) for (j=sqrt(i);j>1;--j) if (i%j==0) {--freq; break;}
    return freq;
}

int main() {
    int t = getClockTime();

    printf("Doing some silly calculation...\n");

    frequency_of_primes(1000);

    printf("Processor cycles to complete: %lu\n", getClockTime() - t);
    
    return 0;
}
