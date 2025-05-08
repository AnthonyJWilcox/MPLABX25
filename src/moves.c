/******************************************************************************/
/* Move functions        modified 27/4/25                                     */
/******************************************************************************/
#include "global.h"
#include "FRcontroller.h"
#include "init.h"
#include "profiler.h"
// *****************************************************************************
void InitMove (float distance, int8_t dir, float acc,
                     float maxspeed, float endspeed)
{
// set move parameters
	prf.current_speed = prf.end_speed;
	prf.d2go = distance;		//
	prf.max_speed = maxspeed;			// pulses/dt
	prf.target_speed = maxspeed;	// All speeds pulses/dt
	prf.end_speed = endspeed ;			//
	prf.set_acc = acc;                  //
	prf.done = false;                   // enable move
    prf.direction = dir;
}
/*****************************************************************************/
void Move (float distance, int8_t dir, float acc,
                         float maxspd, float endspd )
{
static uint8_t state=0;
        switch (state) {
                case 0: // reset profiler and controller variables
                        //InitController();
                        InitProfiler();                       
                        // initialise the move
                        InitMove(distance,dir,acc,maxspd,endspd);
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
