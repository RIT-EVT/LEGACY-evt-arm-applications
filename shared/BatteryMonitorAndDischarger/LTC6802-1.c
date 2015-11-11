#include "LTC6802-1.h"

void readConfig(char * configRead)
{
    readCommand(READ_CONFIG_CMD, configRead, CONFIG_ARR_SIZE);
#if LTC_DEBUG
    int i;
    printf("READ Configuration"); // print to serial monitor
    printf("\n\r");
    for(i = 0; i < CONFIG_ARR_SIZE; i++)
    {
        printf("Config Reg ");
        printf("%d", i);
        printf(": ");
        printf("%x", configRead[i]);
        printf("\n\r");
    }
#endif
}

void readCells(cellV * cellVoltages)
{
    unsigned char cellVoltReg[VOLTAGE_REG_SIZE];
    unsigned char cellVoltReg2[VOLTAGE_REG_SIZE];
    cellV cellVoltages2[((CELL_COUNT)/2)];

    startADConversion();
    __delay_ms(15); //wait for AD to do conversions. TODO: the linear supports an interrupt for this?
    readCommand2(READ_V, cellVoltReg, cellVoltReg2, VOLTAGE_REG_SIZE);

    storeCells(cellVoltReg, cellVoltages);
    storeCells(cellVoltReg2, cellVoltages2);

    //put the values from the Second BMS into the same data structure as the ones from BMS 1
    for (int i = 0; i < ((CELL_COUNT)/2); i++)
    {
        cellVoltReg[i+((CELL_COUNT)/2)] = cellVoltReg2[i];
    }
}

void readTemp(temperature_Array Temperatures)
{
    unsigned char cellTempRegister[TEMP_REG_SIZE];

    startADConversion_T(); // Start AD conversion for temperature registers
    __delay_ms(15); //wait for AD to do conversions. TODO: the linear supports an interrupt for this?
    readCommand(READ_TEMP, cellTempRegister, TEMP_REG_SIZE);

    storeTemperatures(cellTempRegister, Temperatures);
}


void writeConfig(long dcc){
    unsigned char configuration[CONFIG_ARR_SIZE];
    unsigned char configuration2[CONFIG_ARR_SIZE];
    unsigned char dccArray[NUM_BOARDS*2];


    configuration[0] = GPIO_2 | GPIO_1 | LEVEL_POLL_MODE | CELL_10 | CDC;
    configuration[1] = (char)(0x0);
    configuration[2] = (char)(0x0);
    configuration[3] = (char)((MCI>>4) & 0x00FF);
    configuration[4] = UNDER_VOLTAGE/24; //This is according to an algorithm shown in page 26 of the datasheet
    configuration[5] = OVER_VOLTAGE/24; //This is according to an algorithm shown in page 26 of the datasheet
    
    configuration2[0] = GPIO_2 | GPIO_1 | LEVEL_POLL_MODE | CELL_10 | CDC;
    configuration2[1] = (char)(0x0);
    configuration2[2] = (char)(0x0);
    configuration2[3] = (char)((MCI>>4) & 0x00FF);
    configuration2[4] = UNDER_VOLTAGE/24; //This is according to an algorithm shown in page 26 of the datasheet
    configuration2[5] = OVER_VOLTAGE/24; //This is according to an algorithm shown in page 26 of the datasheet


//    configuration[1] = (unsigned char)(dcc & 0x00FF);
//    configuration[2] = (unsigned char)(((dcc & 0x0F00)>>8) | ((MCI<<4)& 0x00F0));


    for (unsigned int i = 0; i < (NUM_BOARDS*2); i+=2)
    {
        dccArray[i] = (unsigned char)(dcc & 0x00FF);
        dccArray[i+1] = (unsigned char)(((dcc & 0x0F00)>>8) | ((MCI<<4)& 0x00F0));
        dcc = dcc >> 12;
    }


    //configuration[0] = GPIO_2 | GPIO_1 | LEVEL_POLL_MODE | CELL_10 | CDC;
    configuration[1] = dccArray[0];
    configuration[2] = dccArray[1];

    //configuration[1] = (unsigned char)(dcc & 0x00FF);
    //configuration[2] = (unsigned char)(((dcc & 0x0F00)>>8) | ((MCI<<4)& 0x00F0));

    //configuration[3] = (char)((MCI>>4) & 0x00FF);
    //configuration[4] = UNDER_VOLTAGE/24; //This is according to an algorithm shown in page 26 of the datasheet
    //configuration[5] = OVER_VOLTAGE/24; //This is according to an algorithm shown in page 26 of the datasheet

//    dcc = dcc >> 12;
    //configuration2[0] = GPIO_2 | GPIO_1 | LEVEL_POLL_MODE | CELL_10 | CDC;
    configuration2[1] = dccArray[2];
    configuration2[2] = dccArray[3];

//    configuration2[1] = (unsigned char)(dcc & 0x00FF);
//    configuration2[2] = (unsigned char)(((dcc & 0x0F00)>>8) | ((MCI<<4)& 0x00F0));
    //configuration2[3] = (char)((MCI>>4) & 0x00FF);
    //configuration2[4] = UNDER_VOLTAGE/24; //This is according to an algorithm shown in page 26 of the datasheet
    //configuration2[5] = OVER_VOLTAGE/24; //This is according to an algorithm shown in page 26 of the datasheet


    setCS(LOW, SPI_LINEAR); // Toggle CS low
    //writeCommand2(WRITE_CONFIG_CMD, configuration, CONFIG_ARR_SIZE);
    //writeCommand2(WRITE_CONFIG_CMD, configuration, CONFIG_ARR_SIZE);
    WriteSPI(WRITE_CONFIG_CMD); //send the Command
    SPIWrite(configuration2, CONFIG_ARR_SIZE); //send the Data
    SPIWrite(configuration, CONFIG_ARR_SIZE); //send the Data
    setCS(HIGH, SPI_LINEAR); // Toggle CS high
}

// converts the 18 8 bit registers into 12 16 bit (12 effective bits) data types
void storeCells(unsigned char * cellVoltReg, cellV* cellVoltages){
    int i, wordcount;
    wordcount = 0;
    // Zeroes the first 4 bits of a word
    short maskLeft = 0x0FFF;

    // Loops through 18 registers, doesn't include PEC bytes at end
    for(i = 0; i < VOLTAGE_REG_SIZE-2; i += 3)
    {
	    // Last 4 bits of second byte and all of first byte
	    // First 4 bits of word are zeroed
        cellVoltages[wordcount].char0 = cellVoltReg[i];
        cellVoltages[wordcount].char1 = cellVoltReg[i+1];
        cellVoltages[wordcount].Value = cellVoltages[wordcount].Value & maskLeft;
        wordcount += 1;

	    // All of third byte and first 4 bits of second byte
	    // 4 zeroes are shift in from the left
        cellVoltages[wordcount].char0 = cellVoltReg[i+1];
        cellVoltages[wordcount].char1 = cellVoltReg[i+2];
        cellVoltages[wordcount].Value = cellVoltages[wordcount].Value >> 4;
        wordcount += 1;
    }
    interpretCells(cellVoltages);
}

// Convert cell values to voltage
void interpretCells(cellV * cellVoltages){
    int i;
    for (i=0; i < VOLTAGE_ARR_SIZE; i++)
    {
        cellVoltages[i].Value = (unsigned int)(cellVoltages[i].Value * 1.5);
    }
#if LTC_DEBUG
    for (i = 0; i < VOLTAGE_ARR_SIZE; i++){
        printf("Cell %d: %d mV", i, cellVoltages[i].Value);
        printf("\n\r");
    }
#endif
}

void storeTemperatures(unsigned char * temperatureRegisters, temperature_Array temperatures)
{
    temperatures.extTemp1=(((temperatureRegisters[1]<<8) | temperatureRegisters[0]) & 0x0FFF);
    temperatures.extTemp2=((temperatureRegisters[2]<<4) | (temperatureRegisters[1]>>4));
    temperatures.intTemp =(((temperatureRegisters[4]<<8) | temperatureRegisters[3]) & 0x0FFF);
    
    interpretTemperatures(temperatures);
}

void interpretTemperatures(temperature_Array temperatures)
{
    temperatures.intTemp = (unsigned int) (temperatures.intTemp*(1.5/8)-273);
#if LTC_DEBUG
    printf("intTemp converted: %d C", temperatures.intTemp);
    printf("\n\r");
#endif
}

void startADConversion(){
    writePollCommand(START_CELL_AD);
}

void startADConversion_T(){
    writePollCommand(START_TEMP_AD);
}

void writeCommand(unsigned char command, unsigned char * data, int length)
{
    setCS(LOW, SPI_LINEAR); // Toggle CS low
    WriteSPI(command); //send the Command
    SPIWrite(data, length); //send the Data
    setCS(HIGH, SPI_LINEAR); // Toggle CS high
}

void writeCommand2(unsigned char command, unsigned char * data, int length)
{
    WriteSPI(command); //send the Command
    SPIWrite(data, length); //send the Data
}

void readCommand(unsigned char command, unsigned char * data_return, unsigned int length)
{
    setCS(LOW, SPI_LINEAR); // Toggle CS low
    WriteSPI(command); //send the Command
    SPIRead(data_return, length); //send the Data
    setCS(HIGH, SPI_LINEAR); // Toggle CS high
}

void readCommand2(unsigned char command, unsigned char * data_return, unsigned char * data_return2, unsigned int length)
{
    setCS(LOW, SPI_LINEAR); // Toggle CS low
    WriteSPI(command); //send the Command
    SPIRead(data_return, length); //read the Data
    SPIRead(data_return2, length); //read the Data
    setCS(HIGH, SPI_LINEAR); // Toggle CS high
}

void writePollCommand(unsigned char command)
{
    setCS(LOW, SPI_LINEAR); // Toggle CS low
    WriteSPI(command); //send the Command
    setCS(HIGH, SPI_LINEAR); // Toggle CS high
}

void LTCDemo(){
    cellV cellVoltages[VOLTAGE_ARR_SIZE];
    //temperature_Array Temperatures;
    char config[CONFIG_ARR_SIZE];
    unsigned long dcc = 1;

    //demo writeConfig to discharge cells
    for (int i = 0; i < CELL_COUNT; i++){
        writeConfig(dcc);
        dcc = dcc << 1;
        __delay_ms(20);
    }
    for (int i = 0; i < CELL_COUNT; i++){
        dcc = dcc >> 1;
        writeConfig(dcc);
        __delay_ms(20);
    }

    //demo readcells
    //readCells(cellVoltages);

    //demo readTemp
    //readTemp(Temperatures);

    // demo readConfig
    //readConfig(config);
}