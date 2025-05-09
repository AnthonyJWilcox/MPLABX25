#include "definitions.h"
#include "global.h"
#include "sensor.h"

void print_wall_readings (void)
{
    uint8_t i;
    printf("\r\nCurrent Reference");
    for (i=0; i<6; i++)
    {
        printf("\r\n%5d    %5d",sensor_current[i], sensor_reference[i]);
    }
}


void print_wall_detect (void)
{
    walls();
    printf("\r\nLeft:%d Right:%d Front:%d\r\n",wall.left,wall.right,wall.front);
}   

void print_qei (void)
{
        printf("\r\n%d  %d",POS2CNT,POS1CNT);

}

void print_pwm (void)
{
    printf("\r\n%d  %d",left.duty, right.duty);
}

void print_qei_pwm (void)
{
    printf("\r\n%d  %d  %d  %d",POS2CNT,POS1CNT,left.duty, right.duty);
}
