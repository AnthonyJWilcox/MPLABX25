/******************************************************************************/
/* Forward Rotational Controller for PIC32MICE 13/08/22                      */
/******************************************************************************/
// updated for YAMX2 25/08/22

#define MAXDUTY 599
#define MINDUTY 0

#define BIASL 0       // This value is determined for EACH motor as
#define BIASR 0       // an appropriate value to overcome stiction


#define KPFWD 0.3	// proportional constant for forward controller
#define KDFWD 0.3	// Derivative constant for forward controller
#define KPROT 0.3	// proportional constant for rotational controller
#define KDROT 0.3	// Derivative constant for rotational controller

void controller (void);
void disable_motors (void);
void enable_pwm_right (void);
void set_PWM_duty_right (int16_t duty);
void enable_pwm_left (void);
void set_PWM_duty_left (int16_t duty);
