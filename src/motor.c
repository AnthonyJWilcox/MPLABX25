 // Motors.c
#include "definitions.h"
#include "global.h"
#include "motor.h"
// *****************************************************************************

/* Note: Care when mounting motors! It is easy to rotate one such that the
 * polarity is reversed. This can be corrected in the code below if motors
 * turn in the wrong direction!
 * */
// *****************************************************************************
void disable_motors (void)
{
    OCMP1_Disable ();
    OCMP2_Disable ();
    OCMP3_Disable ();
    OCMP4_Disable ();
}
// *****************************************************************************
void enable_PWM_right (void)
{
    OCMP3_Enable ();
    OCMP4_Enable ();   
}
// *****************************************************************************
// duty is in range -299 to +299
void set_PWM_duty_right (int16_t duty)
{
    // using fast decay mode: PWM on one, 0v on the other
    if (duty <= 0)    // duty negative i.e. reverse
    {
        duty = -duty;
        OCMP3_CompareSecondaryValueSet(duty);
        OCMP4_CompareSecondaryValueSet(0);  
    } 
    else 
    { 
        OCMP3_CompareSecondaryValueSet(0);
        OCMP4_CompareSecondaryValueSet(duty);          
    }
}
// *****************************************************************************
void enable_PWM_left (void)
{
    OCMP1_Enable ();
    OCMP2_Enable ();   
}
// *****************************************************************************
void set_PWM_duty_left (int16_t duty)
{
    // using fast decay mode: PWM on one, 0v on the other
    if (duty <= 0) 
    {
        duty = -duty; 
        OCMP1_CompareSecondaryValueSet(0);
        OCMP2_CompareSecondaryValueSet(duty); 
    } 
    else 
    {
        OCMP1_CompareSecondaryValueSet(duty);
        OCMP2_CompareSecondaryValueSet(0);         
    }
}
// *****************************************************************************
void Halt (uint8_t rate)
{
    NSLEEP_Clear(); // turn motor driver off
    flash=true;
    flash_rate = rate;
	while(true);
}
// *****************************************************************************