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
#include "rotProfiler.h"
// *****************************************************************************
// *****************************************************************************
// Section: Main Entry Point
// *****************************************************************************
// *****************************************************************************

int main ( void )
{
    /* Initialize all modules */
    SYS_Initialize ( NULL );
    InitPrphls();
    InitFwdVars();
    InitRotVars();
    flash=false;
    POS1CNT = POS2CNT = 0;    // zero position counters
    NSLEEP_Set();
    calibrate_sensors();
    walls();
    while ( true )
    {
        /* Maintain state machines of all polled MPLAB Harmony modules. */
        SYS_Tasks ( );
        if (tick) {
            tick = false;
            //FwdMove(PulsesPerCell*2, FORWARD, 1, 250, 0);
            Rotate(DEG90,1,1,250);
            FwdRotController();
            if (rot.done) {
                InitFwdVars();
                InitRotVars();
                InitPrphls();
                Halt();
                while(true);
            }
        }
    }    

    /* Execution should not come here during normal operation */

    return ( EXIT_FAILURE );
}


/*******************************************************************************
 End of File
*/

