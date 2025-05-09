/* 
 * File:   globals.c
 * Author: Tony
 *
 * Created on 14 April 2022, 15:55
 */
#include "definitions.h"

volatile uint8_t tick = false, flash = false;
volatile uint16_t flash_rate = 500;

uint16_t sensor_reference[6], sensor_current[6], ahead[2];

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
const float KPFWD = 1;	// proportional constant for forward controller
const float KDFWD = 0.001;	// Derivative constant for forward controller
const float KPROT = 1;	// proportional constant for rotational controller
const float KDROT = 0.001;	// Derivative constant for rotational controller
const float KPSTEER = 10; // proportional constant for tracking controller
const float KDSTEER = .01; // Derivative constant for tracking controller
const float MAXSTEER = 100; // max steering correction

const int32_t PulsesPerCell = 128594;
const int16_t PulsesPerMM = 714; 
const int32_t DEG90 = 36414; // approx!! define after test.
  
// mouse backed up to wall gives 44mm from cell centre
// at 714 pulses/mm ==> 31416
const int32_t MOUSE_OFFSET = 31416;
const float DELTA_T = 0.001 ;  // 1ms delta_t

// maze/mouse  SI units
const uint16_t CELL = 0.180;
const uint16_t START_OFFSET = 0.044;


struct {
	float  en2,en1,en0;
	float  correction;
    float offset;
    float current_position;
} fwd,rot;

struct {
    float target_speed, max_speed, end_speed;
    float current_speed,required_dec,set_acc;
    float desired_position;
    float  d2go;
    int8_t direction, done;
} prf;
    
struct {
    float  en2,en1,en0;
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
	uint32_t pulse_count;
    int16_t duty;
} left,right;

/****************************************************************************/
