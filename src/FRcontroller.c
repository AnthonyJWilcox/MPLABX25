/******************************************************************************/
/* Forward rotational Controller for PIC32MICE 13/08/22                       */
/******************************************************************************/

#include "definitions.h"
#include "FRcontroller.h"
#include "global.h"
#include "sensor.h"

// FWD/ROT controller only - no tracking correction
// desired positions set by profiler, which initialises the structures fwd, rot

static int16_t range_limit (int16_t duty, int16_t limit);

// *****************************************************************************
void InitController (void)
{
    //initialise global variables for controller and profiler
    fwd.en2 = fwd.en1 = fwd.en0 = 0;
    rot.en2 = rot.en1 = rot.en0 = 0;
}

void FRcontroller ()
{
    left.pulse_count = POS2CNT;
    right.pulse_count = POS1CNT;
   // update past offsets where n = sample number
	fwd.en2 = fwd.en1;			// offset n-2 = offset n-1
	fwd.en1 = fwd.en0;			// offset n-1 = offset n
	rot.en2 = rot.en1;			// offset n-2 = offset n-1
	rot.en1 = rot.en0;			// offset n-1 = offset n
	// calculate mouse position
	fwd.current_position = (right.pulse_count + left.pulse_count)/2;
	rot.current_position = (right.pulse_count - left.pulse_count)/2;
    //set  mode = FWD,REV,CW,ACW
    switch (prf.direction) {
        case 0: // forward
            fwd.en0 = prf.desired_position - fwd.current_position;
            rot.en0 = 0 - rot.current_position;
            break;
        case 1:  //reverse
            fwd.en0 = -prf.desired_position - fwd.current_position;
            rot.en0 = 0 - rot.current_position;
            break;           
        case 2:  // clockwise
            fwd.en0 = 0 - fwd.current_position;
            rot.en0 = prf.desired_position - rot.current_position;
            break;
        case 3:  //anticlockwise
            fwd.en0 = 0 - fwd.current_position;
            rot.en0 = -prf.desired_position - rot.current_position;
            break;
        default:
            break;
    }
	// calculate forward and rotational correction components
	fwd.correction = ((fwd.en0 - fwd.en1)* KPFWD +
               (fwd.en0 - 2*fwd.en1 + fwd.en2) * KDFWD);
	rot.correction = ((rot.en0 - rot.en1)* KPROT +
               (rot.en0 - 2*rot.en1 + rot.en2) * KDROT); 
	// calculate the new duty - this is a signed value
    // the discrete form requires the error to be added to the previous duty
	left.duty = left.duty + ((uint16_t) (fwd.correction - rot.correction ));
	right.duty = right.duty + ((uint16_t) (fwd.correction + rot.correction));
    left.duty = range_limit(left.duty, MAXDUTY);
    right.duty = range_limit(right.duty, MAXDUTY);
    set_PWM_duty_left(left.duty);
    set_PWM_duty_right(right.duty);
}
/******************************************************************************/
static int16_t range_limit (int16_t value, int16_t limit)
{
    if (value > limit) {
        value = limit;
    } else {
        if ((value < 0) && (value <-limit)){
            value = -limit;
        }
    }
    return value;
}
/******************************************************************************/
