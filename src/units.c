/* Unit conversion functions
 * 07/05/25 AJW
 * real units to maze
 */
#include "definitions.h"
#include "global.h"

float pulses_to_mm (uint32_t pulses)
{
    return (pulses/PulsesPerMM);  // PPMM is pulses per mm   
}
