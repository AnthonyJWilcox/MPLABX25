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

volatile struct {
    float  en2,en1,en0;
	float  correction;
    float  d2go;
    float target_speed, max_speed, end_speed;
    float current_speed,required_dec,set_acc;
    float current_position;
    float desired_position;
    int8_t direction, done;
} fwd,rot;

volatile struct {
    float  en2,en1,en0;
	float  correction;
} track;

volatile struct {
   uint8_t left;
   uint8_t right;
   uint8_t front;
   uint8_t ahead;
} wall;

// Controller variables
volatile struct {
	uint32_t pulse_count;
    int16_t duty;
} left,right;

/****************************************************************************/
