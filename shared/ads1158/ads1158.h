/* 
 * File:   ads1158.h
 * Author: Derek Gutheil (dkg8689@rit.edu)
 *
 * Created on February 16, 2015, 8:18 PM
 */

#ifndef ADS1158_H
#define	ADS1158_H

#include "config.h"
#include "SPI_Driver.h"
#include "serial.h"

#define PULSE_CONVERT (0b10000000)
#define RESET_COMMAND (0b11000000)
#define CONF_REG0_WRITE (0b01100000)
#define CONF_REG1_WRITE (0b01100001)
#define CONF_MUXCH_WRITE (0b01100010)
#define CONF_MUXDIF_WRITE (0b01100011)
#define CONF_MUXSG0_WRITE (0b01100100)
#define CONF_MUXSG1_WRITE (0b01100101)
#define CONF_SYSRED_WRITE (0b01100110)

#define CHANNEL_DATA_READ (0b00110000)
#define REGISTER_READ (0b01010000)

#define READ_CHANNEL_LEN (3)
#define WRITE_GPIOC (0b0110011)
#define WRITE_GPIOD (0b01101000)
#define GPIO_INPUT (0b00000000)
#define GPIO_HIGH (0b11111111)
#define GPIO_LOW (0b00000000)
#define WRITE_GPIO

#define NUM_CONFIGS (7)// There are 7 configuration registers that we are using right now

//These are the configuration register default values as defined in the data sheet page 34
#define CONF_REG0_DEFAULT (0x0a)
#define CONF_REG1_DEFAULT (0x83)
#define CONF_MUXCH_DEFAULT (0x00)
#define CONF_MUXDIF_DEFAULT (0x00)
#define CONF_MUXSG0_DEFAULT (0xff)
#define CONF_MUXSG1_DEFAULT (0xff)
#define CONF_SYSRED_DEFAULT (0x00)
#define CONF_GPIOC_DEFAULT (0xff)
#define CONF_GPIOD_DEFAULT (0x00)
#define CONF_ID_DEFAULT (0x9b)

//These are the configuration register values we want to init the device with
#define CONF_REG0_INIT (0b00001010)
#define CONF_REG1_INIT (0x03)//changed from default (0x83) to 0x03 to make it go to standby not sleep
//#define CONFIGMUXCH (0b10001001)// CHID 8 (an0) positive input, 9 (an1) neg input
#define CONF_MUXCH_INIT (0x00)
#define CONF_MUXDIF_INIT (0x00)
#define CONF_MUXSG0_INIT (0x00)
#define CONF_MUXSG1_INIT (0x00)
#define CONF_SYSRED_INIT (0x00)

#define CONFSYSREDVCC (0b00000100) // convert ref voltage
#define CONFSYSREDREF (0b00100000) // convert ref voltage

#define REF_VOLTAGE_DIVISOR (3072.0) //The decimal place is necessary to ensure this is a float. See page 24 of ADS1158 data sheet
#define VOLTAGE_DIVISOR (30720.0) //The decimal place is necessary to ensure this is a float. See page 23 of ADS1158 data sheet

//channel IDs (see pg 32 of Datasheet)
#define DIFF0       (0x00)
#define DIFF1       (0x01)
#define DIFF2       (0x02)
#define DIFF3       (0x03)
#define DIFF4       (0x04)
#define DIFF5       (0x05)
#define DIFF6       (0x06)
#define DIFF7       (0x07)
#define AIN0        (0x08)
#define AIN1        (0x09)
#define AIN2        (0x0A)
#define AIN3        (0x0B)
#define AIN4        (0x0C)
#define AIN5        (0x0D)
#define AIN6        (0x0E)
#define AIN7        (0x0F)
#define AIN8        (0x10)
#define AIN9        (0x11)
#define AIN10       (0x12)
#define AIN11       (0x13)
#define AIN12       (0x14)
#define AIN13       (0x15)
#define AIN14       (0x16)
#define AIN15       (0x17)
#define OFFSET      (0x18)
#define VCC         (0x1a)
#define TEMP        (0x1b)
#define GAIN        (0x1c)
#define REF         (0x1d)


#define CURRENT_SHUNT_CHAN (AIN0) //current shunt is hooked up to channel AN0



//don't forget structs go LSB first
typedef union config0_
{
    unsigned char reg; //0b00001010 = default config0 value
    struct //register bitfield definition
    {
        //lsb
        unsigned zeroLSB :1; //This must be 0
        unsigned stat :1; //Status Byte Enable bit. 1(def) = Status byte enabled, 0 = disabled
        unsigned chop :1; //Enables the chopping feature on the ext multiplexor loop. 1 = enabled, 0(def) = disabled
        unsigned clkenb :1; //Enables the clock output on pin CLKIO. 1(def) = clock output enabled, 0 = disabled
        unsigned bypass :1; //Sets either the intern or extern connection from the multiplexor out to the ADC input. 1 = ADC uses extern ADC inputs, 0(def) = ADC uses intern MUX out connection
        unsigned muxmod :1; //Sets either Auto-Scan or Fixed-Channel mode of operation. 1 = Fixed-Channel, 0(def) = Auto-Scan
        unsigned spirst :1; //Sets the number of fclk cycles in which sclk is inactive until the SPI interface resets. 1 = Reset when inactive for 256 cycles (16 us), 0(def) = 4096 cycles (256 us)
        unsigned zeroMSB :1; //This must be 0
        //msb
    };
} config0_;

typedef union config1_
{
    unsigned char reg; //0x83 = default config1 value
    struct //register bitfield definition
    {
        //lsb
        unsigned drate :2; //Sets the data rate of the converter. default = 11
                           /* | drate | sam/sec (auto-scan) | sam/sec (fixed-chan) |
                            * |  11   |         23739       |          125000      |
                            * |  10   |         15123       |           31250      |
                            * |  01   |          6168       |            7813      |
                            * |  00   |          1831       |            1953      |
                            */
        unsigned sbcs :2; //Sensor bias current select. 3 = 24uA source, 1 = 1.5 uA source, 0(def) = off
        unsigned dly :3; //Sets the amount of time to delay after indexing to a new channel, before converting. Allows for settling of external circuits. default = 000. See pg 19 of data sheet
        unsigned idlmod :1; //Selects the idle mode for when the device is not converting. 1(def) = sleep, 0 = standby
        //msb
    };
} config1_;

typedef union muxsch_
{
    unsigned char reg; //0x00 = default muxsch value
    struct //register bitfield definition
    {
        //lsb
        unsigned AINN :4; //Selects the analog input channel for the negative ADC input
        unsigned AINP :4; //Selects the analog input channel for the positive ADC input
        //msb
    };
} muxsch_;

typedef union muxdif_
{
    unsigned char reg; //0x00 = default muxdif value
    struct //register bitfield definition
    {
        //lsb
        unsigned diff0 :1; //Select the diff 0 channel for auto-scan mode
        unsigned diff1 :1; //Select the diff 1 channel for auto-scan mode
        unsigned diff2 :1; //Select the diff 2 channel for auto-scan mode
        unsigned diff3 :1; //Select the diff 3 channel for auto-scan mode
        unsigned diff4 :1; //Select the diff 4 channel for auto-scan mode
        unsigned diff5 :1; //Select the diff 5 channel for auto-scan mode
        unsigned diff6 :1; //Select the diff 6 channel for auto-scan mode
        unsigned diff7 :1; //Select the diff 7 channel for auto-scan mode
        //msb
    };
} muxdif_;

typedef union muxsg0_
{
    unsigned char reg; //0x00 = default muxdif value
    struct //register bitfield definition
    {
        //lsb
        unsigned ain0 :1; //Select the AIN 0 channel for auto-scan mode
        unsigned ain1 :1; //Select the AIN 1 channel for auto-scan mode
        unsigned ain2 :1; //Select the AIN 2 channel for auto-scan mode
        unsigned ain3 :1; //Select the AIN 3 channel for auto-scan mode
        unsigned ain4 :1; //Select the AIN 4 channel for auto-scan mode
        unsigned ain5 :1; //Select the AIN 5 channel for auto-scan mode
        unsigned ain6 :1; //Select the AIN 6 channel for auto-scan mode
        unsigned ain7 :1; //Select the AIN 7 channel for auto-scan mode
        //msb
    };
} muxsg0_;

typedef union muxsg1_
{
    unsigned char reg; //0x00 = default muxdif value
    struct //register bitfield definition
    {
        //lsb
        unsigned ain8 :1; //Select the AIN 8 channel for auto-scan mode
        unsigned ain9 :1; //Select the AIN 9 channel for auto-scan mode
        unsigned ain10 :1; //Select the AIN 10 channel for auto-scan mode
        unsigned ain11 :1; //Select the AIN 11 channel for auto-scan mode
        unsigned ain12 :1; //Select the AIN 12 channel for auto-scan mode
        unsigned ain13 :1; //Select the AIN 13 channel for auto-scan mode
        unsigned ain14 :1; //Select the AIN 14 channel for auto-scan mode
        unsigned ain15 :1; //Select the AIN 15 channel for auto-scan mode
        //msb
    };
} muxsg1_;

typedef union sysred_
{
    unsigned char reg; //0x00 = default muxdif value
    struct //register bitfield definition
    {
        //lsb
        unsigned offset :1; //Select the offset channel for auto-scan mode
        unsigned zero0 :1; //Must be 0
        unsigned vcc :1; //Select the vcc channel for auto-scan mode
        unsigned temp :1; //Select the temp channel for auto-scan mode
        unsigned gain :1; //Select the gain channel for auto-scan mode
        unsigned ref :1; //Select the ref channel for auto-scan mode
        unsigned zero1 :1; //Must be 0
        unsigned zero2 :1; //Must be 0
        //msb
    };
} sysred_;


//don't forget structs go LSB first
typedef struct ChannelData
{
    float voltage; //This is the converted voltage for for the channel
    unsigned int attemptCount; //This is a counter for how many times we had to tell the ADC to convert. This is to ensure the ADC isn't resetting
    union
    {
        struct
        {
            unsigned int data; //full 16 bit voltage data value
        };
        struct
        {
            unsigned char dataLSB; //second recieved byte of the voltage data
            unsigned char dataMSB; //first recieved byte of the voltage data
        };
    };

    union
    {
        struct
        {
            unsigned char status; // full status byte
        };
        struct //breakdown of status byte into important bits
        {
            unsigned char channelID :5; //channel ID, the channel that this data is for
            unsigned bool lowPowerSupplyFlag :1;  //This bit indicates that the analog power-supply voltage (AVDD ? AVSS) is below a preset limit (4.3V typically)
            unsigned bool overVoltageFlag :1; //When this bit is set, it indicates that the differential voltage //applied to the ADC inputs have exceeded the range of the converter |VIN| > 1.06VREF.
            unsigned bool newFlag :1; //Channel data have been updated since the last read operation
        };
    };
} ChannelData;

/*
 * It should be noted that on system power-up, if the ADS1158 interface signals are floating or undefined,
 * the interface could wake in an unknown state. This condition is remedied by resetting the interface in
 * three ways: toggle the RESET pin low then high; toggle the CS pin high then low; or hold SCLK inactive
 * for (2^18) + 4096 fCLK cycles.
*/

/*
CONFIGURATION GUIDE

Configuration of the ADS1158 involves setting the
configuration registers via the SPI interface. After the
device is configured for operation, channel data are
read from the device through the same SPI interface.
The following procedure is recommended to configure
the device:
*/


/*
1. Reset the SPI Interface: Before using the SPI
interface, it may be necessary to recover the SPI
interface. To reset the interface, set CS high or
disable SCLK for 4096 (256) fCLK cycles.
*/

/*
2. Stop the Converter: Set the START pin low to
stop the converter. (I believe this can be done over SPI also)
Although not necessary for
configuration, this command stops the channel
scanning sequence which then points to the first
channel after configuration.
*/

/*
3. Reset the Converter: The reset pin can be
pulsed low or a Reset command can be sent.
Although not necessary for configuration, reset
re-initializes the device into a known state.
*/

/*
4. Configure the Registers: The registers are
configured by writing to them either sequentially
or as a group. The user may configure the
software in either mode. Any write to the
Auto-Scan channel-select registers resets the
channel pointer to the channel of highest priority.
*/

/*
5. Verify Register Data: The register data may be
read back for verification of device
communications.
*/

/* 
6. Start the Converter: The converter can be
started with the START pin or with a Pulse
Convert command sent through the interface.
*/

/*
7. Read Channel Data: The DRDY asserts low
when data are ready. The channel data can be
read at that time. If DRDY is not used, the
updated channel data can be checked by reading
the NEW bit in the status byte. The status byte
also indicates the origin of the channel data. If
the data for a given channel is not read before
DRDY asserts low again, the data for that
channel is lost and replaced with new channel
data.
 */

/***********************************************************************************
* Name        : initADS1158
* Description : runs a bunch of initialization commands for the ADC
* Pre         : SPI is initialized
* @param      : None
* @return     : ADC is initialized
***********************************************************************************/
void initADS1158();

//resets the SPI interface to the ADC
void resetSPIinterface();

//sets the start pin low
void stopConverter();

/***********************************************************************************
* Name        : resetConverter
* Description : Pulls the reset ADC pin low and then high
* Pre         : SPI is initialized
* @param      : None
* @return     : None
***********************************************************************************/
void resetConverter();

/***********************************************************************************
* Name        : configureRegisters
* Description : initializes the ADC's registers with the init defines from this file
* Pre         : SPI is initialized
* @param      : None
* @return     : None
***********************************************************************************/
void configureRegisters();

/***********************************************************************************
* Name        : verifyRegisterData
* Description : Ensures that the desired ADC configs and the actual ADC configs are identical.
* Pre         : SPI is initialized
* @param      : None
* @return     : True: the registers on the ADC match the local desired copy. False: there is a discrepancy
***********************************************************************************/
bool verifyRegisterData();


//The SPI command start convert converts one channel at a time.
void startConverterSPI();

//The Pin convert converts ALL channels that have been set. It then reads them all back.
void startConverterPin();


/******ADC Channel Choosing functions*****************************************************************
 * These functions set the ADC to the channels requested*/

/***********************************************************************************
* Name        : writeChannel
* Description : clears all channels, writes requested conversion channel to ADC
* Pre         : SPI is initialized
* @param      : channel: This is a channel from the Channel IDs above in this file
* @return     : None
***********************************************************************************/
void writeChannel(char channel);

/***********************************************************************************
* Name        : writeChannels
* Description : clears all channels, writes requested conversion channels to ADC
* Pre         : SPI is initialized
* @param      : channel: This is an array of channels from the Channel IDs above in this file
* @return     : None
***********************************************************************************/
void writeChannels(char * channels, int len);

/***********************************************************************************
* Name        : setOnlySingleEnded
* Description : clears all channels, writes all of the single ended conversion channels to ADC
* Pre         : SPI is initialized
* @param      : None
* @return     : None
***********************************************************************************/
void writeSingleEnded();

/*End write channel functions*************************************************************************/

/***********************************************************************************
* Name        : clearChannels
* Description : Sets the local copy of the conversion registers to all off
* Pre         : SPI is initialized
* @param      : None
* @return     : None
***********************************************************************************/
void clearChannels();


/***********************************************************************************
* Name        : setChannel
* Description : Internal Function: Sets the local copy of the conversion registers to turn on the channel requested
* Pre         : SPI is initialized
* @param      : channel: This is a channel from the Channel IDs above in this file
* @return     : None
***********************************************************************************/
void setChannel(char channel);

/***********************************************************************************
* Name        : setAllSingleEnded
* Description : Internal Function: Sets the local copy of the conversion registers to turn on all the single ended inputs
* Pre         : SPI is initialized
* @param      : None
* @return     : None
***********************************************************************************/
void setAllSingleEnded();

/***********************************************************************************
* Name        : getChannels
* Description : writes the current Config values to the ADS. 
*               This only writes the config registers if there is an update from the current state
* Pre         : SPI is initialized
* @param      : Global current configs (currentConfig) and desired configs are set
* @return     : ADC has desired configs, current configs are updated to reflect that
***********************************************************************************/
void writeConfigs();

/***********************************************************************************
* Name        : getChannels
* Description : Gets the channel values that are set via the WriteChannel functions from the ADC
* Pre         : SPI is initialized
* @param      : ChannelData Array, number of channels
* @return     : ChannelData Array, filled out in priority order (see data sheet page 32)
***********************************************************************************/
void getChannels(ChannelData * data_in, int numChannels);

/***********************************************************************************
* Name        : getReference
* Description : Updates the reference global variable with the value from the ADC
* Pre         : SPI is initialized
* @param      : None
* @return     : updates the global variable reference with the data and voltage from the ADC
***********************************************************************************/
void getReference();

/***********************************************************************************
* Name        : getReferenceData
* Description : Internal function: Retrieves the reference value from the ADC
* Pre         : SPI is initialized, reference is set up as the channel to recieve
* @param      : None
* @return     : updates the global variable reference with the data from the ADC
***********************************************************************************/
void getReferenceData();


/***********************************************************************************
* Name        : convertVoltage
* Description : Internal function: Takes a channel with data and adds voltage using the
*               the conversion algorithm found on page 23
* Pre         : SPI is initialized, reference has a value
* @param      : ChannelData * data_in, a pointer a single channelData Object
* @return     : data_in's voltage field has been updated
***********************************************************************************/
void convertVoltage(ChannelData * data_in);

/***********************************************************************************
* Name        : setupCurrentRegisters
* Description : Internal function: sets the current state registers with the device defaults,
*               ensuring that the current states are correct
* Pre         : SPI is initialized, reference has a value
* @param      : None
* @return     : Current state registers are initialized to device defaults
***********************************************************************************/
void setupCurrentRegisters();


void ADSDemo();


typedef struct configArray
{
    unsigned char config0;
    unsigned char config1;
    unsigned char muxsch;
    unsigned char muxdif;
    unsigned char muxsg0;
    unsigned char muxsg1;
    unsigned char sysred;
} configArray;

//This is a copy of the registers that are on the ADC
configArray currentConfig;

//Global register files. Set these and then call writeConfigs to set the ADC's registers
config0_ config0;
config1_ config1;
muxsch_ muxsch;
muxdif_ muxdif;
muxsg0_ muxsg0;
muxsg1_ muxsg1;
sysred_ sysred;

//Global Refence channel
ChannelData reference;
ChannelData AIN0val;

#endif	/* ADS1158_H */

