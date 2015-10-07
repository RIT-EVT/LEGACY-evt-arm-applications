#include "SPI_Driver.h"

void SPIInit()
{
    TRISB7 = 0; //Set RB7 to output
    TRISA0 = 0; //Set RA0 to output
    setCS(HIGH, SPI_LINEAR); //make sure CSs start high
    setCS(HIGH, SPI_ADC1);
    CloseSPI(); //make sure nothing else has the SPI in use
    OpenSPI(SPI_SYNC_MODE, SPI_MODE, SPI_SAMPLE_MODE); // init SPI with parameters from config.h

    TRISB4 = 0; //Set RB4 to output (start pin)
    ANSEL4 = 0; //set AN4 (RA5) to 0 in order to make it a digital input
    TRISA5 = 1; //Set RA5 to input (!DRDY)
    TRISB6 = 0; //Set RB6 to output (!RESET)
}

void SPIWrite(unsigned char * data_out, unsigned int data_len)
{
#if (SPI_EN)
    int i;
    for(i = 0; i < data_len; i++)
    {
        WriteSPI(data_out[i]);
    }
#endif
}

void SPIRead(unsigned char * data_in, unsigned int data_len)
{
    int i;
    for(i = 0; i < data_len; i++)
    {
        data_in[i] = ReadSPI();
    }
}

void setCS(unsigned int digVal, unsigned char device)
{
    if (device == SPI_LINEAR)
    {
        //RB7
        LATBbits.LATB7 = digVal;
    }
    else if (device == SPI_ADC1)
    {
        //RA0
        LATAbits.LATA0 = digVal;
    }
}