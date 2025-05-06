/******************************************************************************/
/* Rotational Profiler                                            */
/* Created 24th April 2022   modified  2nd May 2025                                                 */
/******************************************************************************/
#include "definitions.h"
#include "global.h"
#include "rotationProfiler.h"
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
	rpf.current_speed = 0;
	rpf.d2go = distance;			//
	rpf.max_speed = maxspeed;		// pulses/dt
	rpf.target_speed = maxspeed;	// All speeds pulses/dt
	rpf.end_speed = 0 ;
	rpf.set_acc = acc;
	rpf.done = false;			// enable move
    rpf.direction = dir;
    rot.en0 = 0;
    rot.en1 = 0;
    rot.en2 = 0;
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
    if (rpf.d2go > 0) {
        // mouse is turning so do profile with tracking off
        rpf.required_dec = (rpf.current_speed * rpf.current_speed -
                rpf.end_speed*rpf.end_speed)/(2*rpf.d2go);
        if (rpf.required_dec>rpf.set_acc) {
                rpf.target_speed = rpf.end_speed; // target = endpoint
        }
        if (rpf.current_speed < rpf.target_speed){
                rpf.current_speed += rpf.set_acc;	// acceleration state
        } else {
                if (rpf.current_speed > rpf.target_speed) {
                    rpf.current_speed -= rpf.required_dec; // deceleration state
                }
        }
        //new speed now known
        rpf.d2go -= rpf.current_speed;
        if (rpf.d2go < 0) {  
            rpf.d2go = 0;
            rpf.done = true;
        }

    } else {
        // mouse is on a straight - rpf profile only used for tracking walls
        // We do not add rpfation correction while turning
        rpf.current_speed = 0;
        rpf.d2go = 0; // reset distance to exactly zero

    }
    rpf.desired_position += (rpf.current_speed * rpf.direction) 
            + tracking_offset();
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
   