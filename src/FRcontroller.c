/******************************************************************************/
/* Forward rotational Controller for PIC32MICE 13/08/22                       */
/******************************************************************************/

#include "definitions.h"
#include "FRcontroller.h"
#include "global.h"
#include "sensor.h"
#include "debug.h"

// FWD/ROT controller only - no tracking correction
// desired positions set by profiler, which initialises the structures fwd, rot

static int16_t range_limit (int16_t duty, int16_t limit);
int16_t steering_error (void);

/*****************************************************************************/
void InitController (void)
{
    //initialise global variables for controller and profiler
    fwd.en2 = fwd.en1 = fwd.en0 = 0;
    rot.en2 = rot.en1 = rot.en0 = 0;
    steering.en2 = steering.en1 = steering.en0 = 0;
}
/*****************************************************************************/
void FRcontroller ()
{
    left.pulse_count = POS2CNT;
    right.pulse_count = POS1CNT;
   // update past offsets where n = sample number
	fwd.en2 = fwd.en1;			// offset n-2 = offset n-1
	fwd.en1 = fwd.en0;			// offset n-1 = offset n
	rot.en2 = rot.en1;			// offset n-2 = offset n-1
	rot.en1 = rot.en0;			// offset n-1 = offset n
    steering.en2 = steering.en1;
    steering.en1 = steering.en0;
    steering.en0 = steering_error(); // error = left60-right60
    //printf("\r\n%f",steering.en0);
    steering.correction = (steering.en0 - steering.en1) * KPSTEER +
        (steering.en0 - 2*steering.en1 + steering.en2) * KDSTEER / DELTA_T; 
    //printf("\r\n%f",steering.correction);
    steering.correction = range_limit (steering.correction, MAXSTEER);
    //printf("\r\n%d",(signed int)steering.correction);
	// calculate mouse position
	fwd.current_position = (right.pulse_count + left.pulse_count)/2;
	rot.current_position = (right.pulse_count - left.pulse_count)/2;
    //set  mode = FWD,REV,CW,ACW
    //
    // Steering correction only valid for case 0.
    switch (prf.direction) {
        case 0: // forward
            fwd.en0 = prf.desired_position - fwd.current_position;
            rot.en0 = 0 - rot.current_position - steering.correction;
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
    // remember to use delta_e / delta_t for derivative
    // here I use a three point derivative rather than two point
    // i.e. en0 - 2en-1 + en-2   rather than en0 - en-1
	fwd.correction = ((fwd.en0 - fwd.en1)* KPFWD +
               (fwd.en0 - 2*fwd.en1 + fwd.en2) * KDFWD / DELTA_T) + kff(.001);
	rot.correction = ((rot.en0 - rot.en1)* KPROT +
               (rot.en0 - 2*rot.en1 + rot.en2) * KDROT / DELTA_T); 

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
int16_t steering_error (void)
{
int16_t error = 0;
int16_t right_error, left_error;

read_all_sensors();
walls();
left_error = (sensor_reference[L60] - sensor_current[L60]);
right_error = (sensor_reference[R60] - sensor_current[R60]);

    if (wall.left && wall.right) {
        error = left_error - right_error;
    } else {
        if (wall.left) {
            error = 2* left_error;
        } else {
            if (wall.right) {
                error = -2 * right_error;
            }
        }
    }
	return error;
}
/******************************************************************************/
float kff (float k)
{
    //(y=mx+c => y= 1.6x - 110);
    // which is bias 110, gradient 1.6
    // ignore bias for now
    return (prf.desired_position * k);
    //return (0);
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
