// Initialise peripherals : MHC functions will already have done the hard work     
// AJW 28/04/2022

#include "timer.h"
#include "global.h"
#include "motor.h"
#include "sensor.h"
#include "gyro.h"
// *****************************************************************************
void initialise_variables (void)
{
    //initialise global variables for controller and profiler
    fwd.en2 = fwd.en1 = fwd.en0 = 0;
    fwd.correction = fwd.d2go = 0;
    fwd.target_speed = fwd.max_speed = fwd.end_speed = 0;
    fwd.current_speed = fwd.required_dec = fwd.set_acc = 0;
    fwd.current_position = fwd.desired_position = 0;
    fwd.direction = 0;
    fwd.done = false;
    
    rot.en2 = rot.en1 = rot.en0 = 0;
    rot.correction = rot.d2go = 0;
    rot.target_speed = rot.max_speed = rot.end_speed = 0;
    rot.current_speed = rot.required_dec = rot.set_acc = 0;
    rot.current_position = rot.desired_position = 0;
    rot.direction = 0;
    rot.done = false;
    
}



// *****************************************************************************
void initialise_peripherals (void)
{
    float battery;
    battery = read_VBATT();  // read battery and halt if low voltage
    printf("MENG is live .... Battery = %.2f volts\r\n",battery);
    flash_rate = 500; // show heart-beat
    initialise_timers();
    gyro_init();
    QEI1_Start();
    QEI2_Start();
    set_PWM_duty_right(0);
    set_PWM_duty_left(0);
    enable_PWM_right();
    enable_PWM_left();
}
// *****************************************************************************
