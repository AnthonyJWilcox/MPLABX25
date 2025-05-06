// Initialise peripherals : MHC functions will already have done the hard work     
// AJW 28/04/2022

#include "timer.h"
#include "global.h"
#include "motor.h"
#include "sensor.h"
#include "gyro.h"
#include "init.h"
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
// *****************************************************************************
void InitProfiler (void)
{

    prf.d2go = 0;
    prf.target_speed = prf.max_speed = prf.end_speed = 0;
    prf.current_speed = prf.required_dec = prf.set_acc = 0;
    prf.desired_position = 0;
    prf.direction = 0;
    prf.done = false;
}
// *****************************************************************************
void InitMove (float distance, int8_t dir, float acc,
                     float maxspeed, float endspeed)
{
// set move parameters
	prf.current_speed = prf.end_speed;
	prf.d2go = distance;		//
	prf.max_speed = maxspeed;			// pulses/dt
	prf.target_speed = maxspeed;	// All speeds pulses/dt
	prf.end_speed = endspeed ;			//
	prf.set_acc = acc;                  //
	prf.done = false;                   // enable move
    prf.direction = dir;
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
    InitProfiler();
    flash=true;
    POS1CNT = POS2CNT = 0;    // zero position counters
    NSLEEP_Set();
}
// *****************************************************************************