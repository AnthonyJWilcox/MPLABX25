/******************************************************************************/
/* Translation Profiler                                            */
/* Created on 24th April 2022   modified 27/4/2025                                              */
/******************************************************************************/
#include "definitions.h"
#include "global.h"
#include "translationProfiler.h"
#include "controller.h"
/******************************************************************************/
// The forward or translation profiler needs to be able to maintain a
// continuous speed at the end of an acc/dec profile i.e. an end speed,
// so that smooth turns can be accommodated.
// A smooth turn is a constant forward speed + a rotation profile
// The FRcontroller is reset only in a translational move.
/******************************************************************************/
void InitMove (float distance, int8_t dir, float acc,
                     float maxspeed, float endspeed)
{
// set move parameters
	prof.current_speed = prof.end_speed;
	prof.d2go = distance;		//
	prof.max_speed = maxspeed;			// pulses/dt
	prof.target_speed = maxspeed;	// All speeds pulses/dt
	prof.end_speed = endspeed ;			//
	prof.set_acc = acc;                  //
	prof.done = false;                   // enable move
    prof.direction = dir;
    // Below are controller variables
    fwd.en0 = 0;
    fwd.en1 = 0;
    fwd.en2 = 0;
}
/*************************************************`*****************************/
void Profiler (void)
{
	static int8_t state = 0;
	enum {ACC,DEC};
	if (prof.d2go > 0) {
		// calculate required deceleration to endpoint
		prof.required_dec = (prof.current_speed * prof.current_speed -
		prof.end_speed*prof.end_speed)/(2*prof.d2go);
		// start in state ACC
		switch (state) {
			case ACC: 			
				if (prof.required_dec > prof.set_acc) {
                        prof.target_speed = prof.end_speed; //target=endpoint
                        state = DEC;
				} else {
					if (prof.current_speed < prof.target_speed){
						prof.current_speed += prof.set_acc;
					}
				}
			break;			
			case DEC:
 				if (prof.required_dec < prof.set_acc) {
					prof.target_speed = prof.max_speed; // target=endpoint
					state = ACC;
				} else {
                    if (prof.current_speed > prof.target_speed) {
                        prof.current_speed -= prof.required_dec;
                    }
				}
			break;
		}
                //new speed now known
        if (prof.d2go > prof.current_speed){
            prof.d2go -= prof.current_speed;
            prof.desired_position += (prof.current_speed * prof.direction);
        } else {
            // reached endpoint so reset for next profile
            prof.d2go = 0;
            prof.current_speed = prof.end_speed; // for next profile call
            prof.done = true;
            state = ACC;
        }
	}		
}
/*****************************************************************************/