/* 
 * File:   moves.h
 * Author: tony.wilcox
 * 25/08/22 modified 27/4/25
 *
  YAMX2 V1,5 has nominal 29.2mm wheels
 * maze and mouse constants
 * encoder res * quadrature * gearing = pulses per rev
 * PPR = = pulses/rev = 4096*4*4 = 65536 
 * MMPR = mm/rev = wheel diameter * pi = 29.2*pi = 91.7
 * PPMM = pulses/mm = 65536/91.7 = 714
 * CELL = 180mm
 * PPCELL = 180 * PPMM = 128594
*/

const uint32_t PulsesPerCell = 128594;
const uint16_t PulsesPerMM = 714; 
  
// mouse backed up to wall gives 44mm from cell centre
// at 714 pulses/mm ==> 31416
const uint16_t MOUSE_OFFSET = 31416; 

uint16_t execute_move (void);
uint16_t move_forward (float count, int8_t dir, float acc,
                         float maxspd, float endspd);
