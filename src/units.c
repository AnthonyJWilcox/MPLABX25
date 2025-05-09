/* Unit conversion functions
 * 07/05/25 AJW
 * real units to maze
 */
#include "definitions.h"
#include "global.h"

float mm_to_pulses (float mm)
{
    return (mm*PulsesPerMM);  // PPMM is pulses per mm   
}
float pulses_to_mm (float pulses)
{
    return (pulses/PulsesPerMM);
}

float mmps_to_ppdt (float mmps)
{
    return (mmps * PulsesPerMM * DELTA_T);
}

float mmps2_to_ppdt2 (float mmps2 )
{
    return (mmps2 * PulsesPerMM * DELTA_T * DELTA_T);
}

