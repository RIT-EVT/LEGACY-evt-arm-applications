#include "SPI_Driver.h"

void SPIInit()
{
    TRISB7 = 0; //Set RB7 to output
    setCS(1); //Make sure RB7 starts high
    CloseSPI(); //make sure nothing else has the SPI in use
    OpenSPI(SPI_SYNC_MODE, SPI_MODE, SPI_SAMPLE_MODE); // init SPI with parameters from config.h
}

void SPIWrite(unsigned char * data_out, unsigned int data_len)
{
    int i;
    for(i = 0; i < data_len; i++)
    {
        WriteSPI(data_out[i]);
    }
}

void SPIRead(unsigned char * data_in, unsigned int data_len)
{
    int i;
    for(i = 0; i < data_len; i++)
    {
        data_in[i] = ReadSPI();
    }
}

void setCS(unsigned int digVal)
{
    LATBbits.LATB7 = digVal;
}