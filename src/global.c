/* 
 * File:   globals.c
 * Author: Tony
 *
 * Created on 14 April 2022, 15:55
 */
#include "definitions.h"

volatile uint8_t tick = false, flash = false;
volatile uint16_t flash_rate = 0;

uint16_t sensor_reference[6], sensor_current[6], ahead[2];

/* maze and mouse constants
 * encoder res * quadrature * gearing = pulses per rev
 * PPR = = pulses/rev = 4096*4*4 = 65536 
 * MMPR = mm/rev = wheel diameter * pi = 29.2*pi = 91.7
 * PPMM = pulses/mm = 65536/91.7 = 714
 * CELL = 180mm
 * PPCELL = 180 * PPMM = 128594
*/
const uint32_t PulsesPerCell = 128594;
const uint16_t PulsesPerMM = 714; 
const uint16_t DEG90 = 37000; // approx
  
// mouse backed up to wall gives 44mm from cell centre
// at 714 pulses/mm ==> 31416
const uint16_t MOUSE_OFFSET = 31416; 
 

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
} prof, rpf;
    

struct {
    float  en2,en1,en0;
	float  correction;
} track;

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
