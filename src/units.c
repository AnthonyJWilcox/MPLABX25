/* Unit conversion functions
 * 07/05/25 AJW
 * real units to maze
 */
#include "definitions.h"
#include "global.h"

int32_t pulses_to_mm (int32_t pulses)
{
    return (pulses/PulsesPerMM);  // PPMM is pulses per mm   
}
