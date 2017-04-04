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

typedef enum ads1158_register_E
{
    ADS1158_REGISTER_CONFIG0 = 0u,
    ADS1158_REGISTER_CONFIG1 = 1u,
    ADS1158_REGISTER_MUXSCH  = 2u,
    ADS1158_REGISTER_MUXDIF  = 3u,
    ADS1158_REGISTER_MUXSG0  = 4u,
    ADS1158_REGISTER_MUXSG1  = 5u,
    ADS1158_REGISTER_SYSRED  = 6u,
    ADS1158_REGISTER_GPIOC   = 7u,
    ADS1158_REGISTER_GPIOD   = 8u,
    ADS1158_REGISTER_ID      = 9u,
} ads1158_register_E;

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

typedef enum ads1158_new_status_E
{
    ADS1158_OLD_DATA     = 0u, // Channel data have not been updated since the last read operation.
    ADS1158_NEW_DATA     = 1u, // Channel data have been updated since the last read operation.
} ads1158_new_status_E;

typedef enum ads1158_over_voltage_flag_E
{
    ADS1158_VOLTAGE_IN_RANGE  = 0u, // The differential voltage applied to the inputs is within standard operating range.
    ADS1158_OVER_VOLTAGE      = 1u, // The differential voltage applied to the ADC inputs have exceeded the range of the converter |VIN| > 1.06VREF
} ads1158_over_voltage_flag_E;

typedef enum ads1158_supply_under_voltage_E
{
    ADS1158_SUPPLY_GOOD           = 0u, // The (AVDD – AVSS) value is above 4.3V
    ADS1158_SUPPLY_UNDER_VOLTAGE  = 1u, // The (AVDD – AVSS) value has fallen below 4.3V
} ads1158_supply_under_voltage_E;

typedef enum ads1158_command_E
{
    ADS1158_COMMAND_CHANNEL_DATA_READ_DIRECT   = 0u, // Toggle CS or allow SPI timeout before sending command
    ADS1158_COMMAND_CHANNEL_DATA_READ_COMMAND  = 1u, // Set MUL = 1; status byte always included in data
    ADS1158_COMMAND_REGISTER_READ_COMMAND      = 2u, // A[3:0] = 0000
    ADS1158_COMMAND_REGISTER_WRITE_COMMAND     = 3u, //
    ADS1158_COMMAND_PULSE_CONVERT_COMMAND      = 4u, // MUL, A[3:0] are don't care
    ADS1158_COMMAND_RESERVED                   = 5u, //
    ADS1158_COMMAND_RESET_COMMAND              = 6u, // MUL, A[3:0] don't care
    // There is a copy of ADS1158_COMMAND_CHANNEL_DATA_READ_DIRECT at 7u
} ads1158_command_E;

typedef enum ads1158_multiple_register_access_E
{
    ADS1158_MULTIPLE_REGISTER_ACCESS_DISABLED = 0u, // Disable Multiple Register Access
    ADS1158_MULTIPLE_REGISTER_ACCESS_ENABLED  = 1u, // Enable Multiple Register Access
} ads1158_multiple_register_access_E;


typedef enum ads1158_state_E
{
    ADS1158_STATE_INIT_CONFIGURATION,
    ADS1158_STATE_STARTED,
    ADS1158_STATE_READ,
    // More states?
    // I think I will need to break ADS1158_STATE_INIT_CONFIGURATION into smaller states (multiple wait states...)
    ADS1158_STATE_ERROR,
} ads1158_state_E;

typedef enum ads1158_errors_E
{
    ADS1158_NO_ERRORS,
    //Populate with errors
} ads1158_errors_E;


/* ===========================================================================================================================
 * Private Structure definitions
 * ===========================================================================================================================
*/

//don't forget structs go LSB first
typedef union ads1158_config0_S
{
    uint8_t reg; //0b00001010 = default config0 value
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
    uint8_t reg; //0x83 = default config1 value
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
    uint8_t reg; //0x00 = default muxsch value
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
    uint8_t reg; //0x00 = default muxdif value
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
    uint8_t reg; //0xFF = default muxsg0 value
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
    uint8_t reg; //0xFF = default muxsg1 value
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
    uint8_t reg; //0x00 = default sysred value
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
    uint8_t reg; //0xFF = default GPIOC value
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
    uint8_t reg; //0x00 = default GPIOD value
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
    uint8_t reg;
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
//    float voltage; //This is the converted voltage for for the channel
    union
    {
        struct
        {
            int8_t data; //full 16 bit voltage data value. Stored in Binary Twos Compliment form
        };
        struct
        {
            uint8_t dataLSB; //second recieved byte of the voltage data
            uint8_t dataMSB; //first recieved byte of the voltage data
        };
    };

    union
    {
        struct
        {
            uint8_t status; // full status byte
        };
        struct //breakdown of status byte into important bits
        {
            uint8_t channelID                :5; //ads1158_channel_E

            /* This bit is reset when the value rises 50mV higher (typically) than the lower trip point. 
             * The output data of the ADC may not be valid under low power-supply conditions. */
            uint8_t powerSupplyUnderVoltage  :1; // ads1158_supply_under_voltage_E
            
            /* During over-range, the output code of the converter clips to either positive FS (VIN ≥ 1.06 × VREF) or negative FS (VIN ≤ –1.06 × VREF). 
             * This bit, with the MSB of the data, can be used to detect positive or negative over-range conditions. */
            uint8_t overVoltageFlag          :1; // ads1158_over_voltage_flag_E 
            uint8_t newFlag                  :1; // ads1158_new_status_E
        };
    };
} ads1158_channel_data_S;

typedef union ads1158_command_byte_S
{
    uint8_t command;
    struct //register bitfield definition
    {
        //lsb
        uint8_t registerAddress         :4; // ads1158_register_E
        uint8_t multipleRegisterAccess  :1; // ads1158_multiple_register_access_E
        uint8_t commandBits             :3; // ads1158_command_E
        //msb
    };
} ads1158_command_byte_S;


/* ===========================================================================================================================
 * Private module variables
 * ===========================================================================================================================
*/

/* Current state machine state of the motion module */
static ads1158_state_E ads1158CurrentState;
static ads1158_state_E ads1158NextState;

static uint8_t resetSPITimer;
static uint8_t resetConverterTimer;
static uint8_t startTimer;

/* ===========================================================================================================================
 * Private module function declarations
 * ===========================================================================================================================
*/

/* ===========================================================================================================================
 *  Module function definitions
 * ===========================================================================================================================
*/

void ads1158_enterState()
{
    switch (ads1158CurrentState)
    {
        case ADS1158_STATE_INIT_CONFIGURATION:
            resetSPITimer = 0;
            resetConverterTimer = 0;
            startTimer = 0;

            break;  /* END ADS1158_STATE_INIT_CONFIGURATION */

        case ADS1158_STATE_STARTED:

            break;  /* END ADS1158_STATE_STARTED */
            
        case ADS1158_STATE_READ:

            break;  /* END ADS1158_STATE_READ */

        default:
            /* We shouldn't be able to get here, but if we do; it's bad. */
            ads1158CurrentState = ADS1158_STATE_ERROR;

    } /* State machine switch statement */
}

void ads1158_processState()
{
    switch (ads1158CurrentState)
    {
        case ADS1158_STATE_INIT_CONFIGURATION:

            break;  /* END ADS1158_STATE_INIT_CONFIGURATION */

        case ADS1158_STATE_STARTED:

            break;  /* END ADS1158_STATE_STARTED */
            
        case ADS1158_STATE_READ:

            break;  /* END ADS1158_STATE_READ */

        default:
            /* We shouldn't be able to get here, but if we do; it's bad. */
            ads1158CurrentState = ADS1158_STATE_ERROR;

    } /* State machine switch statement */

    if (ADS1158_STATE_ERROR == ads1158NextState)
    {
        /* TODO: Perform real error Checking */
        DEBUG_SENTINAL("We hit an error state.");
        //motionErrorField = nextError;
    }

    ads1158CurrentState = ads1158NextState;
}


void ads1158_process_init_configuration()
{

}