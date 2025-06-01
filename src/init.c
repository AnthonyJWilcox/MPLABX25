// Initialise peripherals : MHC functions will already have done the hard work     
// AJW 28/04/2022

#include "timer.h"
#include "global.h"
#include "motor.h"
#include "sensor.h"
#include "gyro.h"
#include "init.h"
// *****************************************************************************
void InitPrphls (void)
{
    float battery;
    battery = read_VBATT();  // read battery and halt if low voltage
    printf("MENG is live .... Battery = %.2f volts\r\n",battery);
    flash_rate = 0; // show heart-beat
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
    InitController(FWD);
    InitProfiler(0,0,0,0);
    flash=false;
    POS1CNT = POS2CNT = 0;    // zero position counters
    NSLEEP_Set();
    prf.current_speed = 0; // must be initialised to 0 from reset
}
// *****************************************************************************