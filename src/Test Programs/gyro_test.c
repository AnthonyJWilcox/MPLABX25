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
 * 
 * Test1.c tests buttons, leds and UART TX/RX to terminal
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
#include "button.h"
#include "fram.h"
#include "gyro.h"

// *****************************************************************************
// *****************************************************************************
// Section: Main Entry Point
// *****************************************************************************
// *****************************************************************************

int main ( void )
{
    int i=0;
    char c;
    int32_t sum=0, offset=0;
    int16_t gyroval = 0;
    int sample_num, sample_rate;
    /* Initialize all modules */
    SYS_Initialize ( NULL );
    initialise_peripherals();
    while ( true )
    {
        printf("\r\nGyro test (gyro1.c)\r\n ");
        printf("\r\nCalibrating offset ...."); 
        sum=0; offset=0; gyroval=0;
        for (i=0; i<100;i++){
            CORETIMER_DelayMs(10);
            gyroval = gyroZ_read();
            sum = sum + gyroval;
            //printf("\r\n%d %d",gyroval, sum);
        }
        offset = sum / 100;
        printf("\r\nOffset: %d",offset);
        printf("\r\nStart data acquisition? ");
        while((c=getchar())!='y');
        //putchar(c);  // only if no local echo
        printf("\r\n");
        printf("No. of samples: "); 
        scanf("%d",&sample_num);
        printf("Sample rate (ms) : "); 
        scanf("%d",&sample_rate);
        printf("%d \r\n", sample_num);
        for (i=0; i<sample_num; i++) {
            gyroval = (int16_t) gyroZ_read();
            gyroval -= offset;
            printf("%d,", gyroval);
            CORETIMER_DelayMs(sample_rate);
           // gyroZ_read_and_output ();
        }
        printf ("\r\nTEST DONE\r\n");

        /* Maintain state machines of all polled MPLAB Harmony modules. */
        SYS_Tasks ( );
        
    }

    /* Execution should not come here during normal operation */

    return ( EXIT_FAILURE );
}


/*******************************************************************************
 End of File
*/

