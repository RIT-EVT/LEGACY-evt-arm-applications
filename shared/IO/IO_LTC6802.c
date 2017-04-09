/* 
 * File:   IO_LTC6802.c
 *
 * Created on March 31, 2016, 10:07 PM
 */
#include <stdio.h>
#include "IO_LTC6802.h"
#include "IO_SPI.h"
#include "MC_board.h"
#include "EVT_std_debug.h"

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


/* === Array Sizes === */
#define CONFIG_ARR_SIZE   (6)
#define VOLTAGE_ARR_SIZE  (12)
#define VOLTAGE_REG_SIZE  (18)
#define PEC_REG_SIZE      (1)

/* Wait constant for x amount of task manager calls before new cell readings are taken */
#define WAITING_TM_ITERATIONS  (8)

/* Used for allocating space for cell voltage readings  */
#define MAX_NUM_BOARDS  (4)
#define BYTES_PER_BOARD (24) /* (2 byte voltage readings * 12 readings per board) */

/* Constants to interpret raw cell data */
#define LTC6802_VOLTAGE_BIT_MASK   (0x0FFF)
#define LTC6802_VOLTAGE_BIT_SHIFT  (4)
#define LTC6802_MILLIVOLTS_PER_BIT (1.5)

/* Under- and over-voltage comparison numbers.
 * Calculation as per data sheet:
 *        VOV / (16 * 1.5mV)
 *        VUV / (16 * 1.5mV)
 *
 * VUV = 3048mV - Desired undervoltage value for our battery cells
 * VOV = 4200mV -    "    overvoltage    "    "    "    "    "
 */
#define UNDER_VOLTAGE (127)
#define OVER_VOLTAGE  (175)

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
    LTC6802_WATCHDDOG_LOW        = 0u, /* (read only) WDTB pin at logic '0' */
    LTC6802_WATCHDDOG_HIGH       = 1u, /* (read only) WDTB pin at logic '1' */
} ltc6802_watchdog_timer_E;

typedef enum ltc6802_discharge_cell_E
{
    LTC6802_DISCHARGE_CELL_DEFAULT    = 0u,
    LTC6802_DISCHARGE_CELL_OFF        = 0u, /* Turn off discharge switch for cell */
    LTC6802_DISCHARGE_CELL_ON         = 1u, /* Turn on discharge switch for cell  */
} ltc6802_discharge_cell_E;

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
    LTC6802_CELL_UNDERVOLT_NOT_FLAGGED  = 0u, /* Cell not in undervolt state */
    LTC6802_CELL_UNDERVOLT_FLAGGED      = 1u  /* Cell in undervolt state */
} ltc6802_cell_undervolt_flag_E;

typedef enum ltc6802_cell_overvolt_flag_E
{
    LTC6802_CELL_OVERVOLT_NOT_FLAGGED  = 0u, /* Cell not in overvolt state */
    LTC6802_CELL_OVERVOLT_FLAGGED      = 1u  /* Cell in overvolt state */
} ltc6802_cell_overvolt_flag_E;

/* Enum for state machine */
typedef enum ltc6802_state_E
{
    LTC6802_START_AD_CONVERSION,
    LTC6802_CHECK_AD_FINISHED,
    LTC6802_READ_VOLTAGES,
    LTC6802_WAIT
} ltc6802_state_E;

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
            uint8_t cdc    :3;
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
    
} ltc6802_config_reg_group_S;


/* ===========================================================================================================================
 * Private module variables
 * ===========================================================================================================================
*/
static uint8_t ltc6802TotalBoards;
static ltc6802_config_reg_group_S ltc6802Config[MAX_NUM_BOARDS];
static ltc6802_state_E ltc6802CurrentState = LTC6802_START_AD_CONVERSION;
static ltc6802_state_E ltc6802NextState;
static uint8_t ltc6802WaitCount;
static uint8_t ltc6802Command;
io_ltc6802_cellV ltc6802AllCellVoltages[(MAX_NUM_BOARDS * BYTES_PER_BOARD)];

/* ===========================================================================================================================
 * Private module function declarations
 * ===========================================================================================================================
*/
static void ltc6802_writeConfig(ltc6802_config_reg_group_S *configReg);
static void ltc6802_readConfig(ltc6802_config_reg_group_S *configRead);
static void ltc6802_storeVoltages(uint8_t *cellVoltageReg, io_ltc6802_cellV *cellVoltages);
static void ltc6802_interpretVoltages(io_ltc6802_cellV *cellVoltages);
static void ltc6802_startVoltageADConvert();
static void ltc6802_setVMODE(io_ltc6802_vmode_E vmode);
static void ltc6802_setTOS(io_ltc6802_tos_E tos);

/* ===========================================================================================================================
 *  Module function definitions
 * ===========================================================================================================================
*/

void io_ltc6802_init(uint8_t numBoards, uint8_t boardPos)
{
    int boardNum;
    
    ltc6802TotalBoards = numBoards;
    
    /* Set top of stack and VMODE for each board*/
    if(boardPos == numBoards - 1) /* TOP BOARD */
    {
        ltc6802_setTOS(IO_LTC6802_TOP_OF_STACK);
        ltc6802_setVMODE(IO_LTC6802_VMODE_LOW);
    }
    else if(boardNum > 0) /* MIDDLE BOARDS */
    {
        ltc6802_setTOS(IO_LTC6802_MIDDLE_OF_STACK);
        ltc6802_setVMODE(IO_LTC6802_VMODE_LOW);
    }
    else /* BOTTOM BOARD */
    {   
        ltc6802_setTOS(IO_LTC6802_BOTTOM_OF_STACK);
        ltc6802_setVMODE(IO_LTC6802_VMODE_HIGH);
        
        /* Populate default configuration registers and set stack parameters */
        /* INDEX 0 IS THE BOTTOM BOARD */
        for(boardNum = 0; boardNum < ltc6802TotalBoards; boardNum++)
        {
            
            /* Configuration Register 0 */
            ltc6802Config[boardNum].cdc    = LTC6802_CDC_500MS;
            ltc6802Config[boardNum].CELL10 = LTC6802_12_CELL_MODE;
            ltc6802Config[boardNum].LVLPL  = LTC6802_LEVEL_POLL_MODE;
            ltc6802Config[boardNum].GPIO1  = LTC6802_GPIO_PULL_DOWN_ON;
            ltc6802Config[boardNum].GPIO2  = LTC6802_GPIO_PULL_DOWN_ON;
            
            /* Register 1 */
            ltc6802Config[boardNum].DCC1 = LTC6802_DISCHARGE_CELL_DEFAULT;
            ltc6802Config[boardNum].DCC2 = LTC6802_DISCHARGE_CELL_DEFAULT;
            ltc6802Config[boardNum].DCC3 = LTC6802_DISCHARGE_CELL_DEFAULT;
            ltc6802Config[boardNum].DCC4 = LTC6802_DISCHARGE_CELL_DEFAULT;
            ltc6802Config[boardNum].DCC5 = LTC6802_DISCHARGE_CELL_DEFAULT;
            ltc6802Config[boardNum].DCC6 = LTC6802_DISCHARGE_CELL_DEFAULT;
            ltc6802Config[boardNum].DCC7 = LTC6802_DISCHARGE_CELL_DEFAULT;
            ltc6802Config[boardNum].DCC8 = LTC6802_DISCHARGE_CELL_DEFAULT;
            
            /* Register 2 */
            ltc6802Config[boardNum].DCC9  = LTC6802_DISCHARGE_CELL_DEFAULT;
            ltc6802Config[boardNum].DCC10 = LTC6802_DISCHARGE_CELL_DEFAULT;
            ltc6802Config[boardNum].DCC11 = LTC6802_DISCHARGE_CELL_DEFAULT;
            ltc6802Config[boardNum].DCC12 = LTC6802_DISCHARGE_CELL_DEFAULT;
            ltc6802Config[boardNum].MC1I  = LTC6802_CELL_INTERRUPT_DEFAULT;
            ltc6802Config[boardNum].MC2I  = LTC6802_CELL_INTERRUPT_DEFAULT;
            ltc6802Config[boardNum].MC3I  = LTC6802_CELL_INTERRUPT_DEFAULT;
            ltc6802Config[boardNum].MC4I  = LTC6802_CELL_INTERRUPT_DEFAULT;
            
            /* Register 3 */
            ltc6802Config[boardNum].MC5I  = LTC6802_CELL_INTERRUPT_DEFAULT;
            ltc6802Config[boardNum].MC6I  = LTC6802_CELL_INTERRUPT_DEFAULT;
            ltc6802Config[boardNum].MC7I  = LTC6802_CELL_INTERRUPT_DEFAULT;
            ltc6802Config[boardNum].MC8I  = LTC6802_CELL_INTERRUPT_DEFAULT;
            ltc6802Config[boardNum].MC9I  = LTC6802_CELL_INTERRUPT_DEFAULT;
            ltc6802Config[boardNum].MC10I = LTC6802_CELL_INTERRUPT_DEFAULT;
            ltc6802Config[boardNum].MC11I = LTC6802_CELL_INTERRUPT_DEFAULT;
            ltc6802Config[boardNum].MC12I = LTC6802_CELL_INTERRUPT_DEFAULT;
            
            /* Register 4 */
            ltc6802Config[boardNum].CFGR4 = UNDER_VOLTAGE;
            
            /* Register 5 */
            ltc6802Config[boardNum].CFGR5 = OVER_VOLTAGE;
        } /* for()...*/

        /* Write the config */
        ltc6802_writeConfig(ltc6802Config);
        
    } /* else */
}

/* Sets the top of stack pin for the board. TOS pin high for top of the stack only*/
static void ltc6802_setTOS(io_ltc6802_tos_E tos)
{
    MC_pin_setDirection(MC_BOARD_TOS, MC_PIN_OUTPUT);
    
    if(tos == IO_LTC6802_TOP_OF_STACK)
    {
        MC_GPIO_write(MC_BOARD_TOS, MC_PIN_HIGH);
    }
    else
    {
        MC_GPIO_write(MC_BOARD_TOS, MC_PIN_LOW);
    }
    
}

/* Sets the VMODE pin for a single board. Low for bottom of stack only.*/
static void ltc6802_setVMODE(io_ltc6802_vmode_E vmode)
{
    MC_pin_setDirection(MC_BOARD_VMODE, MC_PIN_OUTPUT);
    
    if(vmode == IO_LTC6802_VMODE_LOW)
    {
        MC_GPIO_write(MC_BOARD_VMODE, MC_PIN_LOW);
    }
    else
    {
        MC_GPIO_write(MC_BOARD_VMODE, MC_PIN_HIGH);
    }
}

/* Writes a new configuration for the LTCs on each board.
 * ASSUMES INDEX 0 IS THE BOTTOM BOARD.
 * IT IS REQUIRED TO WRITE CONFIGS IN ORDER FROM TOP TO BOTTOM */
static void ltc6802_writeConfig(ltc6802_config_reg_group_S *configReg)
{
    int8_t boardNum;
    uint8_t configArray[CONFIG_ARR_SIZE];
    uint8_t command[1];
    command[0] = LTC6802_CMD_WRITE_CONFIG;
    
    io_spi_toggleCSLow(MC_BOARD_CS_P);
    io_spi_write(command, 1);
    
    /* Populate configuration array with new desired config for each board */
    for(boardNum = ltc6802TotalBoards-1; boardNum >= 0; boardNum--)
    {
        configArray[0] = configReg[boardNum].CFGR0;
        configArray[1] = configReg[boardNum].CFGR1;
        configArray[2] = configReg[boardNum].CFGR2;
        configArray[3] = configReg[boardNum].CFGR3;
        configArray[4] = configReg[boardNum].CFGR4;
        configArray[5] = configReg[boardNum].CFGR5;
        
        /* Send the data to the config registers (TOP -> MID -> BOTTOM) */
        io_spi_write(configArray, CONFIG_ARR_SIZE);
    }
    
    io_spi_toggleCSHigh(MC_BOARD_CS_P);
    
}

/* Reads the configuration register from the LTC
 * ASSUMES INDEX 0 IS THE BOTTOM, SAME AS ABOVE
 * IT IS REQUIRED TO READ CONFIGS FROM TOP TO BOTTOM */
static void ltc6802_readConfig(ltc6802_config_reg_group_S *configRead)
{
    uint8_t boardNum;
    uint8_t configArray[CONFIG_ARR_SIZE];
    uint8_t command[1];
    command[0] = LTC6802_CMD_READ_CONFIG;
    
    /* Read the data from the config registers (BOTTOM -> MID -> TOP) */
    io_spi_toggleCSLow(MC_BOARD_CS_P);
    io_spi_write(command, 1);
    
    /* Populate configuration with newly-aquired config data */
    for(boardNum = 0; boardNum < ltc6802TotalBoards; boardNum++)
    {
        io_spi_read(configArray, CONFIG_ARR_SIZE);
        
        /* Boards are being read from bottom to top */
        configRead[boardNum].CFGR0 = configArray[0];
        configRead[boardNum].CFGR1 = configArray[1];
        configRead[boardNum].CFGR2 = configArray[2];
        configRead[boardNum].CFGR3 = configArray[3];
        configRead[boardNum].CFGR4 = configArray[4];
        configRead[boardNum].CFGR5 = configArray[5];
    }
    
    io_spi_toggleCSHigh(MC_BOARD_CS_P);
}

/* Used to read cell voltages on each iteration of task manager */
void io_ltc6802_stateMachine()
{
    uint8_t command[1];
    uint8_t cellVoltageReg[VOLTAGE_REG_SIZE + PEC_REG_SIZE];
    
    switch(ltc6802CurrentState)
    {
        case LTC6802_START_AD_CONVERSION:
            
            ltc6802_startVoltageADConvert();
            
            ltc6802NextState = LTC6802_CHECK_AD_FINISHED;
            break;
            
        case LTC6802_CHECK_AD_FINISHED:
            /* Send a polling command to the LTC to check for AD completion*/
            command[0] = LTC6802_CMD_POLL_AD_STATUS;
            io_spi_toggleCSLow(MC_BOARD_CS_P);
            io_spi_write(command, 1);
            io_spi_toggleCSHigh(MC_BOARD_CS_P);
            
            /* Change SPI input to GPIO to check if AD conversions are done */
            io_spi_close();
            MC_pin_setDirection(MC_BOARD_SDI_P, MC_PIN_INPUT);
            
            if(MC_GPIO_read(MC_BOARD_SDI_P) == MC_PIN_HIGH)
            {   
                ltc6802NextState = LTC6802_READ_VOLTAGES;
            }
            else
            {
                ltc6802NextState = LTC6802_CHECK_AD_FINISHED;
            }
            
            /* Make a new function in IO_SPI */
            io_spi_reopen(IO_SPI_FOSC_8, IO_SPI_MODE_11, IO_SPI_SAMPLE_MID);
            break;
            
        case LTC6802_READ_VOLTAGES:
            io_spi_toggleCSLow(MC_BOARD_CS_P);
            
            command[0] = LTC6802_CMD_READ_CELL_VOLTAGES;
            io_spi_write(command, 1);

            /* Iterate over each board and get voltages */
            for(int boardNum = 0; boardNum < ltc6802TotalBoards; boardNum++)
            {
                io_spi_read(cellVoltageReg, (VOLTAGE_REG_SIZE + PEC_REG_SIZE));
                
                /* Make this data usable */
                ltc6802_storeVoltages(cellVoltageReg, &ltc6802AllCellVoltages[boardNum]);
            }
            
            io_spi_toggleCSHigh(MC_BOARD_CS_P);
            ltc6802NextState = LTC6802_WAIT;
            
            break;
            
        case LTC6802_WAIT:
        
            /* Empty 10 ms task manager cycles until 100 ms is reached again.
             * This is because AD conversions are variably dependent on number of
             * active boards and also takes longer than 10 ms */
            if(ltc6802WaitCount < WAITING_TM_ITERATIONS)
            {
                ltc6802WaitCount++;
                ltc6802NextState = LTC6802_WAIT;
            }
            else
            {
                ltc6802WaitCount = 0;
                ltc6802NextState = LTC6802_START_AD_CONVERSION;
            }
            
            break;
    }
    
    /* Advance to next state */
    ltc6802CurrentState = ltc6802NextState;
}


/* Store all voltage data from 18 8-bit voltage registers into 12 12-bit data types */
static void ltc6802_storeVoltages(uint8_t *cellVoltageReg, io_ltc6802_cellV *cellVoltages)
{
    uint8_t i, wordCount;
    wordCount = 0;

    /* Each voltage reading is 12 bits, and therefore two voltages
     * are stored evenly across three 8-bit registers.
     * PEC error reg is ignored here */
    for(i = 0; i < VOLTAGE_REG_SIZE -1; i+=3)
    {
        /* First cell reading in all of first reg and lower 4
        * bits of second reg */
        cellVoltages[wordCount].lowBits  = cellVoltageReg[i];
        cellVoltages[wordCount].highBits = cellVoltageReg[i+1];
        cellVoltages[wordCount].value    = cellVoltages[wordCount].value & LTC6802_VOLTAGE_BIT_MASK;
        wordCount++;
        
        /* Second cell reading in upper 4 bits of second reg
        * and all of third reg */
        cellVoltages[wordCount].lowBits  = cellVoltageReg[i+1];
        cellVoltages[wordCount].highBits = cellVoltageReg[i+2];
        cellVoltages[wordCount].value    = cellVoltages[wordCount].value >> LTC6802_VOLTAGE_BIT_SHIFT;
        wordCount++;
    }
    
    ltc6802_interpretVoltages(cellVoltages);
}

/* Convert raw cell data to voltage values */
static void ltc6802_interpretVoltages(io_ltc6802_cellV *cellVoltages)
{
    uint8_t i;
    for(i = 0; i < VOLTAGE_ARR_SIZE; i++)
    {
        cellVoltages[i].value = (uint16_t)(cellVoltages[i].value * LTC6802_MILLIVOLTS_PER_BIT);
    }

}

/* Sends the command to start converting voltage readings to 
 * digital values in each register */
static void ltc6802_startVoltageADConvert()
{
    uint8_t command[1];
    command[0] = LTC6802_CMD_START_CELL_VOLTAGE_AD;
    
    io_spi_toggleCSLow(MC_BOARD_CS_P);
    io_spi_write(command, 1);
    io_spi_toggleCSHigh(MC_BOARD_CS_P);
}

/* For battery balancer to get voltage readings */
io_ltc6802_cellV* io_ltc6802_getCellVoltages()
{
    return &ltc6802AllCellVoltages;
}

/* Changes current configuration based which cells currently need to be discharged */
void io_ltc6802_updateDischargeStatus(io_ltc6802_discharge_cell_E *dcc)
{
    int i;
    /* Set each discharge bit in the current config */
    for(i = 0; i < ltc6802TotalBoards; i+=12)
    {
        ltc6802Config[i].DCC1 = dcc[i];
        ltc6802Config[i].DCC2 = dcc[i+1];
        ltc6802Config[i].DCC3 = dcc[i+2];
        ltc6802Config[i].DCC4 = dcc[i+3];
        ltc6802Config[i].DCC5 = dcc[i+4];
        ltc6802Config[i].DCC6 = dcc[i+5];
        ltc6802Config[i].DCC7 = dcc[i+6];
        ltc6802Config[i].DCC8 = dcc[i+7];
        ltc6802Config[i].DCC9 = dcc[i+8];
        ltc6802Config[i].DCC10 = dcc[i+9];
        ltc6802Config[i].DCC11 = dcc[i+10];
        ltc6802Config[i].DCC12 = dcc[i+11];
        
    }
    /* Write new discharge status to current config */
    ltc6802_writeConfig(ltc6802Config);
    
}


/* Tests if the configuration register can be written to and read from */
void io_ltc6802_testLTC()
{
    /* Garbage values to make sure they properly get overwritten when grabbing
     data from the config register*/
    ltc6802_config_reg_group_S testReadConfig[MAX_NUM_BOARDS];
    testReadConfig[0].CFGR0 = 0xFF;
    testReadConfig[0].CFGR1 = 0xFF;
    testReadConfig[0].CFGR2 = 0xFF;
    testReadConfig[0].CFGR3 = 0xFF;
    testReadConfig[0].CFGR4 = 0xFF;
    testReadConfig[0].CFGR5 = 0xFF;

    /* Writes the current config and reads it back */
    ltc6802_writeConfig(ltc6802Config);
    ltc6802_readConfig(testReadConfig);
    
    
    DEBUG_ASSERT((testReadConfig[0].WDT), "WATCHDOG TRIPPED");
    DEBUG_ASSERT((!(testReadConfig[0].WDT)), "NO WATCHDOG ERRORS");

    DEBUG_ASSERT(((ltc6802Config[0].CFGR0 & 0x7F) == (testReadConfig[0].CFGR0 & 0x7F)), "CFGR0 ERROR");
    printf("Value written: %d\n\r", ltc6802Config[0].CFGR0);
    printf("Value read: %d\n\r", testReadConfig[0].CFGR0);
    DEBUG_ASSERT((ltc6802Config[0].CFGR1 == testReadConfig[0].CFGR1), "CFGR1 ERROR");
    printf("Value written: %d\n\r", ltc6802Config[0].CFGR1);
    printf("Value read: %d\n\r", testReadConfig[0].CFGR1);
    DEBUG_ASSERT((ltc6802Config[0].CFGR2 == testReadConfig[0].CFGR2), "CFGR2 ERROR");
    printf("Value written: %d\n\r", ltc6802Config[0].CFGR2);
    printf("Value read: %d\n\r", testReadConfig[0].CFGR2);
    DEBUG_ASSERT((ltc6802Config[0].CFGR3 == testReadConfig[0].CFGR3), "CFGR3 ERROR");
    printf("Value written: %d\n\r", ltc6802Config[0].CFGR3);
    printf("Value read: %d\n\r", testReadConfig[0].CFGR3);
    DEBUG_ASSERT((ltc6802Config[0].CFGR4 == testReadConfig[0].CFGR4), "CFGR4 ERROR");
    printf("Value written: %d\n\r", ltc6802Config[0].CFGR4);
    printf("Value read: %d\n\r", testReadConfig[0].CFGR4);
    DEBUG_ASSERT((ltc6802Config[0].CFGR5 == testReadConfig[0].CFGR5), "CFGR5 ERROR");
    printf("Value written: %d\n\r", ltc6802Config[0].CFGR5);
    printf("Value read: %d\n\r", testReadConfig[0].CFGR5);

}


