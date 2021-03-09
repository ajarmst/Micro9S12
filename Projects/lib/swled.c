#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */
#include "swled.h"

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
void configureSwitchesLEDs(void)
{
  PT1AD1 &= 0x1F;
  DDR1AD1 = 0xE0;
  ATD1DIEN1 |= 0x1F;
}

//Return the current state of all 5 switches 
uint getSwitches(void) {
    // return switch state, masked.
  return PT1AD1 & 0x1F; //0b0001 1111
}

// Manipulate all 3 at once
void  setLEDs(uint mask){
  int inState, outState;
  clearLEDs();
  inState = PT1AD1;
  mask = (mask << 5) & 0xE0; //LED bits are left of Switch bits, mask and move 
  outState = PT1AD1 |= mask; 
}

// turn off all LEDs
void clearLEDs (void){ 
  //At least three ways to do this...       
  //PT1AD1 &= 0x1F;
  //PT1AD1 &= ~(eRed | eYellow | eGreen);
  PT1AD1 &= ~eAllLEDs;
}

//Toggle specified LED(s)
void toggleLEDs (int LEDs)
{
  if (LEDs <= eAllLEDs && LEDs >= eGreen) //Make sure its LEDs
  {
    PT1AD1 ^= LEDs;
  }
}
