/* 
 * Created on 13/08/22 AJW
 */
// the following determine the direction of motion for the profiler
#define FORWARD 1
#define REVERSE -1
#define CLOCKWISE -1           
#define ANTICLOCKWISE 1

#define MAX_ROT 100 
#define DEADBAND 10
#define KPTRACK 2.5 // 


void RotationProfiler(void);
void InitRotate (float, int8_t, float, float );
float tracking_offset (void);
