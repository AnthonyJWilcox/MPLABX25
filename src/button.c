/* ************************************************************************** */
/** button.c
 *  functions for push-button read
 *  AJW 14/04/22
 * */
/* ************************************************************************** */
/* Section: Included Files                                                    */
/* ************************************************************************** */
/* ************************************************************************** */
#include "definitions.h"                // SYS function prototypes
#include "button.h"
#include "global.h"
// *****************************************************************************
void wait_for_right_button (void)
{
        while(BUTTON_RIGHT_Get() == 1) {
        }
        CORETIMER_DelayMs(10);
        while(BUTTON_RIGHT_Get() == 0) {
        }
        CORETIMER_DelayMs(10);
}
// *****************************************************************************
void wait_for_left_button (void)
{
        while(BUTTON_LEFT_Get() == 1) {
        }
        CORETIMER_DelayMs(10);
        while(BUTTON_LEFT_Get() == 0) {
        }
        CORETIMER_DelayMs(10);
}
// *****************************************************************************
uint8_t wait_for_button (void)
{
        while((BUTTON_LEFT_Get() == 1)||(BUTTON_RIGHT_Get() == 1)){
        }
        CORETIMER_DelayMs(10);
        while((BUTTON_LEFT_Get() == 0)&&(BUTTON_RIGHT_Get() == 0)){
        }
        CORETIMER_DelayMs(10);
        if (BUTTON_LEFT_Get() == 1){
            return LEFT;
        } else {
            return RIGHT;
        }
} 
/* *****************************************************************************
 End of File
 */
