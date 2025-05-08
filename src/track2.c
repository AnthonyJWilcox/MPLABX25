// wall tracking aka PH from 2023 presentation AJW 06/05/2025

#include "global.h"
#include "sensor.h"
// *****************************************************************************

int16_t steering_error (void)
{
int16_t error = 0;
int16_t right_error, left_error;

read_tracking_sensors();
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

