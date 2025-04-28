/******************************************************************************/
/* Move functions        modified 27/4/25                                                     */
/******************************************************************************/

#include "global.h"
#include "controller.h"
#include "profiler.h"

/*****************************************************************************
Halt() turns motors off, both RED and GREEN leds ON, waits 1 second,turns
off the motors and interrupts, turns OFF the GREEN LED and enters an infinite
loop. LEDs are initialised in case this has not been done previously.
*****************************************************************************/

/* Call profiler and controller every dt */
uint16_t execute_move (void)
{
    forward_profiler();
    controller();
    return (fwd.done);
}

/******************************************************************************/

uint8_t move_forward (float count, int8_t dir, float acc,
                         float maxspd, float endspd )
{
static uint8_t state=0;
        switch (state) {
                case 0: init_forward_profile(count,dir,acc,maxspd,endspd);
                        init_controller();
                        state = 1;              // ....
                        break;                  // ....
                case 1: execute_move();         // do move again
                        if (fwd.done) {
                            state = 0;
                        }
                        break;
        }
        return (fwd.done);
}

/******************************************************************************/
