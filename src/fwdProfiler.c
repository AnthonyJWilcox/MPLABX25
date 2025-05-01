/******************************************************************************/
/* Forward Profiler                                            */
/* Created on 24th April 2022   modified 27/4/2025                                              */
/******************************************************************************/
#include "definitions.h"
#include "global.h"
#include "fwdProfiler.h"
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
/******************************************************************************/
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
    fwd.duty = 0;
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
                        fwd.d2go += PulsesPerCell;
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
//		fwd.d2go -= fwd.current_speed;
//		if (fwd.d2go < 0) {
 //           fwd.d2go = 0;
//			fwd.current_speed = fwd.end_speed;
//			fwd.done = true;
//            state = ACC;
//		}
        if (fwd.d2go > fwd.current_speed){
            fwd.d2go -= fwd.current_speed;
            fwd.desired_position += (fwd.current_speed * fwd.direction);
        } else {
            fwd.d2go = 0;
            fwd.current_speed = fwd.end_speed; // for next profile call
            fwd.done = true;
        }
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