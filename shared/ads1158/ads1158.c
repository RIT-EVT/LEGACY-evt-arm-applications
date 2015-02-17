#include "ads1158.h"
#include "CANDriver.h"


void initADS1158(){
    resetSPIinterface();
    stopConverter();
    resetConverter();
    setupCurrentRegisters();
    configureRegisters();
}

void setupCurrentRegisters()
{
    currentConfig.config0 = CONF_REG0_DEFAULT;
    currentConfig.config1 = CONF_REG1_DEFAULT;
    currentConfig.muxsch = CONF_MUXCH_DEFAULT;
    currentConfig.muxsch = CONF_MUXCH_DEFAULT;
    currentConfig.muxdif = CONF_MUXDIF_DEFAULT;
    currentConfig.muxsg0 = CONF_MUXSG0_DEFAULT;
    currentConfig.muxsg1 = CONF_MUXSG1_DEFAULT;
    currentConfig.sysred = CONF_SYSRED_DEFAULT;
}

void configureRegisters()
{
    //init all of the config registers
    config0.reg = CONF_REG0_INIT;
    config1.reg = CONF_REG1_INIT;
    muxsch.reg = CONF_MUXCH_INIT;
    muxdif.reg = CONF_MUXDIF_INIT;
    muxsg0.reg = CONF_MUXSG0_INIT;
    muxsg1.reg = CONF_MUXSG1_INIT;
    sysred.reg = CONF_SYSRED_INIT;

    //write all of the config registers
    writeConfigs();

    //optional
    while (verifyRegisterData() == false)
    {
        writeConfigs();
    }
}


void writeConfigs(){
    //Write to the ads1158 configuration registers
    //This only writes the config registers if there is an update from the current state

#if ADC_DEBUG
    printf("Registers \r\n");
    printf("config0 0x%x \r\n", config0.reg);
    printf("config1 0x%x \r\n", config1.reg);
    printf("muxsch 0x%x \r\n", muxsch.reg);
    printf("muxdif 0x%x \r\n", muxdif.reg);
    printf("muxsg0 0x%x \r\n", muxsg0.reg);
    printf("muxsg1 0x%x \r\n", muxsg1.reg);
    printf("sysred 0x%x \r\n", sysred.reg);
#endif //ADC_DEBUG
    
    setCS(LOW, SPI_ADC1);
    if (currentConfig.config0 != config0.reg)
    {
        WriteSPI(CONF_REG0_WRITE);
        WriteSPI(config0.reg);
        //have this set the currentConfig so we know what the status is?
        currentConfig.config0 = config0.reg;
    }

    if (currentConfig.config1 != config1.reg)
    {
        WriteSPI(CONF_REG1_WRITE);
        WriteSPI(config1.reg);
        //update currentConfig
        currentConfig.config1 = config1.reg;
    }

    if (currentConfig.muxsch != muxsch.reg)
    {
        WriteSPI(CONF_MUXCH_WRITE);
        WriteSPI(muxsch.reg);
        //update currentConfig
        currentConfig.muxsch = muxsch.reg;
    }

    if (currentConfig.muxdif != muxdif.reg)
    {
        WriteSPI(CONF_MUXDIF_WRITE);
        WriteSPI(muxdif.reg);
        //update currentConfig
        currentConfig.muxdif = muxdif.reg;
    }

    if (currentConfig.muxsg0 != muxsg0.reg)
    {
        WriteSPI(CONF_MUXSG0_WRITE);
        WriteSPI(muxsg0.reg);
        //update currentConfig
        currentConfig.muxsg0 = muxsg0.reg;
    }

    if (currentConfig.muxsg1 != muxsg1.reg)
    {
        WriteSPI(CONF_MUXSG1_WRITE);
        WriteSPI(muxsg1.reg);
        //update currentConfig
        currentConfig.muxsg1 = muxsg1.reg;
    }

    if (currentConfig.sysred != sysred.reg)
    {
        WriteSPI(CONF_SYSRED_WRITE);
        WriteSPI(sysred.reg);
        //update currentConfig
        currentConfig.sysred= sysred.reg;
    }

    setCS(HIGH, SPI_ADC1);
}

bool verifyRegisterData()
{
    //read back the register data to ensure it stuck
    unsigned char reg[NUM_CONFIGS];
    setCS(LOW, SPI_ADC1);
    WriteSPI(REGISTER_READ);
    SPIRead(reg, NUM_CONFIGS);
    setCS(HIGH, SPI_ADC1);

#if ADC_DEBUG
    for (int i = 0; i < 7; i++)
    {
        printf("reg %d = %x \n\r", i, reg[i]);
    }
#endif //ADC_DEBUG

    if ((reg[0] != currentConfig.config0) |
        (reg[1] != currentConfig.config1) |
        (reg[2] != currentConfig.muxsch)  |
        (reg[3] != currentConfig.muxdif)  |
        (reg[4] != currentConfig.muxsg0)  |
        (reg[5] != currentConfig.muxsg1)  |
        (reg[6] != currentConfig.sysred)  )
    {
        return false;
    }
    return true;
}

void resetSPIinterface()
{
    //maybe need to go high then low?
    setCS(LOW, SPI_ADC1);
    __delay_ms(1);
    setCS(HIGH, SPI_ADC1);
    __delay_ms(1);
    setCS(LOW, SPI_ADC1);
    __delay_ms(1);
    setCS(HIGH, SPI_ADC1);
}

void stopConverter()
{
    //Set start pin low
    LATBbits.LATB4 = 0; // set start low to not convert
}

void resetConverter()
{
    //PullResetPinLow
    LATBbits.LATB6 = 0; //RB6 is reset pin, pull low to reset
    __delay_ms(10);
    LATBbits.LATB6 = 1; //RB6 is reset pin, put back high to turn back on
}

void startConverterSPI()
{
    //Send pulse convert command
    LATBbits.LATB4 = 0; //make sure start pin is low
    setCS(LOW, SPI_ADC1);
    WriteSPI(PULSE_CONVERT);
    setCS(HIGH, SPI_ADC1);
}

void startConverterPin()
{
    //use start pin
    LATBbits.LATB4 = 1; //RB4 is Start Pin, pull high to begin conversion
                        //!DRDY should go low soon after to indicate new data is ready
    __delay_ms(.05);
    LATBbits.LATB4 = 0; //Pull start low to end conversion
}

void writeChannel(char channel)
{
    setChannel(channel);
    //write all of the config registers
    writeConfigs();
    
    //optional
    while (verifyRegisterData() == false)
    {
        writeConfigs();
    }
}

void writeChannels(char * channels, int len)
{
    for (int i = 0; i < len; i++)
    {
        setChannel(channels[i]);
    }
    //write all of the config registers
    writeConfigs();
}

void writeSingleEnded()
{
    muxsg0.reg = 0xff; //set the whole register on
    muxsg1.reg = 0xff; //set the whole register on
    writeConfigs();
}

void clearChannels()
{
        muxdif.reg = 0;
        muxsg0.reg = 0;
        muxsg1.reg = 0;
        sysred.reg = 0;
}

void setChannel(char channel)
{
    switch (channel)
    {
        case DIFF0:
            muxdif.diff0 = 1;
            break;
        case DIFF1:
            muxdif.diff1 = 1;
            break;
        case DIFF2:
            muxdif.diff2 = 1;
            break;
        case DIFF3:
            muxdif.diff3 = 1;
            break;
        case DIFF4:
            muxdif.diff4 = 1;
            break;
        case DIFF5:
            muxdif.diff5 = 1;
            break;
        case DIFF6:
            muxdif.diff6 = 1;
            break;
        case DIFF7:
            muxdif.diff7 = 1;
            break;
        case AIN0:
            muxsg0.ain0 = 1;
            break;
        case AIN1:
            muxsg0.ain1 = 1;
            break;
        case AIN2:
            muxsg0.ain2 = 1;
            break;
        case AIN3:
            muxsg0.ain3 = 1;
            break;
        case AIN4:
            muxsg0.ain4 = 1;
            break;
        case AIN5:
            muxsg0.ain5 = 1;
            break;
        case AIN6:
            muxsg0.ain6 = 1;
            break;
        case AIN7:
            muxsg0.ain7 = 1;
            break;
        case AIN8:
            muxsg1.ain8 = 1;
            break;
        case AIN9:
            muxsg1.ain9 = 1;
            break;
        case AIN10:
            muxsg1.ain10 = 1;
            break;
        case AIN11:
            muxsg1.ain11 = 1;
            break;
        case AIN12:
            muxsg1.ain12 = 1;
            break;
        case AIN13:
            muxsg1.ain13 = 1;
            break;
        case AIN14:
            muxsg1.ain14 = 1;
            break;
        case AIN15:
            muxsg1.ain15 = 1;
            break;
        case OFFSET:
            sysred.offset = 1;
            break;
        case VCC:
            sysred.vcc = 1;
            break;
        case TEMP:
            sysred.temp = 1;
            break;
        case GAIN:
            sysred.gain = 1;
            break;
        case REF:
            sysred.ref = 1;
            break;
        default:
            //set no ADC channels
            break;
    }
}

void convertVoltage(ChannelData * data_in)
{
    data_in->voltage = ((data_in->data)*(reference.voltage)/(VOLTAGE_DIVISOR));
}

void getReference()
{
    clearChannels();
    writeChannel(REF);
    __delay_ms(.1);
    getReferenceData();
    reference.voltage = (reference.data)/(REF_VOLTAGE_DIVISOR);
}

void getChannels(ChannelData * data_in, int numChannels)
{
    unsigned int attemptCount = 0;
    //start the converter (the pin starts the converter for all set channels)
    while(PORTAbits.RA5 == 1)
    {
        startConverterPin();
        attemptCount++;
    }

    for(int i = 0; i < numChannels; i++)
    {
        setCS(LOW, SPI_ADC1);
        WriteSPI(CHANNEL_DATA_READ);
        data_in[i].status = ReadSPI();
        data_in[i].dataMSB = ReadSPI();
        data_in[i].dataLSB = ReadSPI();
        data_in[i].attemptCount = attemptCount;
        setCS(HIGH, SPI_ADC1);
        //add voltage to the channel data
        convertVoltage(&data_in[i]);
    }
}

void getReferenceData()
{
    unsigned int attemptCount = 0;
    //start the converter (the pin starts the converter for all set channels)
    while(PORTAbits.RA5 == 1)
    {
        startConverterPin();
        attemptCount++;
    }

    setCS(LOW, SPI_ADC1);
    WriteSPI(CHANNEL_DATA_READ);
    reference.status = ReadSPI();
    reference.dataMSB = ReadSPI();
    reference.dataLSB = ReadSPI();
    reference.attemptCount = attemptCount;
    setCS(HIGH, SPI_ADC1);
}

void ADSDemo()
{

    ChannelData ReadValues[1];
    int UARTchannel = 1;
    int runCount = 0;
    char c; // Used for receiving characters from the computer

    initADS1158();
    while(1){
        printf("Welcome to the EVT BMS ADC test\n\rHit enter to read channel data\n\r");
        c = ReadUSART(UARTchannel);
        if (c == '\r')
        {
            runCount++;
            getReference();
            
            clearChannels();
            writeChannel(AIN0);
            getChannels(ReadValues, 1);
            //now ReadValues[0] has the AIN0 value in it

            printf("This is run #%d \r\n\r\n", runCount);
            printf("REF chid: %x -- new?: %x \r\n", reference.channelID, reference.newFlag);
            printf("REF data: 0x%x \r\n", reference.data);
            printf("REF: %.2f Volts\r\n", reference.voltage);
            printf("\r\n");
            printf("AIN0 chid: %x -- new?: %x \r\n", ReadValues[0].channelID, ReadValues[0].newFlag);
            printf("AIN0 data: 0x%x \r\n", ReadValues[0].data);
            printf("AIN0: %.2f Volts\r\n", ReadValues[0].voltage);
            printf("------------------------------------------------------------\r\n");
            printf("\r\n");
        }
    }
}