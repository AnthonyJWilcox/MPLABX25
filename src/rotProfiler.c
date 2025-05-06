/******************************************************************************/
/* Rotational Profiler                                            */
/* Created 24th April 2022   modified  2nd May 2025                                                 */
/******************************************************************************/
#include "definitions.h"
#include "global.h"
#include "rotProfiler.h"
#include "controller.h"
#include "sensor.h"
/******************************************************************************/
// The forward or translation profiler can maintain a
// continuous speed at the end of an acc/dec profile i.e. an end speed,
// so that smooth turns can be accommodated.
// A smooth turn is a constant forward speed + a rotation profile
// The mouse exits the rotation move with forward speed = entry speed.
// this is the only difference between the profilers.

void InitRotate (float distance, int8_t dir,
                     float acc, float maxspeed)
{

// set move parameters
	rot.current_speed = 0;
	rot.d2go = distance;			//
	rot.max_speed = maxspeed;		// pulses/dt
	rot.target_speed = maxspeed;	// All speeds pulses/dt
	rot.end_speed = 0 ;
	rot.set_acc = acc;
	rot.done = false;			// enable move
    rot.direction = dir;
    rot.en0 = 0;
    rot.en1 = 0;
    rot.en2 = 0;
    rot.offset = 0;
}
/******************************************************************************/
/*****************************************************************************/
/* The rotational profiler always starts and ends a profile at zero speed.  */
/* With no forward motion this is an in-place turn. With forward motion it  */
/* becomes a smooth turn.                                                   */
/* The rotation profiler is also where we can add/subtract the rotation     */
/* correction necessary to track the walls using sensor feedback.           */
/****************************************************************************/

void RotationProfiler(void)
{
    if (rot.d2go > 0) {
        // mouse is turning so do profile with tracking off
        rot.required_dec = (rot.current_speed * rot.current_speed -
                rot.end_speed*rot.end_speed)/(2*rot.d2go);
        if (rot.required_dec>rot.set_acc) {
                rot.target_speed = rot.end_speed; // target = endpoint
        }
        if (rot.current_speed < rot.target_speed){
                rot.current_speed += rot.set_acc;	// acceleration state
        } else {
                if (rot.current_speed > rot.target_speed) {
                    rot.current_speed -= rot.required_dec; // deceleration state
                }
        }
        //new speed now known
        rot.d2go -= rot.current_speed;
        if (rot.d2go < 0) {  
            rot.d2go = 0;
            rot.offset = 0;
            rot.done = true;
        }

    } else {
        // mouse is on a straight - rot profile only used for tracking walls
        // We do not add rotation correction while turning
        rot.current_speed = 0;
        rot.d2go = 0; // reset distance to exactly zero
        rot.offset = tracking_offset();
    }
    rot.desired_position += (rot.current_speed * rot.direction) 
            + rot.offset;
} 

/******************************************************************************/
float tracking_offset (void)
{
    float offset = 0;
    if (wall.left) {
        // current > reference needs CW rotate i.e. offset must be negative
        // so subtract current from reference
        if ((sensor_current[L60] > sensor_reference[L60]+DEADBAND) || 
                (sensor_current[L60] < sensor_reference[L60]-DEADBAND))
        {
            offset = (float)(sensor_reference[L60] - sensor_current[L60]);    
        }  
    } else {
        if (wall.right) {
        // current > reference needs ACW rotate i.e. offset must be positive
        // so subtract reference from current
            if ((sensor_current[R60] > sensor_reference[R60]+DEADBAND) || 
                    (sensor_current[R60] < sensor_reference[R60]-DEADBAND))
            {
                offset = (float)(sensor_current[R60] - sensor_reference[R60]);    
            } 
        }
    }
    offset = offset * KPTRACK;                  // apply controller gain   
    if (offset < -MAX_ROT) offset = -MAX_ROT;       // limit controller range
    if (offset > MAX_ROT) offset = MAX_ROT;         // limit controller range
    return offset;    
}
   