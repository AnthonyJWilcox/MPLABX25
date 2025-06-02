// *****************************************************************************
// Timer4 is the 1ms tick timer, and also flashes the LEDs at 2.5Hz 
// if the variable 'flash' = true.
#include "definitions.h"
#include "global.h"
#include "isr.h"

void init_timers (void)
{
    TMR4_CallbackRegister(TIMER4_InterruptSvcRoutine, (uintptr_t) NULL);
    TMR4_Start();
    flash = true;
}
    
void TIMER4_InterruptSvcRoutine(uint32_t status, uintptr_t context)
{
static uint8_t i = 0;
    tick = true;
    if (flash) {
        if (i++ >flash_rate) {
            LED_RIGHT_Toggle();
            LED_LEFT_Toggle();
            i=0;
        }
    }
}

// *****************************************************************************
