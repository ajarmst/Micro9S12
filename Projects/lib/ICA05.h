/////////////////////////////////////////////////////////////////////////////
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:       Functions for Demonstrating GPIO Switch and LED manip.
// Revision History
//      Created:  7 Feb 2021
//      Rev. 01: Added comments to show different mask techniques
/////////////////////////////////////////////////////////////////////////////

enum SWITCHES{
  eMiddle = 1, 
  eRight = 2,
  eDown = 4,
  eLeft = 8,
  eUp = 16,
  eAllSwitches = 31 //Sum of above = 2 to the 5th -1 
};


enum LED{
  eGreen = 32,
  eYellow = 64,
  eRed = 128,
  eAllLEDs = 224 //Sum of the above
};


/////////////////////////////////////////////////////////////////////////////
// Library Prototypes
/////////////////////////////////////////////////////////////////////////////

uint getSwitches(void);  //Returns an octal value for switch states
void setLEDs(uint mask); //Sets leds to state described by mask
void clearLEDs (void); //clears (shuts off) all 3 LEDs

/////////////////////////////////////////////////////////////////////////////
// Hidden Helpers (local to implementation only)
/////////////////////////////////////////////////////////////////////////////
