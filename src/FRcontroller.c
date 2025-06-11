/******************************************************************************/
/* Forward rotational Controller for PIC32MICE 13/08/22                       */
/******************************************************************************/

#include "definitions.h"
#include "FRcontroller.h"
#include "global.h"
#include "sensor.h"
#include "debug.h"
#include"units.h"

// FWD/ROT controller only - no tracking correction
// desired positions set by profiler, which initialises the structures fwd, rot

static int16_t range_limit (int16_t duty, int16_t limit);
static float feedforward (float speed );
int16_t steering_error (void);

/*****************************************************************************/
void InitController (void)
{
    //initialise global variables for controller
    fwd.en1 = fwd.en0 = 0;
    rot.en1 = rot.en0 = 0;
    steering.en1 = steering.en0 = 0;
    fwd.ff = 0;
    fwd.pd = 0;
}
/*****************************************************************************/
void FRcontroller (uint8_t direction)
{
    float comp;
      // update past offsets where n = sample number
	fwd.en1 = fwd.en0;              // error n-1 = error n
	rot.en1 = rot.en0;              // error n-1 = error n
    steering.en1 = steering.en0;    // error n-1 = error n
	// calculate mouse position
    left.pulse_count = (POS2CNT);
    right.pulse_count = (POS1CNT);
    // combine left and right to give forward/rotation
	fwd.measured_position = pulses_to_mm((right.pulse_count + left.pulse_count)/2);
	rot.measured_position = pulses_to_mm((right.pulse_count - left.pulse_count)/2);
    // set  direction/mode = FWD,REV,CW,ACW
    switch (direction) {
        case FWD: // Steering correction only valid for case FWD
                  // calculate steering correction PD controller
            steering.en0 = steering_error(); // error = left60-right60
            steering.correction = steering.en0*KPSTEER +
              (steering.en0 - steering.en1)*KDSTEER*NDELTA_T; 
            steering.correction = range_limit (steering.correction, MAXSTEER);
            fwd.en0 = prf.desired_position - fwd.measured_position;
            rot.en0 = 0 - rot.measured_position;
            break;
        case REV:  //reverse
            fwd.en0 = -prf.desired_position - fwd.measured_position;
            rot.en0 = 0 - rot.measured_position;
            steering.correction = 0;  
            break;           
        case CW:  // clockwise
            fwd.en0 = 0 - fwd.measured_position;
            rot.en0 = prf.desired_position - rot.measured_position;
            steering.correction = 0;
            break;
        case ACW:  //anticlockwise
            fwd.en0 = 0 - fwd.measured_position;
            rot.en0 = -prf.desired_position - rot.measured_position;
            steering.correction = 0;
            break;
        default:
            break;
    }
	// calculate forward and rotational correction components
    // remember to use delta_e / delta_t for derivative
    fwd.pd = fwd.en0* KPFWD + 
               (fwd.en0 - fwd.en1) * KDFWD * NDELTA_T;
    fwd.ff = feedforward (prf.current_speed);
	fwd.correction = fwd.ff + fwd.pd;
	rot.correction = rot.en0* KPROT +
               (rot.en0 - rot.en1) * KDROT * NDELTA_T
                + steering.correction; 
 
	// calculate the new duty - this is a signed value
    // the discrete form requires the error to be added to the previous duty
	// battery compensation
    comp  = NOMINAL_LIPO_VOLTAGE / read_VBATT(); //battery voltage compensation    
    left.duty = (uint16_t) ((fwd.correction - rot.correction ) * comp);
	right.duty = (uint16_t) ((fwd.correction + rot.correction) * comp);
    left.duty = range_limit(left.duty, MAXNOMINALDUTY);
    right.duty = range_limit(right.duty, MAXNOMINALDUTY);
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
static float feedforward (float speed )
{
    static float oldspeed=0;
    float ff,acc,accff;
    ff= (speed*SPEED_FF);
    if (speed >0){
        ff += BIAS*PR2/100;   // convert from %age to PR2 value 
    } else {
        if (speed <0) {
            ff -= BIAS*PR2/100;  // convert from %age to PR2 value
        }
    }
    acc = (speed - oldspeed) * NDELTA_T;
    oldspeed = speed;
    accff = acc*ACC_FF;
    ff += accff;
    return ff;
}
/******************************************************************************/