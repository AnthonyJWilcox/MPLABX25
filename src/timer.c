// *****************************************************************************
// Timer4 is the tick timer which flashes the LEDs  
// if the variable flash >is greater than zero.
// Timer2 drives the Output Compare modules to generate PWM
#include "definitions.h"
#include "global.h"
#include "timer.h"
// *****************************************************************************
void initialise_timers (void)
{
    TMR4_CallbackRegister(TIMER4_InterruptSvcRoutine, (uintptr_t) NULL);
    TMR4_Start();
    TMR2_Start();
}
// *****************************************************************************    


