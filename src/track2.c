// wall tracking aka PH from 2023 presentation AJW 06/05/2025

#include "global.h"
#include "sensor.h"
// *****************************************************************************

float track_error (void)
{
float error = 0;
float right_error, left_error;

read_tracking_sensors();
left_error = (float)(sensor_reference[L60] - sensor_current[L60]);
right_error = (float)(sensor_reference[R60] - sensor_current[R60]);

    if (wall.left && wall.right) {
        error = left_error - right_error;
    } else {
        if (wall.left) {
            error = 2.0 * left_error;
        } else {
            if (wall.right) {
                error = -2.0 * right_error;
            }
        }
    }
	return error;
}
// *****************************************************************************

