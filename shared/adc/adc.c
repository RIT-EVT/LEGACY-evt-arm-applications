/*
 * File:   adc.c
 * Author: mexezero
 */

#include "adc.h"

void configureADChannels(int* channels, int len)
{
    int i;
    for(i=0; i<len; i++)
    {
        switch(channels[i])
        {
            case 0:
                TRISAbits.TRISA0 = 1;
                ANCON0bits.ANSEL0 = 1;
            case 1:
                TRISAbits.TRISA1 = 1;
                ANCON0bits.ANSEL1 = 1;
            case 2:
                TRISAbits.TRISA2 = 1;
                ANCON0bits.ANSEL2 = 1;
            case 3:
                TRISAbits.TRISA3 = 1;
                ANCON0bits.ANSEL3 = 1;
            case 4:
                TRISAbits.TRISA5 = 1;
                ANCON0bits.ANSEL4 = 1;
            case 8:
                TRISBbits.TRISB1 = 1;
                ANCON1bits.ANSEL8 = 1;
            case 9:
                TRISBbits.TRISB4 = 1;
                ANCON1bits.ANSEL9 = 1;
            case 10:
                TRISBbits.TRISB0 = 1;
                ANCON1bits.ANSEL10 = 1;
            default:
                TRISAbits.TRISA0 = 1;
                ANCON0bits.ANSEL0 = 1;
        }
    }

}

void initAD(int* channels, int len)
{
	printf("Initializing A/D Conversion\n\r");

        //configure channels for A/D conversion
        configureADChannels(channels, len);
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


float convertAD(int channel)
{
	// Reference Voltage / 12 bit converter in mV
    float voltageMultiplier = 1000 * 2 / 4096.0;
    // Check conversion status bit and start if not running
    ADCON0bits.CHS = channel;
            
    if(!ADCON0bits.nDONE)
    {
            ADCON0bits.GO = 1;
    }
    // Wait for it to finish
    while(ADCON0bits.nDONE);
    return ADRES * voltageMultiplier;
}

void ADCDemo(int* channels, int len)
{
    int i;
    float vRes;
    //initAD(channels, length);
    for(i=0; i<len;i++){
        vRes = convertAD(channels[i]);
        printf("ADC Channel %d Result = %f\n",channels[i], vRes);
    }
    

}