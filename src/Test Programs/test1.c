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
    int character;
    /* Initialize all modules */
    SYS_Initialize ( NULL );
    initialise_peripherals();
    printf("\r\nBasic hardware test (test1.c)\r\n ");
    whoami();
    printf("\r\nGyro test Z axis");
    while(BUTTON_LEFT_Get() == 0) {
        printf("\r\ngyro Z: %d", (int16_t) gyroZ_read());
        CORETIMER_DelayMs(500);
    }
    printf("\r\n Press left button");
    wait_for_left_button();
    LED_LEFT_Set();
    printf(" .... Left LED should be ON");
    printf("\r\n Press right button");
    wait_for_right_button();
    LED_RIGHT_Set();    
    printf(" .... Right LED should be ON");
    printf("\r\n\r\nUART test:");
    printf("\r\n   Enter any character in terminal: ");
    character = getchar();
    printf("\r\n   The entered character is : ");
    putchar(character);
    printf("\r\nEncoder Test - left button to start, right button to exit");
    wait_for_left_button();
    while(BUTTON_RIGHT_Get() == 0) {
        CORETIMER_DelayMs(100);
        left.pulse_count = POS1CNT;
        right.pulse_count = POS2CNT;
        printf("\r\n%5d %5d", POS1CNT, POS2CNT);
        write_record();  // write to fram
    }
    printf("\r\nPress left button to read FRAM");
    while(BUTTON_LEFT_Get() == 0); // wait for left button
    upload();
    printf("\r\nPress right button to continue");
    while(BUTTON_RIGHT_Get() == 0); // wait for right button  
    printf("\r\nCalibrate wall sensors");
    calibrate_sensors();
    while(BUTTON_RIGHT_Get() == 0) {
        read_all_sensors();
        printf("\r\n%04x %04x %04x %04x %04x %04x",sensor_current[0],sensor_current[1],
            sensor_current[2],sensor_current[3],sensor_current[4],sensor_current[5]);
        printf("\r\n");
    }

    flash=true;
    printf("\r\n\r\n The LEDs should now be flashing to show ISR working\r\n");
    printf ("\r\nTEST DONE\r\n");
    while ( true )
    {
        /* Maintain state machines of all polled MPLAB Harmony modules. */
        SYS_Tasks ( );
        
    }

    /* Execution should not come here during normal operation */

    return ( EXIT_FAILURE );
}


/*******************************************************************************
 End of File
*/

