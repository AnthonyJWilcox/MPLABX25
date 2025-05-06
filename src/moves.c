/******************************************************************************/
/* Move functions        modified 27/4/25                                     */
/******************************************************************************/
#include "global.h"
#include "FRcontroller.h"
#include "init.h"
#include "profiler.h"
/*****************************************************************************/
void Move (float distance, int8_t dir, float acc,
                         float maxspd, float endspd )
{
static uint8_t state=0;
        switch (state) {
                case 0: // reset profiler and controller variables
                        InitController();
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
