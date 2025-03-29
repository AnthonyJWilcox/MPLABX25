/* 
 * File:   timer.h
 * Author: Tony
 *
 * Created on 25 April 2022, 23:09
 */
// *****************************************************************************
#include "definitions.h"
// *****************************************************************************
void initialise_timers (void);
void TIMER4_InterruptSvcRoutine(uint32_t status, uintptr_t context);
// *****************************************************************************

