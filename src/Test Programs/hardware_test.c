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
 * Test2.c tests YAMX2 hardware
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
  void leds_and_push_buttons(void)  
  {
    LED_LEFT_Clear();
    LED_RIGHT_Clear();
    printf("\r\n Press left button");
    wait_for_left_button();
    LED_LEFT_Set();
    printf(" .... Left LED should be ON");
    printf("\r\n Press right button");
    wait_for_right_button();
    LED_RIGHT_Set();    
    printf(" .... Right LED should be ON");
  }
  
  void gyro_test (void)
  {
    int i;
    printf("Gyro ");
    whoami();
    printf("\r\nGyro Z axis - 10 seconds of readings");
    for (i=0;i<20;i++) {
        printf("\r\ngyro Z: %d", (int16_t) gyroZ_read());
        CORETIMER_DelayMs(500);
    }     
  }
  
  void Encoders_and_FRAM(void)
  {
    int i;
    for (i=0; i<100; i++) {
        CORETIMER_DelayMs(100);
        left.pulse_count = POS1CNT;
        right.pulse_count = POS2CNT;
        printf("\r\n%5d %5d", POS1CNT, POS2CNT);
        write_record();  // write to fram
    }
    printf("\r\nReading data back from FRAM ..\r\n");
    CORETIMER_DelayMs(2000);

    upload();
  }
  
  void wall_sensors (void)
  {
  int i;
   printf("\r\nCalibrate wall sensors - press button next to lit LED");
    calibrate_sensors();
    for (i=0;i<10;i++) {
        read_all_sensors();
        printf("\r\n%04x %04x %04x %04x %04x %04x",sensor_current[0],sensor_current[1],
            sensor_current[2],sensor_current[3],sensor_current[4],sensor_current[5]);
        printf("\r\n");
        CORETIMER_DelayMs(1000);        
    }   
  }
int main ( void )
{
    char option;
    /* Initialize all modules */
    SYS_Initialize ( NULL );
    initialise_peripherals();
    
    do {
        printf("\r\nYAMX2 full hardware test (test2.c)\r\n ");
        printf("\r\n Choose from the following ...\r\n");
        printf("1: LEDs and Push Buttons\r\n");
        printf("2: Encoders and FRAM\r\n");
        printf("3: Wall sensors\r\n");
        printf("4. Gyro\r\n");
        printf("5. Test interrupts and quit2\r\n\r\n");
        printf("\r\nOption:");
        option = getchar();
        putchar (option);
        switch (option) {
            case '1': leds_and_push_buttons();
                break;
            case '2':Encoders_and_FRAM(); 
                break;
            case '3':wall_sensors();
                break;
            case '4': gyro_test();
                break; 
            case '5': break;
            default: break;
        }

    } while (option != '5');
    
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

