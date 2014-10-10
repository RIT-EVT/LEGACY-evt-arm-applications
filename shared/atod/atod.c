/*
 * File:   atod.c
 * Author: mexezero
 */

#include "atod.h"

void initAD()
{
	printf("Initializing A/D Conversion");

	// Set AN0 (channel 0) as an analog channel
	ANCON0bits.ANSEL0 = 1;

	// Set right justification
	ADCON2bits.ADFM = 1;

	// Acquisition time
	ADCON2bits.ACQT = 4; // 4 = 8 Tad

	// Clock conversion
	ADCON2bits.ADCS = 2; // 2 = Fosc/32

	// Vref+
	ADCON1bits.VCFG = 2; // 2 = 2.0V

	// Vref-
	ADCON1bits.VNCFG = 0; // 0 = AVss (ground)

	// Analog Negative Channel
	ADCON1bits.CHSN = 0; // 0 = Channel 00 (AVss)

	ADCON0bits.ADON = 1;
}

float convertAD()
{
	// Reference Voltage / 12 bit converter in mV
    float voltageMultiplier = 1000 * 2 / 4096.0;
    // Check conversion status bit and start if not running
	if(!ADCON0bits.nDONE)
	{
		ADCON0bits.GO = 1;
	}
	// Wait for it to finish
	while(ADCON0bits.nDONE);
	return ADRES * voltageMultiplier;
}