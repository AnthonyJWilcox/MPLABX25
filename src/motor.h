// motor.h
// duty is in range 0-100, direction is 'forward' or 'reverse'
// *****************************************************************************
void disable_motors (void);
void enable_PWM_right (void);
void set_PWM_duty_right (int16_t duty);
void enable_PWM_left (void);
void set_PWM_duty_left (int16_t duty);
void Halt (uint8_t);
// *****************************************************************************