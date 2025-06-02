/*******************************************************************************
  Main Source File

  Company:
    Microchip Technology Inc.

  File Name:
    main.c

  Summary:
    This file contains the "main" function for a project.

  Description:
    This file contains the "main" function for a project.  The
    "main" function calls the "SYS_Initialize" function to initialize the state
    machines of all modules in the system
 *******************************************************************************/

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include <stddef.h>                     // Defines NULL
#include <stdbool.h>                    // Defines true
#include <stdlib.h>                     // Defines EXIT_FAILURE
#include <stdio.h>
#include "definitions.h"                // SYS function prototypes
#include "global.h"
#include "init.h"
#include "FRcontroller.h"
#include "motor.h"
#include "moves.h"
#include "sensor.h"
#include "button.h"
#include "fram.h"

// *****************************************************************************
// *****************************************************************************
// Section: Main Entry Point
// *****************************************************************************
// *****************************************************************************

int main ( void )
{
    /* Initialise all modules */
    SYS_Initialize ( NULL );
    InitPeripherals();
    LED_LEFT_Clear();
    LED_RIGHT_Set();     
    // upload = LEFT or run = RIGHT
    if (wait_for_button() == LEFT) {
        flash=true;
        flash_rate = 20;
        upload();
        Halt(250);
    } else {
    //LEFT LED asks for press of left button to start calibration
    //RIGHT LED indicates calibration done - ready to go 
        calibrate_sensors();
        InitStart();  // ready for run
        while ( true )
        {
            /* Maintain state machines of all polled MPLAB Harmony modules. */
            SYS_Tasks ( );
            if (tick) {
                tick = false;
                // move(d2go, dir,acc,maxspeed,endspeed)
                // dir = FWD,REV,CW,ACW
                Move(CELL*15 + START_OFFSET, FWD, 4000, 3000, 0);
                write_record();
                if (prf.done) {
                        InitStart();
                        flash=true;
                        Halt(50);
                        while(true);
                }
            }
        }
    }
    /* Execution should not come here during normal operation */
    return ( EXIT_FAILURE );
}
/*****************************************************************************/
