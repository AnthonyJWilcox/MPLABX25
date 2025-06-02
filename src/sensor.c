/* 
 * File:   sensors.c
 * Author: Tony
 *
 * Created on 14 April 2022, 13:45
 */
#include "definitions.h"
#include "button.h"
#include "sensor.h"
#include "global.h"
#include "motor.h"
// *****************************************************************************
uint16_t  read_WS6 (void)
{
    WE6_R0_Set() ; //turn LED on
    ADCHS_ChannelConversionStart(ADCHS_CH24);
    while (!ADCHS_ChannelResultIsReady(ADCHS_CH24));
    WE6_R0_Clear();
    return (ADCHS_ChannelResultGet(ADCHS_CH24));
}
// *****************************************************************************
uint16_t  read_WS5 (void)
{
    // rolling average filter implemented for steering sensors
    static float last=0, current = 0, a = 0.8;
    last = current;
    WE5_R60_Set() ; //turn LED on
    ADCHS_ChannelConversionStart(ADCHS_CH40);
    while (!ADCHS_ChannelResultIsReady(ADCHS_CH40));
    WE5_R60_Clear();
    current = ADCHS_ChannelResultGet(ADCHS_CH40);
    return (a*current + (1-a)*last);
}
// *****************************************************************************
uint16_t  read_WS4 (void)
{
    WE4_R90_Set() ; //turn LED on
    ADCHS_ChannelConversionStart(ADCHS_CH41);
    while (!ADCHS_ChannelResultIsReady(ADCHS_CH41));
    WE4_R90_Clear();
    return (ADCHS_ChannelResultGet(ADCHS_CH41));
}
// *****************************************************************************
uint16_t  read_WS3 (void)
{
    WE3_L90_Set() ; //turn LED on
    ADCHS_ChannelConversionStart(ADCHS_CH48);
    while (!ADCHS_ChannelResultIsReady(ADCHS_CH48));
    WE3_L90_Clear();
    return (ADCHS_ChannelResultGet(ADCHS_CH48));
}
// *****************************************************************************
uint16_t  read_WS2 (void)
{
    // rolling average filter implemented for steering sensors
    static float last=0, current = 0, a = 0.8;
    last = current;
    WE2_L60_Set() ; //turn LED on
    ADCHS_ChannelConversionStart(ADCHS_CH25);
    while (!ADCHS_ChannelResultIsReady(ADCHS_CH25));
    WE2_L60_Clear();
    current = ADCHS_ChannelResultGet(ADCHS_CH25);
    return (a*current + (1-a)*last);
}
// *****************************************************************************
uint16_t  read_WS1 (void)
{
    WE1_L0_Set() ; //turn LED on
    ADCHS_ChannelConversionStart(ADCHS_CH27);
    while (!ADCHS_ChannelResultIsReady(ADCHS_CH27));
    WE1_L0_Clear();
    return (ADCHS_ChannelResultGet(ADCHS_CH27));
}
// *****************************************************************************
void copy_all_sensors_to_ref (void)
{
    uint8_t i;
    for (i=0; i<6; i++) {
        sensor_reference[i] = sensor_current[i];
    }
}
// *****************************************************************************
void calibrate_sensors (void)
{
    flash=false;                       // flash off
    CORETIMER_DelayMs(100);             // wait for flash sequence to end
    // MOVE TO 1ST CALIBRATION POSITION = 1 CELL
    LED_LEFT_Set();                     
    LED_RIGHT_Clear();                  // calibration point 1 
    wait_for_left_button();                 // wait for left button = RED
    read_all_sensors();
    copy_all_sensors_to_ref();
    LED_LEFT_Clear();
    LED_RIGHT_Set();                    // GREEN to GO
    // MOVE TO START POSITION
    wait_for_right_button();                // wait for right button = GREEN
    CORETIMER_DelayMs(2000);            // delay after pressing GO
    LED_RIGHT_Clear();
    read_all_sensors();
}
// *****************************************************************************
void read_all_sensors (void)
{
    sensor_current[L0] = read_WS1()>>2;
    sensor_current[L60] = read_WS2()>>2;    
    sensor_current[L90] = read_WS3()>>2;
    sensor_current[R90] = read_WS4()>>2;
    sensor_current[R60] = read_WS5()>>2;
    sensor_current[R0] = read_WS6()>>2;
}
// *****************************************************************************
void read_steering_sensors (void)
{
    sensor_current[L60] = read_WS2()>>2;    
    sensor_current[R60] = read_WS5()>>2;
}
// *****************************************************************************
void read_front_sensors (void)
{
    sensor_current[L0] = read_WS1()>>2;    
    sensor_current[R0] = read_WS6()>>2;
}
// *****************************************************************************
void read_side_sensors (void)
{
    sensor_current[L90] = read_WS3()>>2;   
    sensor_current[R90] = read_WS4()>>2;
}

// *****************************************************************************
// no real need for a floating point calculation here
// but it indicates that the source impedance 10K/2K2 divider is a little high
// as there is a 5% error. The source impedance of the wall sensors is much 
// lower than VBATT as they use a 470R emitter resistance.

float  read_VBATT (void)
{
    // 10K/2K2 divider, ref voltage 3v3
    // 10 bit conversion in 12 bit field
    float fval;
    ADCHS_ChannelConversionStart(ADCHS_CH16);
    while (!ADCHS_ChannelResultIsReady(ADCHS_CH16))
    {
    }
    fval = (ADCHS_ChannelResultGet(ADCHS_CH16));
    fval = ((fval*(12.2/2.2)*3.3 ) / 4096)+0.35; //0.35 for the Schottkey diode
    if (fval < (LIPO_CELLS * MIN_LIPO_VOLTAGE)) {
        printf("Low Battery: %.2f",fval);
        Halt(100); /// LOW BATTERY
    }
    return fval;
}
/******************************************************************************/
void walls (void)
{
   wall.left  = (sensor_current[L90] > 
                (sensor_reference[L90] * SIDE_WALL_FACTOR) );
   wall.right = (sensor_current[R90] > 
                (sensor_reference[R90] * SIDE_WALL_FACTOR));
   wall.front = ((sensor_current[L0] + sensor_current[R0]) > 
                ((sensor_reference[L0] + sensor_reference[R0])
                 * FRONT_WALL_FACTOR));
}
// *****************************************************************************
int16_t steering_error (void)
{
int16_t error = 0;
int16_t right_error, left_error;

read_all_sensors();
walls();
left_error = (sensor_reference[L60] - sensor_current[L60]);
right_error = (sensor_reference[R60] - sensor_current[R60]);

    if (wall.left && wall.right) {
        error = left_error - right_error;
    } else {
        if (wall.left) {
            error = 2* left_error;
        } else {
            if (wall.right) {
                error = -2 * right_error;
            }
        }
    }
	return error;
}
// *****************************************************************************