/* 
 * File:   IO_LTC6802.c
 *
 * Created on March 31, 2016, 10:07 PM
 */

#include "IO_LTC6802.h"
#include "IO_SPI.h"
#include "MC_board.h"

/* ========================================================================
 * Private Macro Definitions
 * ========================================================================
*/

/* Command Codes (See Table 6 page 23 of the datasheet) ====================================*/
/* Write Configuration Register Group */
#define LTC6802_CMD_WRITE_CONFIG              (0x01)
/* Read Configuration Register Group */
#define LTC6802_CMD_READ_CONFIG               (0x02)
/* Read Cell Voltage Register Group */
#define LTC6802_CMD_READ_CELL_VOLTAGES        (0x04)
/* Read Flag Register Group */
#define LTC6802_CMD_READ_FLAGS                (0x06)
/* Read Temperature Register Group */
#define LTC6802_CMD_READ_TEMPS                (0x08)
/* Start Cell Voltage A/D Conversions and Poll Status */
#define LTC6802_CMD_START_CELL_VOLTAGE_AD     (0x10)
/* Start Open Wire A/D Conversions and Poll Status */
#define LTC6802_CMD_START_OPEN_WIRE_AD        (0x20)
/* Start Temperature A/D Conversions and Poll Status */
#define LTC6802_CMD_START_TEMP_AD             (0x30)
/* Poll A/D Converter Status */
#define LTC6802_CMD_POLL_AD_STATUS            (0x40)
/* Poll Interrupt Status */
#define LTC6802_CMD_POLL_INTERRUPT_STATUS     (0x50)
/* Start Cell Voltage A/D Conversions and Poll Status, with Discharge Permitted */
#define LTC6802_CMD_START_CELL_VOLTAGE_AD_DC  (0x60)
/* Start Open Wire A/D Conversions and Poll Status, with Discharge Permitted */
#define LTC6802_CMD_START_OPEN_WIRE_AD_DC     (0x70)
/* =========================================================================================*/

#define LTC6802_ADC_RESOLUTION_BITS (12)

/* === Array Sizes === */
#define CONFIG_ARR_SIZE   (6)
#define VOLTAGE_ARR_SIZE  (12)
#define VOLTAGE_REG_SIZE  (18)
#define PEC_REG_SIZE      (1)

/* Constants to interpret raw cell data */
#define LTC6802_VOLTAGE_BIT_MASK  (0x0FFF)
#define LTC6802_VOLTAGE_BIT_SHIFT (4)
#define LTC6802_VOLTS_PER_BIT     (1.5)

/* ===========================================================================================================================
 * Private Enumerated type definitions
 * ===========================================================================================================================
 */
typedef enum ltc6802_comparator_duty_cycle_E
{
    LTC6802_CDC_DEFAULT      = 0u,

    /* UV/OV Comparator Period                = NA Standby mode
     * Vref Powered Down Between Measurements = Yes
     * Cell Voltage Measurement Time          = NA */
    LTC6802_CDC_OFF_STANDBY  = 0u,

    /* UV/OV Comparator Period                = NA
     * Vref Powered Down Between Measurements = No
     * Cell Voltage Measurement Time          = 13ms */
    LTC6802_CDC_OFF          = 1u,

    /* UV/OV Comparator Period                = 13ms
     * Vref Powered Down Between Measurements = No
     * Cell Voltage Measurement Time          = 13ms */
    LTC6802_CDC_13MS         = 2u,

    /* UV/OV Comparator Period                = 130ms
     * Vref Powered Down Between Measurements = No
     * Cell Voltage Measurement Time          = 13ms */
    LTC6802_CDC_130MS        = 3u,

    /* UV/OV Comparator Period                = 500ms
     * Vref Powered Down Between Measurements = No
     * Cell Voltage Measurement Time          = 13ms */
    LTC6802_CDC_500MS        = 4u,

    /* UV/OV Comparator Period                = 130ms
     * Vref Powered Down Between Measurements = Yes
     * Cell Voltage Measurement Time          = 21ms */
    LTC6802_CDC_130MS_PD     = 5u,

    /* UV/OV Comparator Period                = 500ms
     * Vref Powered Down Between Measurements = Yes
     * Cell Voltage Measurement Time          = 21ms */
    LTC6802_CDC_500MS_PD     = 6u,

    /* UV/OV Comparator Period                = 2000ms
     * Vref Powered Down Between Measurements = Yes
     * Cell Voltage Measurement Time          = 21ms */
    LTC6802_CDC_2000MS_PD    = 7u,
} ltc6802_comparator_duty_cycle_E;

typedef enum ltc6802_cell10_mode_E
{
    LTC6802_CELL_10_MODE_DEFAULT   = 0u,
    LTC6802_12_CELL_MODE           = 0u, /* 12 cell mode */
    LTC6802_10_CELL_MODE           = 1u, /* 10 cell mode */
} ltc6802_cell10_mode_E;

typedef enum ltc6802_level_poll_mode_E
{
    LTC6802_LEVEL_POLL_MODE_DEFAULT   = 0u,
    LTC6802_TOGGLE_POLL_MODE          = 0u, /* Toggle Polling */
    LTC6802_LEVEL_POLL_MODE           = 1u, /* Level Polling  */
} ltc6802_level_poll_mode_E;

typedef enum ltc6802_GPIO_E
{
    LTC6802_GPIO_DEFAULT         = 1u,
    LTC6802_GPIO_PULL_DOWN_ON    = 0u, /* (In write mode) => GPIO pin pull down on  */
    LTC6802_GPIO_LOW             = 0u, /* (In read mode)  => GPIO pin at logic '0'  */
    LTC6802_GPIO_PULL_DOWN_OFF   = 1u, /* (In write mode) => GPIO pin pull down off */
    LTC6802_GPIO_HIGH            = 1u, /* (In read mode)  => GPIO pin at logic '1'  */
} ltc6802_GPIO_E;

typedef enum ltc6802_watchdog_timer_E
{
    LTC6802_WATCHDDOG_LOW        = 0u, /* (read only) WDTB pin at logic ‘0’ */
    LTC6802_WATCHDDOG_HIGH       = 1u, /* (read only) WDTB pin at logic ‘1’ */
} ltc6802_watchdog_timer_E;

typedef enum ltc6802_discharge_cell_E
{
    LTC6802_DISCHARGE_CELL_DEFAULT    = 0u,
    LTC6802_DISCHARGE_CELL_OFF        = 0u, /* Turn off discharge switch for cell */
    LTC6802_DISCHARGE_CELL_ON         = 1u, /* Turn on discharge switch for cell  */
} ltc6802_watchdog_timer_E;

typedef enum ltc6802_undervolt_compare_E
{
    LTC6802_UNDERVOLT_COMPARE_DEFAULT = 0u,
    /* For the future we may use (VUV * 16* 1.5mV)
    for undervoltage comparison, using CDC duty cycles
    that are not 0 or 1*/
} ltc6802_undervolt_compare_E;

typedef enum ltc6802_overvolt_compare_E
{
    LTC6802_OVERVOLT_COMPARE_DEFAULT = 0u,
    /* For the future we may use (VOV * 16* 1.5mV)
    for undervoltage comparison, using CDC duty cycles
    that are not 0 or 1*/
} ltc6802_overvolt_compare_E;

typedef enum ltc6802_cell_interrupt_mask_E
{
    LTC6802_CELL_INTERRUPT_DEFAULT     = 0u,
    LTC6802_CELL_INTERRUPT_ENABLE    = 0u,  /* Enable cell interrupts for cell */
    LTC6802_CELL_INTERRUPT_CLEAR    = 1u   /* Clear cell interrupt flag AND TURNS
                                            * OFF CELL INTERRUPTS */
} ltc6802_cell_interrupt_mask_E;

typedef enum ltc6802_cell_undervolt_flag_E
{
    LTC6802_CELL_UNDERVOLT_FLAG_DEFAULT = 0u,
    LTC6802_CELL_UNDERVOLT_NOT_FLAGGED  = 0u, /* Cell not in undervolt state */
    LTC6802_CELL_UNDERVOLT_FLAGGED      = 1u  /* Cell in undervolt state */
} ltc6802_cell_undervolt_flag_E;

typedef enum ltc6802_cell_overvolt_flag_E
{
    LTC6802_CELL_OVERVOLT_FLAG_DEFAULT = 0u,
    LTC6802_CELL_OVERVOLT_NOT_FLAGGED  = 0u, /* Cell not in overvolt state */
    LTC6802_CELL_OVERVOLT_FLAGGED      = 1u  /* Cell in overvolt state */
} ltc6802_cell_overvolt_flag_E;

/* TODOs: Finish the other memory descriptions!
 *          - See table 12 on page 26 of the LTC Data sheet
 */ 

/* ===========================================================================================================================
 * Private Structure definitions
 * ===========================================================================================================================
 */
typedef struct ltc6802_config_reg_group_S
{
    union 
    {
        struct 
        {
            uint8_t CFGR0;
        };
        struct 
        {
            uint8_t CDC    :3;
            uint8_t CELL10 :1;
            uint8_t LVLPL  :1;
            uint8_t GPIO1  :1;
            uint8_t GPIO2  :1;
            uint8_t WDT    :1;
        };
    };

    union 
    {
        struct 
        {
            uint8_t CFGR1;
        };
        struct 
        {
            uint8_t DCC1 :1;
            uint8_t DCC2 :1;
            uint8_t DCC3 :1;
            uint8_t DCC4 :1;
            uint8_t DCC5 :1;
            uint8_t DCC6 :1;
            uint8_t DCC7 :1;
            uint8_t DCC8 :1;
        };
    };

    union
    {
        struct
        {
            uint8_t CFGR2;
        };
        struct
        {
            uint8_t DCC9 :1;
            uint8_t DCC10:1;
            uint8_t DCC11:1;
            uint8_t DCC12:1;
            uint8_t MC1I :1;
            uint8_t MC2I :1;
            uint8_t MC3I :1;
            uint8_t MC4I :1;
        };
    };
    
    union
    {
        struct
        {
            uint8_t CFGR3;
        };
        struct
        {
            uint8_t MC5I :1;
            uint8_t MC6I :1;
            uint8_t MC7I :1;
            uint8_t MC8I :1;
            uint8_t MC9I :1;
            uint8_t MC10I:1;
            uint8_t MC11I:1;
            uint8_t MC12I:1;
        };
    };
    
    union
    {
        struct
        {
            uint8_t CFGR4;
        };
        struct
        {
            uint8_t VUV0 :1;
            uint8_t VUV1 :1;
            uint8_t VUV2 :1;
            uint8_t VUV3 :1;
            uint8_t VUV4 :1;
            uint8_t VUV5 :1;
            uint8_t VUV6 :1;
            uint8_t VUV7 :1;
        };
    };
    
    union
    {
        struct
        {
            uint8_t CFGR5;
        };
        struct
        {
            uint8_t VOV0 :1;
            uint8_t VOV1 :1;
            uint8_t VOV2 :1;
            uint8_t VOV3 :1;
            uint8_t VOV4 :1;
            uint8_t VOV5 :1;
            uint8_t VOV6 :1;
            uint8_t VOV7 :1;
        };
    };
    
    
    /* TODOs: Finish the other bytes in the config register!
     *          - See table 7 on page 24 of the LTC Data sheet
     *        Make sure bit order in the bitfields are correct
     *        Note: The types of an object that uses a bitfield cannot be an enum...
     */ 
} ltc6802_config_reg_group_S;


/* ===========================================================================================================================
 * Private module variables
 * ===========================================================================================================================
*/

/* ===========================================================================================================================
 * Private module function declarations
 * ===========================================================================================================================
*/
void ltc6802_storeVoltages(uint8_t *cellVoltageReg, io_ltc6802_cellV *cellVoltages, uint8_t totalBoards);
void ltc6802_interpretVoltages(io_ltc6802_cellV *cellVoltages, uint8_t totalBoards);
void ltc6802_startVoltageADConvert();
/* ===========================================================================================================================
 *  Module function definitions
 * ===========================================================================================================================
*/

/* Writes a new configuration for the LTCs on each board.
 * ASSUMES INDEX 0 IS THE TOP BOARD, AS IT IS REQUIRED TO WRITE CONFIGS IN ORDER FROM TOP TO BOTTOM */
void io_ltc6802_writeConfig(ltc6802_config_reg_group_S *configReg, uint8_t totalBoards)
{
    uint8_t boardNum;
    uint8_t configArray[CONFIG_ARR_SIZE * totalBoards];
    
    /* Populate configuration array with new desired config for each board */
    for(boardNum = 0; boardNum < totalBoards; boardNum++)
    {
        configArray[0*boardNum] = configReg[boardNum].CFGR0;
        configArray[1*boardNum] = configReg[boardNum].CFGR1;
        configArray[2*boardNum] = configReg[boardNum].CFGR2;
        configArray[3*boardNum] = configReg[boardNum].CFGR3;
        configArray[4*boardNum] = configReg[boardNum].CFGR4;
        configArray[5*boardNum] = configReg[boardNum].CFGR5;
    }
    
    /* Send the data to the config registers (TOP -> MID -> BOTTOM) */
    io_spi_toggleCSLow(MC_BOARD_CS_P);
    io_spi_write(LTC6802_CMD_WRITE_CONFIG, 1);
    io_spi_write(configArray, (CONFIG_ARR_SIZE * totalBoards))
    io_spi_toggleCSHigh(MC_BOARD_CS_P);
    
}

/* Reads the configuration register from the LTC */
/* ASSUMES INDEX 0 IS THE TOP, SAME AS ABOVE */
void io_ltc6802_readConfig(ltc6802_config_reg_group_S *configRead, uint8_t totalBoards)
{
    uint8_t boardNum;
    uint8_t configArray[CONFIG_ARR_SIZE * totalBoards];
    
    /* Read the data from the config registers (BOTTOM -> MID -> TOP) */
    io_spi_toggleCSLow(MC_BOARD_CS_P);
    io_spi_write(LTC6802_CMD_READ_CONFIG, 1);
    io_spi_read(configArray, (CONFIG_ARR_SIZE * totalBoards));
    io_spi_toggleCSHigh(MC_BOARD_CS_P);
    
    /* Populate configuration with newly-aquired config data */
    for(boardNum = 0; boardNum < totalBoards; boardNum++)
    {
        /* Boards are being read from bottom to top, start at top index */
        configRead[totalBoards - boardNum].CFGR0 = configArray[0*boardNum];
        configRead[totalBoards - boardNum].CFGR1 = configArray[1*boardNum];
        configRead[totalBoards - boardNum].CFGR2 = configArray[2*boardNum];
        configRead[totalBoards - boardNum].CFGR3 = configArray[3*boardNum];
        configRead[totalBoards - boardNum].CFGR4 = configArray[4*boardNum];
        configRead[totalBoards - boardNum].CFGR5 = configArray[5*boardNum];
    }
}


void io_ltc6802_readCells(io_ltc6802_cellV *cellVoltages, uint8_t totalBoards)
{
    uint8_t readSize = ((VOLTAGE_REG_SIZE + PEC_REG_SIZE) * totalBoards);
    uint8_t cellVoltageRegs[readSize];
    
    /* START AD CONVERSION */
    ltc6802_startVoltageADConvert();
    
    /* DELAY ? */
    
    /* READ CELL VOLTAGES */
    io_spi_toggleCSLow(MC_BOARD_CS_P);
    io_spi_write(LTC6802_CMD_READ_CELL_VOLTAGES, 1);
    io_spi_read(cellVoltageRegs, readSize);
    io_spi_toggleCSHigh(MC_BOARD_CS_P);
    
    /* Make this data usable */
    ltc6802_storeVoltages(cellVoltageRegs, cellVoltages, totalBoards);
    
    
}

/* Store all voltage data from 18 8-bit voltage registers into 12 12-bit data types */
void ltc6802_storeVoltages(uint8_t *cellVoltageReg, io_ltc6802_cellV *cellVoltages, uint8_t totalBoards)
{
    uint8_t i, wordCount, boardNum;
    wordCount = 0;
    
    /* Convert and store voltage register values for each board */
    for(boardNum = 0; boardNum < totalBoards; boardNum++)
    {
        /* Each voltage reading is 12 bits, and therefore two voltages
         * are stored evenly across three 8-bit registers.
         * PEC error reg is ignored here */
        for(i = 0; i < VOLTAGE_REG_SIZE -1; i+=3)
        {
            /* First cell reading in all of first reg and lower 4
            * bits of second reg */
            cellVoltages[wordCount + boardNum].lowBits  = cellVoltageReg[i];
            cellVoltages[wordCount + boardNum].highBits = cellVoltageReg[i+1];
            cellVoltages[wordCount + boardNum].value    = cellVoltages[wordCount + boardNum].value & LTC6802_VOLTAGE_BIT_MASK;
            wordCount++;
            
            /* Second cell reading in upper 4 bits of second reg
            * and all of third reg */
            cellVoltages[wordCount + boardNum].lowBits  = cellVoltageReg[i+1];
            cellVoltages[wordCount + boardNum].highBits = cellVoltageReg[i+2];
            cellVoltages[wordCount + boardNum].value    = cellVoltages[wordCount + boardNum].value >> LTC6802_VOLTAGE_BIT_SHIFT;
            wordCount++;
        }
    }
    
    ltc6802_interpretVoltages(cellVoltages, totalBoards);
}

/* Convert raw cell data to voltage values */
void ltc6802_interpretVoltages(io_ltc6802_cellV *cellVoltages, uint8_t totalBoards)
{
    uint8_t i, boardNum;
    
    for(boardNum = 0; boardNum < totalBoards; boardNum++)
    {
        for(i = 0; i < VOLTAGE_ARR_SIZE; i++)
        {
            cellVoltages[i + boardNum].value = (cellVoltages[i + boardNum].value * LTC6802_VOLTS_PER_BIT);
        }
    }
}

void ltc6802_startVoltageADConvert()
{
    io_spi_toggleCSLow(MC_BOARD_CS_P);
    io_spi_write(LTC6802_CMD_START_CELL_VOLTAGE_AD, 1);
    io_spi_toggleCSHigh(MC_BOARD_CS_P);
}
