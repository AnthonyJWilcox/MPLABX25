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
    calibrate_sensors();
    while ( true )
    {
        /* Maintain state machines of all polled MPLAB Harmony modules. */
        SYS_Tasks ( );
        if (tick) {
            tick = false;
            Move(PulsesPerCell*2, FWD, 1, 250, 50);
            if (prf.done) {
                    InitAll();
                    Halt();
                    while(true);
            }
        }
    }    
    /* Execution should not come here during normal operation */
    return ( EXIT_FAILURE );
}
/*****************************************************************************/
