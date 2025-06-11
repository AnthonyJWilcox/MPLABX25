/* 
 * File:   globals.c
 * Author: Tony
 *
 * Created on 14 April 2022, 15:55
 */
#include "definitions.h"

volatile uint8_t tick = false, flash = false;
volatile uint16_t flash_rate = 100;
uint16_t sensor_reference[6], sensor_current[6];

// FB = Feedback, FF = Feedforward, ST = Steering
#define FB

#ifdef FBSTFF
    const float KPFWD = .5;	// proportional constant for forward controller
    const float KDFWD = 0.001;	// Derivative constant for forward controller
    const float KPROT = .5;	// proportional constant for rotational controller
    const float KDROT = 0.001;	// Derivative constant for rotational controller
    const float KPSTEER = 1.5; // proportional constant for tracking controller
    const float KDSTEER = .003; // Derivative constant for tracking controller
    const float MAXSTEER = 100; // max steering correction
    const float BIAS = 15;
    const float SPEED_FF = 0.031;
    const float ACC_FF = 0.036;
#endif
    
#ifdef FBST
    const float KPFWD = 0.5;	// proportional constant for forward controller
    const float KDFWD = 0.001;	// Derivative constant for forward controller
    const float KPROT = 0.5;	// proportional constant for rotational controller
    const float KDROT = 0.001;	// Derivative constant for rotational controller
    const float KPSTEER = 5; // proportional constant for tracking controller
    const float KDSTEER = .05; // Derivative constant for tracking controller
    const float MAXSTEER = 1000; // max steering correction
    const float BIAS = 15;
    const float SPEED_FF = 0;
    const float ACC_FF = 0;    
#endif
#ifdef FB
    const float KPFWD = 750;	// proportional constant for forward controller
    const float KDFWD = 2;	// Derivative constant for forward controller
    const float KPROT = 750;	// proportional constant for rotational controller
    const float KDROT = 2;	// Derivative constant for rotational controller
    const float KPSTEER = 0; // proportional constant for tracking controller
    const float KDSTEER = 0; // Derivative constant for tracking controller
    const float MAXSTEER = 100; // max steering correction
    const float BIAS = 7;  // %DUTY
    const float SPEED_FF = 0;
    const float ACC_FF = 0;
#endif
#ifdef FBFF
    const float KPFWD = 100;	// proportional constant for forward controller
    const float KDFWD = 0.2;	// Derivative constant for forward controller
    const float KPROT = 350;	// proportional constant for rotational controller
    const float KDROT = 2;	// Derivative constant for rotational controller
    const float KPSTEER = 0; // proportional constant for tracking controller
    const float KDSTEER = 0; // Derivative constant for tracking controller
    const float MAXSTEER = 100; // max steering correction
    const float BIAS = 5;  // %DUTY
    const float SPEED_FF = 80;
    const float ACC_FF = 110;
#endif

#ifdef FF
    
    const float KPFWD = 0;	// proportional constant for forward controller
    const float KDFWD = 0;	// Derivative constant for forward controller
    const float KPROT = 0;	// proportional constant for rotational controller
    const float KDROT = 0;	// Derivative constant for rotational controller
    const float KPSTEER = 0; // proportional constant for tracking controller
    const float KDSTEER = 0; // Derivative constant for tracking controller
    const float MAXSTEER = 100; // max steering correction
    const float BIAS = 5;    // percentage duty - converted in feedforward())
    const float SPEED_FF = 80;//210; // 
    const float ACC_FF = 110;//140; // 
    ;    
#endif
    
/* maze and mouse constants
 * encoder res * quadrature * gearing = pulses per rev
 * PPR = = pulses/rev = 4096*4*4 = 65536 
 * MMPR = mm/rev = wheel diameter * pi = 29.2*pi = 91.7
 * PPMM = pulses/mm = 65536/91.7 = 714
 * CELL = 180mm
 * PPCELL = 180 * PPMM = 128594
 * 
 * Wheel track = 72mm outside, 58mm inside
 * So assume 65mm centre ==> DEG90 = pi*D/4 = 51mm = 36414
 */    
 
const float PulsesPerMM = 714;   
const float DELTA_T = 0.001 ;  // 1ms sample time
const float NDELTA_T = 1000 ; //inverse of sample time

// maze/mouse mm  - mouse backed up to wall gives 44mm from cell centre
const float CELL = 180;
const float START_OFFSET = 44;


struct {
	float  en1,en0;
	float  correction;
    float offset;
    float measured_position;
    int8_t direction;
    float pd,ff;
} fwd,rot;

struct {
    float target_speed, max_speed, end_speed;
    float current_speed,calculated_dec,set_acc;
    float desired_position;
    float  d2go;
    int8_t done;
} prf;
    
struct {
    float  en1,en0;
	float  correction;
} steering;

struct {
   uint8_t left;
   uint8_t right;
   uint8_t front;
   uint8_t ahead;
} wall;

// Controller variables
struct {
	int32_t pulse_count;
    int16_t duty;
} left,right;

/****************************************************************************/
