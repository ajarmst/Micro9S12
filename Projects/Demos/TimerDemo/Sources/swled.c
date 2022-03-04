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
// Constants
/////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////
// Initialization - must be called to init port PT1AD1
///////////////////////////////////////////////////////////////

int SWLInit (void) //Returns 0 for success or error code.
{
  PT1AD1 &= 0x1f; //Set initial LED
  DDR1AD1 = 0xE0; //Set data direction
  ATD1DIEN1 |= 0x1F; // Enable digital input for buttons
  return 0;
}
///////////////////////////////////////////////////////////////
// Bitwise manipulation functions for PT1AD1
///////////////////////////////////////////////////////////////

//SWLRead returns the state of the port bits in the mask
//possibly after a debounce delay for buttons.
//Returns 1 if button(s) down, else 0
int SWLRead (byte mask) //True if any bit in mask is set
{
  return PT1AD1 & mask ? 1 : 0;
}

int SWLSet (byte mask) //Returns current state of PT1AD1
{
  //Set the bits that are one in my mask
  PT1AD1 |= mask;
  return PT1AD1; 
}

int SWLClear (byte mask) //Returns current state of PT1AD1
{
  PT1AD1 &= ~(mask);
  return PT1AD1;
}

int SWLToggle (byte mask) //Returns current state of PT1AD1
{
  PT1AD1 ^= mask;
  return PT1AD1;
}

// is a specific switch being pushed? (T/F)
// set. i.e. if two bits set in switch, both switches
// are down.
int SWLPressed (byte mask)
{
  return (PT1AD1 & mask) == mask;
}

/////////////////////////////////////////////////////////////////////////////
// Hidden Helpers (local to implementation only)
/////////////////////////////////////////////////////////////////////////////

