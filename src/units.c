/* Unit conversion functions
 * 07/05/25 AJW
 * real units to maze
 */
#include "definitions.h"
#include "global.h"

float m_to_pulses (float m)
{
    return (m*PulsesPerMM*1000);  // PPMM is pulses per mm   
}
float pulses_to_m (float pulses)
{
    return (pulses/(PulsesPerMM *1000));
}

float mps_to_ppdt (float mps)
{
    return (mps * PulsesPerMM *1000 * DELTA_T);
}

float mps2_to_ppdt2 (float mps2 )
{
    return (mps2 * PulsesPerMM * 1000 * DELTA_T * DELTA_T);
}

