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
void InitTranslate (float distance, int8_t dir, float acc,
                     float maxspeed, float endspeed)
{
// set move parameters
	tpf.current_speed = tpf.end_speed;
	tpf.d2go = distance;		//
	tpf.max_speed = maxspeed;			// pulses/dt
	tpf.target_speed = maxspeed;	// All speeds pulses/dt
	tpf.end_speed = endspeed ;			//
	tpf.set_acc = acc;                  //
	tpf.done = false;                   // enable move
    tpf.direction = dir;
    // Below are controller variables
    fwd.en0 = 0;
    fwd.en1 = 0;
    fwd.en2 = 0;
    fwd.correction = 0;

}
/*************************************************`*****************************/
void TranslationProfiler (void)
{
	static int8_t state = 0;
	enum {ACC,DEC};
	if (tpf.d2go > 0) {
		// calculate required deceleration to endpoint
		tpf.required_dec = (tpf.current_speed * tpf.current_speed -
		tpf.end_speed*tpf.end_speed)/(2*tpf.d2go);
		// start in state ACC
		switch (state) {
			case ACC: 			
				if (tpf.required_dec > tpf.set_acc) {
                        tpf.target_speed = tpf.end_speed; //target=endpoint
                        state = DEC;
				} else {
					if (tpf.current_speed < tpf.target_speed){
						tpf.current_speed += tpf.set_acc;
					}
				}
			break;			
			case DEC:
 				if (tpf.required_dec < tpf.set_acc) {
					tpf.target_speed = tpf.max_speed; // target=endpoint
					state = ACC;
				} else {
                    if (tpf.current_speed > tpf.target_speed) {
                        tpf.current_speed -= tpf.required_dec;
                    }
				}
			break;
		}
                //new speed now known
        if (tpf.d2go > tpf.current_speed){
            tpf.d2go -= tpf.current_speed;
            tpf.desired_position += (tpf.current_speed * tpf.direction);
        } else {
            // reached endpoint so reset for next profile
            tpf.d2go = 0;
            tpf.current_speed = tpf.end_speed; // for next profile call
            tpf.done = true;
            state = ACC;
        }
	}		
}
/*****************************************************************************/