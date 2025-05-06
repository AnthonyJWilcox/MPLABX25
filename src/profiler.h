/* 
 * Created on 13/08/22 AJW
 */
// the following determine the direction of motion for the profiler
//#define FORWARD 1
//#define REVERSE -1
//#define CLOCKWISE -1           
//#define ANTICLOCKWISE 1

enum dirn {FORWARD,REVERSE,CW,ACW};

void Profiler(void);
void InitMove (float, int8_t, float, float, float);
