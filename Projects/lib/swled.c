#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */
#include "swled.h"
#include "timer.h"

// other includes, as *required* for this implementation

/////////////////////////////////////////////////////////////////////////////
// local prototypes
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// library variables
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// constants
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// function implementations
/////////////////////////////////////////////////////////////////////////////


//Set up switch and led GPIO port
void SWL_Init(void)
{
  PT1AD1 &= 0x1F;
  DDR1AD1 = 0xE0;
  ATD1DIEN1 |= 0x1F;

  //Port should be set up. Shut off
  //the LEDs if they're on for some reason
  SWL_SetLEDs(0);
}

//Return the current state of all 5 switches
byte SWL_GetSwitches(void) {
  // return switch state, masked.
  return PT1AD1 & 0x1F; //0b0001 1111
}

//Return the current state of all 5 switches
//but a 1 requires that switch  was high both at
//the call and after argument miLliseconds.
//Uses timer, assumes it is set up.
byte SWL_GetSwitchesDelay(byte ms) {
  // return switch state, masked.
  byte state = SWL_GetSwitches(); //initial read
  //Wait for argument ms;
  TMR_Sleep(ms);
  return SWL_GetSwitches() & state; //Only switches that are 1 at beginning and after ms
}
 //Return a byte with bits set only if a leading edge (up then down)
byte SWL_GetSwitchesEdge()
{
  //We need to track state.  Could use a global variable, but best of both worlds
  //if we use a static state tracker.
  static byte lastState = 0; // What were the buttons last time?
  byte retnState = 0; //Store my return value
  byte currState = SWL_GetSwitchesDelay(10); // 10 ms debounce
  //Want a one in the return state iff it was 0 and is now a 1. 
  //Easy peasy with bitwise ops:
  retnState = ~lastState & currState;
  //update state
  lastState = currState;
  //return results
  return retnState;
}

// Manipulate all 3 at once
void  SWL_SetLEDs(uint mask){
  // int inState, outState;
  SWL_ClearLEDs();
  //inState = PT1AD1;
  //mask = (mask << 5) & 0xE0; //LED bits are left of Switch bits, mask and move
  PT1AD1 |= mask;
}

// turn off all LEDs
void SWL_ClearLEDs (void){
  //At least three ways to do this...
  //PT1AD1 &= 0x1F;
  //PT1AD1 &= ~(eRed | eYellow | eGreen);
  PT1AD1 &= ~eAllLEDs;
}

//Toggle specified LED(s)
void SWL_ToggleLEDs (int LEDs)
{
  if (LEDs <= eAllLEDs && LEDs >= eGreen) //Make sure its LEDs
  {
    PT1AD1 ^= LEDs;
  }
}
