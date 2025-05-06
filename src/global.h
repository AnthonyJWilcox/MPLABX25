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

extern uint16_t sensor_reference[6], sensor_current[6], ahead[2];
enum {L0,L60,L90,R90,R60,R0};
enum {LEFT,RIGHT};

extern uint16_t recordsize, memptr, memptrlimit, recordnum;
extern const uint32_t PulsesPerCell;
extern const uint16_t PulsesPerMM;
extern const uint16_t MOUSE_OFFSET; 
extern const uint16_t DEG90;

//Controller variables
extern struct {
	float  en2,en1,en0;
	float  correction;
    float current_position;
} fwd,rot;

// Controller variables
extern struct {
	int32_t pulse_count;
	int16_t duty;
} left,right;

//Profilers
extern struct {
    float target_speed, max_speed, end_speed;
    float current_speed,required_dec,set_acc;
    float desired_position;
    float  d2go;
    float offset;
    int8_t direction, done;
} prof, rpf;

// tracking controller (if required))
extern struct {
    float  en2,en1,en0;
    float  correction;
} track;

//Walls
extern struct {
   uint8_t left;
   uint8_t right;
   uint8_t front;
   uint8_t ahead;
} wall;




/****************************************************************************/