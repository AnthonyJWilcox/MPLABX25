/* 
 * File:   sensors.h
 * Author: Tony
 *
 * Created on 14 April 2022, 13:45
 */
// These factors determined empirically
#define SIDE_WALL_FACTOR 0.5
#define FRONT_WALL_FACTOR 1.5

// function prototypes
uint16_t  read_WS6 (void);
uint16_t  read_WS5 (void);
uint16_t  read_WS4 (void);
uint16_t  read_WS3 (void);
uint16_t  read_WS2 (void);
uint16_t  read_WS1 (void);

void read_tracking_sensors (void);
void read_front_sensors (void);
void read_side_sensors (void);
void read_ahead_sensors (void);

void read_all_sensors(void);
void copy_all_sensors_to_ref (void);
void calibrate_sensors (void);

void walls (void);
float  read_VBATT (void);
