/* 
 * File:   globals.h
 * Author: Tony
 *
 * Created on 14 April 2022, 15:55
 */
#include "definitions.h"

//#define DEBUG

#define LIPO_CELLS 2
#define MIN_LIPO_VOLTAGE 3.2

extern volatile uint8_t tick, flash;
extern volatile uint16_t flash_rate;
extern uint8_t direction;
extern uint16_t sensor_reference[6], sensor_current[6];
enum {L0,L60,L90,R90,R60,R0};
enum {LEFT,RIGHT};
enum dirn {FWD,REV,CW,ACW};

extern uint16_t recordsize, memptr, memptrlimit, recordnum;
extern const float PulsesPerCell;
extern const float PulsesPerMM;
extern const float MOUSE_OFFSET; 
extern const float DEG90;
extern const float DELTA_T;
extern const float NDELTA_T;

// maze/mouse real units
extern const float CELL;
extern const float START_OFFSET;

extern const float KPFWD;	// proportional constant for forward controller
extern const float KDFWD;	// Derivative constant for forward controller
extern const float KPROT;	// proportional constant for rotational controller
extern const float KDROT;	// Derivative constant for rotational controller
extern const float KPSTEER; // proportional constant for tracking controller
extern const float KDSTEER; // Derivative constant for tracking controller
extern const float MAXSTEER; // max steering correction
extern const float BIAS;
extern const float SPEED_FF;
extern const float ACC_FF;
//Controller variables
extern struct {
	float  en1,en0;
	float  correction;
    float measured_position;
    int8_t direction;
    float pd,ff;
} fwd,rot;

// Controller variables
extern struct {
	int32_t pulse_count;
	int16_t duty;
} left,right;

//Profiler
extern struct {
    float target_speed, max_speed, end_speed;
    float current_speed,required_dec,set_acc;
    float desired_position;
    float  d2go;
    int8_t done;
} prf;

// tracking controller (if required))
extern struct {
    float  en1,en0;
    float  correction;
} steering;

//Walls
extern struct {
   uint8_t left;
   uint8_t right;
   uint8_t front;
} wall;

/****************************************************************************/