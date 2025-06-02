/******************************************************************************/
/* Forward Rotational Controller for PIC32MICE 13/08/22                      */
/******************************************************************************/
// updated for YAMX2 25/08/22

#define MAXDUTY 2399
#define MAXNOMINALDUTY 1500  // to prevent overvoltage on the motors
#define MINDUTY 0

void FRcontroller (uint8_t dir);
void disable_motors (void);
void enable_pwm_right (void);
void set_PWM_duty_right (int16_t duty);
void enable_pwm_left (void);
void set_PWM_duty_left (int16_t duty);
