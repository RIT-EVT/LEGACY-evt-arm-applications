/*
 * File:    MC_CAN.c
 * Date:    1/7/17
 */

#include "MC_CAN.h"
#include "MC_board.h"
#include "MC_processor.h"

#include "MC_pin.h"
#include "MC_GPIO.h"

/* =============================================================================
 * Private Module constant definitions
 * =============================================================================
 */

#define MC_CAN_CONFIG_MODE 0b100

/* ===========================================================================================================================
 * Private module variables
 * ===========================================================================================================================
 */


/* ===========================================================================================================================
 * Private module function declarations
 * ===========================================================================================================================
 */

void MC_CAN_setupCANPins();
void MC_CAN_enterConfigMode();

/* ===========================================================================================================================
 *  Module function definitions
 * ===========================================================================================================================
 */

void MC_CAN_init()
{

    MC_CAN_setupCANPins();








/*///////////////*/////////////////////////////////////////////////
#if (ALT_CAN_PINS)
    TRISCbits.TRISC6 = TRIS_WRITE;
    LATCbits.LATC6 = TRIS_WRITE;

    TRISCbits.TRISC7 = TRIS_READ;
    LATCbits.LATC7 = TRIS_READ;

#else
    TRISBbits.TRISB2 = TRIS_WRITE;
    LATBbits.LATB2 = TRIS_WRITE;

    TRISBbits.TRISB3 = TRIS_READ;
    LATBbits.LATB3 = TRIS_READ;
#endif


    PIE3 = 0;
    PIR3 = 0;

    //Enable both recieve buffer interrupts
    //look up page 434 of the data sheet
    PIE5bits.RXB1IE = 1;
    PIE5bits.RXB0IE = 1;

    PIE5bits.TXB0IE = 1;

    CANCONbits.REQOP = CONFIG_MODE;  /*Set Configuration Mode i.e. CANCON = '10XXXXXX'*/
    while(CANSTATbits.OPMODE != CONFIG_MODE){
        /* Wait until config mode is set */
    }


    BRGCON1bits.BRP = BAUD_RATE_PRESCALER;
    BRGCON1bits.SJW = SYNC_JUMP_WIDTH -1;

    BRGCON2bits.SEG2PHTS = PHASE_SEGMENT_2_SELECT;
    BRGCON2bits.SAM = NUM_SAMPLES;
    BRGCON2bits.SEG1PH = PHASE_SEGMENT_1 -1;
    BRGCON2bits.PRSEG = PROPOGATION_SEGMENT -1;

    BRGCON3bits.WAKDIS = WAKE_UP_DISABLED;
    BRGCON3bits.WAKFIL = WAKE_UP_FILTER;
    BRGCON3bits.SEG2PH = PHASE_SEGMENT_2 -1;

    CIOCONbits.CLKSEL = 1;

    ECANCONbits.MDSEL = LEGACY_MODE;

    /* Initialize RBX0CON*/
    //Turn the mask/filter on. 
    //This is needed to stop the the recieve buffer from picking up the transmit's messages
    RXB0CONbits.RXM1 = 0;
    RXB0CONbits.RXM0 = 1;
    RXB0CONbits.RB0DBEN = 0;
    //set the mask to 0 to see everything on the bus
    RXM0SIDH = 0x00;
    RXM0SIDLbits.SID = 0x00;

    /* Initialize RBX1CON */
    RXB1CONbits.RXM1 = 0;
    RXB1CONbits.RXM0 = 1;
    RXB1CONbits.FILHIT2 = 000;  /* same filter as RXB0CON */
    RXM1SIDH = 0x00;
    RXM1SIDLbits.SID = 0x00;

    /* Return to normal Mode once all config. registers are set */
    CANCONbits.REQOP = NORMAL_MODE; /* i.e. CANCON = '' */
    while(CANSTATbits.OPMODE != NORMAL_MODE){
        /* Wait until normal mode is set  */
    }

    //init global CAN variables
    CAN_bufferIndex = 0;

    #if CAN_DEBUG
        printf("\r\nWelcome to CAN debugging! CANInit has just finished\r\n");
    #endif
}


void MC_CAN_setupCANPins()
{
    if ((MC_BOARD_CANTX == MC_PIN_RB2) && (MC_BOARD_CANRX == MC_PIN_RB3))
    //Standard CAN pin configuration
    {
        //Set RB2 to an output pin and set it low
        MC_pin_setDirection(MC_PIN_RB2, MC_PIN_OUTPUT);
        MC_GPIO_write(MC_PIN_RB2, MC_PIN_LOW);

        //Set RB3 to an input pin
        MC_pin_setDirection(MC_PIN_RB3, MC_PIN_INPUT);
    }
    else if ((MC_BOARD_CANTX == MC_PIN_RC6) && (MC_BOARD_CANRX == MC_PIN_RC7))
    //Alternate CAN pin configuration
    //It would be nice if we could change the CAN Mux here, but that appears to only be settable via the #pragma commands in MC_register_defaults.h file
    {
        //Set RC6 to an output pin and set it low
        MC_pin_setDirection(MC_PIN_RC6, MC_PIN_OUTPUT);
        MC_GPIO_write(MC_PIN_RC6, MC_PIN_LOW);

        //Set RC7 to an input pin
        MC_pin_setDirection(MC_PIN_RC7, MC_PIN_INPUT);
    }
}

void MC_CAN_enterConfigMode()
{
    CANCONbits.REQOP = MC_CAN_CONFIG_MODE;  /*Set Configuration Mode i.e. CANCON = '10XXXXXX'*/
    while(CANSTATbits.OPMODE != MC_CAN_CONFIG_MODE){
        /* Wait until config mode is set */
    }
}