/* 
 * Created on 13/08/22 AJW
 */
// the following determine the direction of motion for the profiler
#define FORWARD 1
#define REVERSE -1
#define CLOCKWISE -1           
#define ANTICLOCKWISE 1

#define MAX_ROT 0.1  
#define DEADBAND 10
#define KPTRACK 0.0025 // 


void forward_profiler(void);
void rotational_profiler(void);
void set_forward_profile (float, int8_t, float, float, float);
void set_rotational_profile (float, int8_t, float, float );
float tracking_offset (void);
