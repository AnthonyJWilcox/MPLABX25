/******************************************************************************/
/* Move functions        modified 27/4/25                                     */
/******************************************************************************/
#include "global.h"
#include "FRcontroller.h"
#include "init.h"
#include "profiler.h"
#include "units.h"
/*****************************************************************************/
void Move (float d2go, int8_t dir, float acc,
                         float maxspd, float endspd )
{
static uint8_t state=0;
    switch (state) {
        case 0: // initialise profiler and controller for next move
            InitProfiler(d2go,acc,maxspd,endspd);
            InitController(dir);                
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
