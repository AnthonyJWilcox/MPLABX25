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
enum dirn {FWD,REV,CW,ACW};

int main ( void )
{
    /* Initialise all modules */
    SYS_Initialize ( NULL );
    InitAll();
    LED_LEFT_Clear();
    LED_RIGHT_Set();     
    // upload = LEFT or run = RIGHT
    if (wait_for_button() == LEFT) {
        flash_rate = 100;
        upload();
    } else {
    //LEFT LED asks for press of left button to start calibration
    //RIGHT LED indicates calibration done - ready to go 
        calibrate_sensors();
        while ( true )
        {
            /* Maintain state machines of all polled MPLAB Harmony modules. */
            SYS_Tasks ( );
            if (tick) {
                tick = false;
                // move(d2go, dir, acc, maxspeed,)
                // SI units m,s
                Move(CELL*5, FWD, 1, 0.5, 0);
                // writing distance, sensor values
                write_record();
                if (prf.done) {
                        InitAll();
                        Halt();
                        while(true);
                }
            }
        }
    }
    /* Execution should not come here during normal operation */
    return ( EXIT_FAILURE );
}
/*****************************************************************************/
