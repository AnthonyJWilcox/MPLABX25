// Initialise peripherals : MHC functions will already have done the hard work     
// AJW 28/04/2022

#include "timer.h"
#include "global.h"
#include "motor.h"
#include "sensor.h"
#include "gyro.h"
// *****************************************************************************
void InitController (void)
{
    //initialise global variables for controller and profiler
    fwd.en2 = fwd.en1 = fwd.en0 = 0;
    rot.en2 = rot.en1 = rot.en0 = 0;
    rot.correction = 0;
    fwd.correction = 0;
    fwd.current_position = 0;
    rot.current_position = 0;
}

void InitProfilers (void)
{

    tpf.d2go = 0;
    tpf.target_speed = tpf.max_speed = tpf.end_speed = 0;
    tpf.current_speed = tpf.required_dec = tpf.set_acc = 0;
    tpf.desired_position = 0;
    tpf.direction = 0;
    tpf.done = false;
    tpf.offset = 0;
    rpf.target_speed = rpf.max_speed = rpf.end_speed = 0;
    rpf.current_speed = rpf.required_dec = rpf.set_acc = 0;
    rpf.desired_position = 0;
    rpf.direction = 0;
    rpf.done = false;
    rpf.offset = 0;
}

// *****************************************************************************
void InitPrphls (void)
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
void InitAll(void)
{
    InitPrphls();
    InitController();
    InitProfilers();
    flash=true;
    POS1CNT = POS2CNT = 0;    // zero position counters
    NSLEEP_Set();
}
// *****************************************************************************