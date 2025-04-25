/******************************************************************************/
/* Forward & Rotational Profilers                                             */
/* Created on 24th April 2022                                                 */
/******************************************************************************/
#include "definitions.h"
#include "global.h"
#include "moves.h"
#include "profiler.h"
#include "controller.h"
#include "sensor.h"
/******************************************************************************/
// The forward or translation profiler needs to be able to maintain a
// continuous speed at the end of an acc/dec profile i.e. an end speed,
// so that smooth turns can be accommodated.
// A smooth turn is a constant forward speed + a rotation profile
//
// The FRcontroller is reset only in a translational move.
/******************************************************************************/
static uint8_t extend_d2go (void);

void set_forward_profile (float distance, int8_t dir, float acc,
                     float maxspeed, float endspeed)
{

// set move parameters
	fwd.current_speed = fwd.end_speed;
	fwd.d2go = distance;		//
	fwd.max_speed = maxspeed;			// pulses/dt
	fwd.target_speed = fwd.max_speed;	// All speeds pulses/dt
	fwd.end_speed = endspeed ;			//
	fwd.set_acc = acc;                  //
	fwd.done = false;                   // enable move
    fwd.direction = dir;
    fwd.en0 = 0;
    fwd.en1 = 0;
    fwd.en2 = 0;
    fwd.correction = 0;
}

/******************************************************************************/
// The mouse exits the rotation move with forward speed = entry speed.
// this is the only difference between the profilers.

void set_rotational_profile (float distance, int8_t dir,
                     float acc, float maxspeed)
{

// set move parameters
	rot.current_speed = 0;
	rot.d2go = distance;			//
	rot.max_speed = maxspeed;		// pulses/dt
	rot.target_speed = rot.max_speed;	// All speeds pulses/dt
	rot.end_speed = 0 ;
	rot.set_acc = acc;
	rot.done = false;			// enable move
    rot.direction = dir;
    rot.en0 = 0;
    rot.en1 = 0;
    rot.en2 = 0;
    rot.correction = 0;
}
/******************************************************************************/
void forward_profiler (void)
{
	static int8_t state = 0;
	enum {ACC,DEC};
	
	// decide state based on odometry
	// do fsm if distance to go is positive	
	if (fwd.d2go > 0) {
		// calculate required deceleration to endpoint
		fwd.required_dec = (fwd.current_speed * fwd.current_speed -
		fwd.end_speed*fwd.end_speed)/(2*fwd.d2go);
		// start in state ACC
		switch (state) {
			case ACC: 			
				if (fwd.required_dec > fwd.set_acc) {
                    if (extend_d2go()) {
                        fwd.d2go += CELL;
                    } else {
                        fwd.target_speed = fwd.end_speed; //target=endpoint
                        state = DEC;
                    }
				} else {
					if (fwd.current_speed < fwd.target_speed){
						fwd.current_speed += fwd.set_acc;
					}
				}
			break;
			
			case DEC:
 				if (fwd.required_dec < fwd.set_acc) {
					fwd.target_speed = fwd.max_speed; // target=endpoint
					state = ACC;
				} else {
                    if (fwd.current_speed > fwd.target_speed) {
                        fwd.current_speed -= fwd.required_dec;
                    }
				}
			break;
		}
		fwd.d2go -= fwd.current_speed;
		if (fwd.d2go < 0) {
            fwd.d2go = 0;
			fwd.current_speed = fwd.end_speed;
			fwd.done = true;
            state = ACC;
		}
		fwd.desired_position += (fwd.current_speed * fwd.direction);		
	}		
}
/*****************************************************************************/
uint8_t extend_d2go (void)
{
    if (wall.left && (!wall.front)) {
        return true;
    } else {
        return false;
    }     
}
/*****************************************************************************/
/* The rotational profiler always starts and ends a profile at zero speed.  */
/* With no forward motion this is an in-place turn. With forward motion it  */
/* becomes a smooth turn.                                                   */
/* The rotation profiler is also where we can add/subtract the rotation     */
/* correction necessary to track the walls using sensor feedback.           */
/****************************************************************************/

void rotational_profiler(void)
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
        rot.d2go -= rot.current_speed;
        if (rot.d2go < 0) 
            rot.d2go = 0;

    } else {
        // mouse is on a straight - no rot profile, so tracking is on
        // We do not add rotation correction while turning
        rot.done = true;
        rot.current_speed = 0;
        rot.d2go = 0; // reset distance to exactly zero
        rot.offset = trackinoffset();
        //rot.desired_position -= rotational_correction() ; // tracking offset
    }
    rot.desired_position += (rot.current_speed * rot.direction) 
            + rot.offset;
} 

/******************************************************************************/
float trackinoffset (void)
{
    float offset = 0;
    if (wall.left) {
        // current > reference needs CW rotate i.e. offset must be negative
        // so subtract current from reference
        if ((sensor_current[L75] > sensor_reference[L75]+DEADBAND) || 
                (sensor_current[L75] < sensor_reference[L75]-DEADBAND))
        {
            offset = (float)(sensor_reference[L75] - sensor_current[L75]);    
        }  
    } else {
        if (wall.right) {
        // current > reference needs ACW rotate i.e. offset must be positive
        // so subtract reference from current
            if ((sensor_current[R75] > sensor_reference[R75]+DEADBAND) || 
                    (sensor_current[R75] < sensor_reference[R75]-DEADBAND))
            {
                offset = (float)(sensor_current[R75] - sensor_reference[R75]);    
            } 
        }
    }
    offset = offset * KPTRACK;                  // apply controller gain   
    if (offset < -MAX_ROT) offset = -MAX_ROT;       // limit controller range
    if (offset > MAX_ROT) offset = MAX_ROT;         // limit controller range
    return offset;    
}
    