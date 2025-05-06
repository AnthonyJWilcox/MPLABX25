/* 
 * Created on 13/08/22 AJW
 */
// the following determine the direction of motion for the profiler
#define CW -1           
#define ACW 1

#define MAX_ROT 100 
#define DEADBAND 10
#define KPTRACK 2.5 // 


void RotationProfiler(void);
void InitRotate (float, int8_t, float, float );
float tracking_offset (void);
