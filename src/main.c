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
#include "sensor.h"
#include "controller.h"
#include "motor.h"
#include "moves.h"
#include "fwdProfiler.h"
// *****************************************************************************
// *****************************************************************************
// Section: Main Entry Point
// *****************************************************************************
// *****************************************************************************

int main ( void )
{
    /* Initialize all modules */
    SYS_Initialize ( NULL );
    initialise_peripherals();
    initialise_variables();
    flash=true;
    fwd.desired_position = 0; //set controller to stationary
    rot.desired_position = 0;
    POS1CNT = POS2CNT = 0;    // zero position counters
    NSLEEP_Set();
    while ( true )
    {
        /* Maintain state machines of all polled MPLAB Harmony modules. */
        SYS_Tasks ( );
        if (tick) {
            tick = false;
            translate(PulsesPerCell, FORWARD, 0.1, 100, 0);
            if (fwd.done)
                while(true);
        }
    }    

    /* Execution should not come here during normal operation */

    return ( EXIT_FAILURE );
}


/*******************************************************************************
 End of File
*/

