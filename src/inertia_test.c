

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

uint16_t t;
/* Initialise all modules */
    SYS_Initialize ( NULL );
    InitPeripherals();
    InitStart();
    LED_LEFT_Clear();
    LED_RIGHT_Set();     
    // upload = LEFT or run = RIGHT
    if (wait_for_button() == LEFT) {
        flash_rate = 100;
        upload();
        flash_rate = 0;
    } else {
    //LEFT LED asks for press of left button to start calibration
    //RIGHT LED indicates calibration done - ready to go 
        CORETIMER_DelayMs(1000);
        t = 0;
        POS2CNT = 0;
        set_PWM_duty_left (20*PR2/100);
        set_PWM_duty_right(20*PR2/100);
        do 
        {
            /* Maintain state machines of all polled MPLAB Harmony modules. */
            SYS_Tasks ( );
            if (tick) {
                tick = false;
                t++;
                write_record();
            }
        } while (t<3000);
        InitStart();
        Halt(50);
    }
    /* Execution should not come here during normal operation */
    return ( EXIT_FAILURE );
}
