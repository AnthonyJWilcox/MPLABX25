/******************************************************************************/
/* Move functions        modified 27/4/25                                     */
/******************************************************************************/
#include "global.h"
#include "FRcontroller.h"
#include "init.h"
#include "profiler.h"
#include "units.h"
/*****************************************************************************/
void Move (float distance, int8_t dir, float acc,
                         float maxspd, float endspd )
{
static uint8_t state=0;
    switch (state) {
        case 0: // reset profiler and controller variables
            //InitController();                
            // initialise the move
            // passed parameters are real units - mm, mm/s etc so ..
            // convert to mouse units
            prf.current_speed = prf.end_speed;
            prf.d2go = mm_to_pulses(distance);		
            prf.max_speed = mmps_to_ppdt(maxspd);			
            prf.target_speed = prf.max_speed;	
            prf.end_speed = mmps_to_ppdt(endspd) ;			
            prf.set_acc = mmps2_to_ppdt2(acc);                  
            prf.done = false;                   // enable move
            prf.direction = dir;
            state = 1;              // ....
            break;                  // ....
                case 1: /* Call profiler every dt */
                        Profiler();
                        FRcontroller();
                        if (prf.done)
                            state = 0; // profile complete so reset state
                        break;
        }
}
/******************************************************************************/
