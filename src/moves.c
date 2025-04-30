/******************************************************************************/
/* Move functions        modified 27/4/25                                                     */
/******************************************************************************/

#include "global.h"
#include "controller.h"
#include "profiler.h"
#include "init.h"

/*****************************************************************************
Halt() turns motors off, both RED and GREEN leds ON, waits 1 second,turns
off the motors and interrupts, turns OFF the GREEN LED and enters an infinite
loop. LEDs are initialised in case this has not been done previously.
*****************************************************************************/

uint8_t move_forward (float count, int8_t dir, float acc,
                         float maxspd, float endspd )
{
static uint8_t state=0;
        switch (state) {
                case 0: // reset profiler and controller variables
                        initialise_variables();
                        // initialise profile
                        set_forward_profile(count,dir,acc,maxspd,endspd);
                        state = 1;              // ....
                        break;                  // ....
                case 1: /* Call profiler and controller every dt */
                        forward_profiler();
                        controller();
                        if (fwd.done) {
                            state = 0;
                        }
                        break;
        }
        return (fwd.done);
}

/******************************************************************************/
