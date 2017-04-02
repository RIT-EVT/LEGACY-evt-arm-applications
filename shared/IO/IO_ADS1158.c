/*
 * File:    IO_ADS1158.c
 * Created: 3/31/2017
*/

#include "IO_ADS1158.h"
#include "MC_SPI.h"

/* ===========================================================================================================================
 * Private Macro Definitions
 * ===========================================================================================================================
*/

/* ===========================================================================================================================
 * Private Enumerated type definitions
 * ===========================================================================================================================
*/

/*channel IDs (see pg 32 of Datasheet) */
typedef enum ads1158_channel_E
{
    ADS1158_CHANNEL_DIFF0  = 0u,
    ADS1158_CHANNEL_DIFF1  = 1u,
    ADS1158_CHANNEL_DIFF2  = 2u,
    ADS1158_CHANNEL_DIFF3  = 3u,
    ADS1158_CHANNEL_DIFF4  = 4u,
    ADS1158_CHANNEL_DIFF5  = 5u,
    ADS1158_CHANNEL_DIFF6  = 6u,
    ADS1158_CHANNEL_DIFF7  = 7u,
    ADS1158_CHANNEL_AIN0   = 8u,
    ADS1158_CHANNEL_AIN1   = 9u,
    ADS1158_CHANNEL_AIN2   = 10u,
    ADS1158_CHANNEL_AIN3   = 11u,
    ADS1158_CHANNEL_AIN4   = 12u,
    ADS1158_CHANNEL_AIN5   = 13u,
    ADS1158_CHANNEL_AIN6   = 14u,
    ADS1158_CHANNEL_AIN7   = 15u,
    ADS1158_CHANNEL_AIN8   = 16u,
    ADS1158_CHANNEL_AIN9   = 17u,
    ADS1158_CHANNEL_AIN10  = 18u,
    ADS1158_CHANNEL_AIN11  = 19u,
    ADS1158_CHANNEL_AIN12  = 20u,
    ADS1158_CHANNEL_AIN13  = 21u,
    ADS1158_CHANNEL_AIN14  = 22u,
    ADS1158_CHANNEL_AIN15  = 23u,
    ADS1158_CHANNEL_OFFSET = 24u,
    ADS1158_CHANNEL_VCC    = 25u,
    ADS1158_CHANNEL_TEMP   = 26u,
    ADS1158_CHANNEL_GAIN   = 27u,
    ADS1158_CHANNEL_REF    = 28u,
} ads1158_channel_E;

typedef enum ads1158_force_zero_E
{
    ADS1158_FORCED_ZERO  = 0u,
} ads1158_force_zero_E;

typedef enum ads1158_stat_byte_E
{
    ADS1158_STAT_BYTE_DEFAULT  = 1u,
    ADS1158_STAT_BYTE_DISABLED = 0u,   // Status Byte disabled
    ADS1158_STAT_BYTE_ENABLED  = 1u,   // Status Byte enabled (default)
} ads1158_stat_byte_E;

typedef enum ads1158_chop_E
{
    ADS1158_CHOP_DEFAULT  = 0u,
    ADS1158_CHOP_DISABLED = 0u,   // Disables the chopping feature on the ext multiplexor loop (default)
    ADS1158_CHOP_ENABLED  = 1u,   // Enables the chopping feature on the ext multiplexor loop
} ads1158_chop_E;

typedef enum ads1158_clkenb_E
{
    ADS1158_CLKENB_DEFAULT  = 1u,
    ADS1158_CLKENB_DISABLED = 0u,   // Disables the clock output on pin CLKIO
    ADS1158_CLKENB_ENABLED  = 1u,   // Enables the clock output on pin CLKIO (Default)
} ads1158_clkenb_E;

typedef enum ads1158_bypass_E
{
    ADS1158_BYPASS_DEFAULT  = 0u,
    ADS1158_BYPASS_DISABLED = 0u,   // ADC inputs use internal multiplexer connection (default)
    ADS1158_BYPASS_ENABLED  = 1u,   // ADC inputs use external ADC inputs (ADCINP and ADCINN)
} ads1158_bypass_E;

typedef enum ads1158_mux_mode_E
{
    ADS1158_MUXMOD_DEFAULT        = 0u,
    ADS1158_MUXMOD_AUTOSCAN       = 0u,   // Auto-Scan mode (default)
    ADS1158_MUXMOD_FIXED_CHANNEL  = 1u,   // Fixed-Channel mode
} ads1158_mux_mode_E;
   /* |  Mode          | Chan data Read command | chan data Read Direct |
    * -------------------------------------------------------------------
    * |  Autoscan      |     Always Enabled     |  En/Dis by STAT bit   |
    * |  Fixed Channel | Always Enabled (undef) |    Always Disabled    |
    */

typedef enum ads1158_SPI_reset_timer_E
{
    ADS1158_SPI_RESET_TIMER_DEFAULT  = 0u,
    ADS1158_SPI_RESET_TIMER_4096     = 0u,   // Reset when SCLK inactive for 4096fCLK cycles (256µs, fCLK = 16MHz) (default)
    ADS1158_SPI_RESET_TIMER_256      = 1u,   // Reset when SCLK inactive for 256fCLK cycles (16µs, fCLK = 16MHz).
} ads1158_SPI_reset_timer_E;

typedef enum ads1158_data_rate_E
{
    ADS1158_DATA_RATE_DEFAULT     = 3u,
    ADS1158_DATA_RATE_1821        = 0u, // Auto scan mode
    ADS1158_DATA_RATE_6168        = 1u, // Auto scan mode
    ADS1158_DATA_RATE_15123       = 2u, // Auto scan mode
    ADS1158_DATA_RATE_23739       = 3u, // Auto scan mode (Default)
    ADS1158_DATA_RATE_1953        = 0u, // Fixed channel mode
    ADS1158_DATA_RATE_7813        = 1u, // Fixed channel mode
    ADS1158_DATA_RATE_31250       = 2u, // Fixed channel mode
    ADS1158_DATA_RATE_125000      = 3u, // Fixed channel mode (Default)
} ads1158_data_rate_E;
/* Data rate of the converter. default = 11 */
/* | drate | sam/sec (auto-scan) | sam/sec (fixed-chan) |
* |  11   |         23739       |          125000      |
* |  10   |         15123       |           31250      |
* |  01   |          6168       |            7813      |
* |  00   |          1831       |            1953      |
*/

typedef enum ads1158_sensor_bias_source_E
{
    ADS1158_DATA_RATE_DEFAULT     = 0u,
    ADS1158_DATA_RATE_1821        = 0u, // Sensor bias current source off (default)
    ADS1158_DATA_RATE_6168        = 1u, // 1.5µA source
    ADS1158_DATA_RATE_15123       = 3u, // 24µA source
} ads1158_sensor_bias_source_E;

typedef enum ads1158_converter_delay_E
/* Sets the amount of time to delay after indexing to a new channel, before converting 
 * Setting is in units of 128/(Fclock Periods) 
 */
{
    ADS1158_CONVERTER_DELAY_DEFAULT  = 0u,
    ADS1158_CONVERTER_DELAY_0        = 0u,
    ADS1158_CONVERTER_DELAY_1        = 1u,
    ADS1158_CONVERTER_DELAY_2        = 2u,
    ADS1158_CONVERTER_DELAY_4        = 3u,
    ADS1158_CONVERTER_DELAY_8        = 4u,
    ADS1158_CONVERTER_DELAY_16       = 5u,
    ADS1158_CONVERTER_DELAY_32       = 6u,
    ADS1158_CONVERTER_DELAY_48       = 7u,
} ads1158_converter_delay_E;

typedef enum ads1158_idle_mode_E
/* This bit selects the Idle mode when the device is not converting, Standby or Sleep. The Sleep mode
 * offers lower power consumption but has a longer wake-up time to re-enter the run mode
 */
{
    ADS1158_IDLE_MODE_DEFAULT     = 1u,
    ADS1158_IDLE_MODE_STANDBY     = 0u, // Select standby mode
    ADS1158_IDLE_MODE_SLEEP       = 1u, // Select sleep mode (default)
} ads1158_idle_mode_E;

typedef enum ads1158_channel_enable_E
/* This bit selects the Idle mode when the device is not converting, Standby or Sleep. The Sleep mode
 * offers lower power consumption but has a longer wake-up time to re-enter the run mode
 */
{
    ADS1158_CHANNEL_ENABLE_DEFAULT  = 0u,
    ADS1158_CHANNEL_DISABLED        = 0u, // Channel not selected within a reading sequence.
    ADS1158_CHANNEL_ENABLED         = 1u, // Channel selected within a reading sequence.
} ads1158_channel_enable_E;

typedef enum ads1158_GPIO_direction_E
{
    ADS1158_GPIO_DIRECTION_DEFAULT  = 1u,
    ADS1158_GPIO_DIRECTION_OUTPUT   = 0u, // GPIO is an output
    ADS1158_GPIO_DIRECTION_INPUT    = 1u, // GPIO is an input (Default)
} ads1158_GPIO_direction_E;

typedef enum ads1158_GPIO_value_E
{
    ADS1158_GPIO_VALUE_DEFAULT  = 0u,
    ADS1158_GPIO_VALUE_LOW      = 0u, // GPIO is logic low (default)
    ADS1158_GPIO_VALUE_HIGH     = 1u, // GPIO is logic high
} ads1158_GPIO_value_E;

typedef enum ads1158_device_id_E
{
    ADS1158_DEVICE_ADS1258      = 0u, // ADS1258 (24-bit ADC)
    ADS1158_DEVICE_ADS1158      = 1u, // ADS1158 (16-bit ADC)
} ads1158_device_id_E;

/* ===========================================================================================================================
 * Private Structure definitions
 * ===========================================================================================================================
*/

//don't forget structs go LSB first
typedef union ads1158_config0_S
{
    uint8_t char reg; //0b00001010 = default config0 value
    struct //register bitfield definition
    {
        //lsb
        uint8_t zeroLSB :1; // ads1158_force_zero_E
        uint8_t stat    :1; // ads1158_stat_byte_E
        uint8_t chop    :1; // ads1158_chop_E
        uint8_t clkenb  :1; // ads1158_clkenb_E
        uint8_t bypass  :1; // ads1158_bypass_E
        uint8_t muxmod  :1; // ads1158_mux_mode_E
        uint8_t spirst  :1; // ads1158_SPI_reset_timer_E
        uint8_t zeroMSB :1; // ads1158_force_zero_E
        //msb
    };
} ads1158_config0_S;

typedef union ads1158_config1_S
{
    uint8_t char reg; //0x83 = default config1 value
    struct //register bitfield definition
    {
        //lsb
        uint8_t drate  :2; // ads1158_data_rate_E
        uint8_t sbcs   :2; // ads1158_sensor_bias_source_E
        uint8_t dly    :3; // ads1158_converter_delay_E
        uint8_t idlmod :1; // ads1158_idle_mode_E
        //msb
    };
} ads1158_config1_S;

typedef union ads1158_muxsch_S
{
    uint8_t char reg; //0x00 = default muxsch value
    struct //register bitfield definition
    {
        //lsb
        uint8_t AINN :4; //Selects the analog input channel for the negative ADC input
        uint8_t AINP :4; //Selects the analog input channel for the positive ADC input
        //msb
    };
} ads1158_muxsch_S;

typedef union ads1158_muxdif_S
{
    uint8_t char reg; //0x00 = default muxdif value
    struct //register bitfield definition
    {
        //lsb
        uint8_t diff0 :1; //Select the diff 0 channel for auto-scan mode - ads1158_channel_enable_E
        uint8_t diff1 :1; //Select the diff 1 channel for auto-scan mode - ads1158_channel_enable_E
        uint8_t diff2 :1; //Select the diff 2 channel for auto-scan mode - ads1158_channel_enable_E
        uint8_t diff3 :1; //Select the diff 3 channel for auto-scan mode - ads1158_channel_enable_E
        uint8_t diff4 :1; //Select the diff 4 channel for auto-scan mode - ads1158_channel_enable_E
        uint8_t diff5 :1; //Select the diff 5 channel for auto-scan mode - ads1158_channel_enable_E
        uint8_t diff6 :1; //Select the diff 6 channel for auto-scan mode - ads1158_channel_enable_E
        uint8_t diff7 :1; //Select the diff 7 channel for auto-scan mode - ads1158_channel_enable_E
        //msb
    };
} ads1158_muxdif_S;

typedef union ads1158_muxsg0_S
{
    uint8_t char reg; //0xFF = default muxsg0 value
    struct //register bitfield definition
    {
        //lsb
        uint8_t ain0 :1; //Select the AIN 0 channel for auto-scan mode - ads1158_channel_enable_E
        uint8_t ain1 :1; //Select the AIN 1 channel for auto-scan mode - ads1158_channel_enable_E
        uint8_t ain2 :1; //Select the AIN 2 channel for auto-scan mode - ads1158_channel_enable_E
        uint8_t ain3 :1; //Select the AIN 3 channel for auto-scan mode - ads1158_channel_enable_E
        uint8_t ain4 :1; //Select the AIN 4 channel for auto-scan mode - ads1158_channel_enable_E
        uint8_t ain5 :1; //Select the AIN 5 channel for auto-scan mode - ads1158_channel_enable_E
        uint8_t ain6 :1; //Select the AIN 6 channel for auto-scan mode - ads1158_channel_enable_E
        uint8_t ain7 :1; //Select the AIN 7 channel for auto-scan mode - ads1158_channel_enable_E
        //msb
    };
} ads1158_muxsg0_S;

typedef union ads1158_muxsg1_S
{
    uint8_t char reg; //0xFF = default muxsg1 value
    struct //register bitfield definition
    {
        //lsb
        uint8_t ain8 :1; //Select the AIN 8 channel for auto-scan mode   - ads1158_channel_enable_E
        uint8_t ain9 :1; //Select the AIN 9 channel for auto-scan mode   - ads1158_channel_enable_E
        uint8_t ain10 :1; //Select the AIN 10 channel for auto-scan mode - ads1158_channel_enable_E
        uint8_t ain11 :1; //Select the AIN 11 channel for auto-scan mode - ads1158_channel_enable_E
        uint8_t ain12 :1; //Select the AIN 12 channel for auto-scan mode - ads1158_channel_enable_E
        uint8_t ain13 :1; //Select the AIN 13 channel for auto-scan mode - ads1158_channel_enable_E
        uint8_t ain14 :1; //Select the AIN 14 channel for auto-scan mode - ads1158_channel_enable_E
        uint8_t ain15 :1; //Select the AIN 15 channel for auto-scan mode - ads1158_channel_enable_E
        //msb
    };
} ads1158_muxsg1_S;

typedef union ads1158_sysred_S
{
    uint8_t char reg; //0x00 = default sysred value
    struct //register bitfield definition
    {
        //lsb
        uint8_t offset :1;  //Select the offset channel for auto-scan mode - ads1158_channel_enable_E
        uint8_t zero0  :1;  //Must be 0
        uint8_t vcc    :1;  //Select the vcc channel for auto-scan mode    - ads1158_channel_enable_E
        uint8_t temp   :1;  //Select the temp channel for auto-scan mode   - ads1158_channel_enable_E
        uint8_t gain   :1;  //Select the gain channel for auto-scan mode   - ads1158_channel_enable_E
        uint8_t ref    :1;  //Select the ref channel for auto-scan mode    - ads1158_channel_enable_E
        uint8_t zero1  :1;  //Must be 0
        uint8_t zero2  :1;  //Must be 0
        //msb
    };
} ads1158_sysred_S;

typedef union ads1158_gpioc_S
{
    uint8_t char reg; //0xFF = default GPIOC value
    struct //register bitfield definition
    {
        //lsb
        uint8_t cio0 :1; //digital I/O configuration bit for pin GPIO0 - ads1158_GPIO_direction_E
        uint8_t cio1 :1; //digital I/O configuration bit for pin GPIO1 - ads1158_GPIO_direction_E
        uint8_t cio2 :1; //digital I/O configuration bit for pin GPIO2 - ads1158_GPIO_direction_E
        uint8_t cio3 :1; //digital I/O configuration bit for pin GPIO3 - ads1158_GPIO_direction_E
        uint8_t cio4 :1; //digital I/O configuration bit for pin GPIO4 - ads1158_GPIO_direction_E
        uint8_t cio5 :1; //digital I/O configuration bit for pin GPIO5 - ads1158_GPIO_direction_E
        uint8_t cio6 :1; //digital I/O configuration bit for pin GPIO6 - ads1158_GPIO_direction_E
        uint8_t cio7 :1; //digital I/O configuration bit for pin GPIO7 - ads1158_GPIO_direction_E
        //msb
    };
} ads1158_gpioc_S;

typedef union ads1158_gpiod_S
{
    uint8_t char reg; //0x00 = default GPIOD value
    struct //register bitfield definition
    {
        //lsb
        uint8_t dio0 :1; //digital I/O data bit for pin GPIO0 - ads1158_GPIO_value_E
        uint8_t dio1 :1; //digital I/O data bit for pin GPIO1 - ads1158_GPIO_value_E
        uint8_t dio2 :1; //digital I/O data bit for pin GPIO2 - ads1158_GPIO_value_E
        uint8_t dio3 :1; //digital I/O data bit for pin GPIO3 - ads1158_GPIO_value_E
        uint8_t dio4 :1; //digital I/O data bit for pin GPIO4 - ads1158_GPIO_value_E
        uint8_t dio5 :1; //digital I/O data bit for pin GPIO5 - ads1158_GPIO_value_E
        uint8_t dio6 :1; //digital I/O data bit for pin GPIO6 - ads1158_GPIO_value_E
        uint8_t dio7 :1; //digital I/O data bit for pin GPIO7 - ads1158_GPIO_value_E
        //msb
    };
} ads1158_gpiod_S;

typedef union ads1158_device_id_S
{
    uint8_t char reg;
    struct //register bitfield definition
    {
        //lsb
        uint8_t id0 :1; //Factory-programmed ID bits. Read-only.
        uint8_t id1 :1; //Factory-programmed ID bits. Read-only.
        uint8_t id2 :1; //Factory-programmed ID bits. Read-only.
        uint8_t id3 :1; //Factory-programmed ID bits. Read-only.
        uint8_t id4 :1; //Factory-programmed ID bits. Read-only. - ads1158_device_id_E
        uint8_t id5 :1; //Factory-programmed ID bits. Read-only.
        uint8_t id6 :1; //Factory-programmed ID bits. Read-only.
        uint8_t id7 :1; //Factory-programmed ID bits. Read-only.
        //msb
    };
} ads1158_device_id_S;


//don't forget structs go LSB first
typedef struct ads1158_channel_data_S
{
    float voltage; //This is the converted voltage for for the channel
    uint8_t int attemptCount; //This is a counter for how many times we had to tell the ADC to convert. This is to ensure the ADC isn't resetting
    union
    {
        struct
        {
            uint8_t int data; //full 16 bit voltage data value
        };
        struct
        {
            uint8_t char dataLSB; //second recieved byte of the voltage data
            uint8_t char dataMSB; //first recieved byte of the voltage data
        };
    };

    union
    {
        struct
        {
            uint8_t char status; // full status byte
        };
        struct //breakdown of status byte into important bits
        {
            uint8_t char channelID :5; //channel ID, the channel that this data is for
            uint8_t bool lowPowerSupplyFlag :1;  //This bit indicates that the analog power-supply voltage (AVDD ? AVSS) is below a preset limit (4.3V typically)
            uint8_t bool overVoltageFlag :1; //When this bit is set, it indicates that the differential voltage //applied to the ADC inputs have exceeded the range of the converter |VIN| > 1.06VREF.
            uint8_t bool newFlag :1; //Channel data have been updated since the last read operation
        };
    };
} ads1158_channel_data_S;


/* ===========================================================================================================================
 * Private module variables
 * ===========================================================================================================================
*/

/* ===========================================================================================================================
 * Private module function declarations
 * ===========================================================================================================================
*/

/* ===========================================================================================================================
 *  Module function definitions
 * ===========================================================================================================================
*/
