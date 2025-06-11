/******************************************************************************/
/* Translation Profiler                                                       */
/* Created on 24th April 2022   modified 27/4/2025                            */
/******************************************************************************/
#include "definitions.h"
#include "global.h"
#include "profiler.h"
#include "FRcontroller.h"
/******************************************************************************/
// The forward or translation profiler needs to be able to maintain a
// continuous speed at the end of an acc/dec profile i.e. an end speed,
// so that smooth turns can be accommodated.
// A smooth turn is a constant forward speed + a rotation profile
// The FRcontroller is reset only in a translational move.
/******************************************************************************/
void InitProfiler(float d2go, float acc, float maxspd, float endspd)
{
    // DELTA_T since speeds are in mm/s  not mm/dt
    prf.d2go = d2go;		
    prf.max_speed = maxspd*DELTA_T;			
    prf.target_speed = maxspd * DELTA_T;	
    prf.end_speed = endspd * DELTA_T ;			
    prf.set_acc = acc * DELTA_T * DELTA_T;                  
    prf.done = false;
    prf.current_speed = prf.end_speed;
}
/*************************************************`****************************/
void Profiler (void)
{
	static int8_t state = 0;
	enum {ACC,DEC};
	if (prf.d2go > 0) {
		// calculate required deceleration to endpoint
		prf.calculated_dec = (prf.current_speed * prf.current_speed -
		prf.end_speed*prf.end_speed)/(2*prf.d2go);
		// start in state ACC

		switch (state) {
			case ACC: 			
				if (prf.calculated_dec > prf.set_acc) {
                        prf.target_speed = prf.end_speed; //target=endspeed
                        state = DEC;
				} else {
					if (prf.current_speed < prf.target_speed){
						prf.current_speed += prf.set_acc;
					}
				}
			break;			
			case DEC:
 				if (prf.calculated_dec < prf.set_acc) {
					prf.target_speed = prf.max_speed; // target=maxspeed
					state = ACC;
				} else {
                    if (prf.current_speed > prf.target_speed) {
                        prf.current_speed -= prf.calculated_dec;
                    }
                    
				}
			break;
		}
        //new speed now known
        if (prf.d2go > prf.current_speed){
            prf.d2go -= prf.current_speed;
            prf.desired_position += prf.current_speed;
        } else {
            // reached endpoint so reset for next profile
            prf.d2go = 0;
            prf.current_speed = prf.end_speed; // for next profile call
            prf.done = true;
            //  state = ACC;
        }
	}		
}
/*****************************************************************************/