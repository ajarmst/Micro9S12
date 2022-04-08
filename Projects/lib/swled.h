/////////////////////////////////////////////////////////////////////////////
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:       Functions for Demonstrating GPIO Switch and LED manip.
// Revision History
//      Created:  7 Feb 2021
//      Rev. 01: Added comments to show different mask techniques
/////////////////////////////////////////////////////////////////////////////
#pragma once
#ifndef SWLEDH
#define SWLEDH

typedef unsigned int uint;

typedef enum eSWL_SWITCHES{
  eMiddle = 1, //0b0001
  eRight = 2,  //0b0010
  eDown = 4,   //0b0100
  eLeft = 8,   //0b1000
  eUp = 16,    //0b0001 0000
  eAllSwitches = 31 //Sum of above = 2 to the 5th -1 0010 0000 - 1 = 0001 1111
} SWL_SWITCHES;


typedef enum SWL_LEDS{
  eGreen = 32,
  eYellow = 64,
  eRed = 128,
  eAllLEDs = 224 //Sum of the above
} SWL_LEDS;

/////////////////////////////////////////////////////////////////////////////
// Library Prototypes
/////////////////////////////////////////////////////////////////////////////

void SWL_Init(void); // Set up GPIO port
byte SWL_GetSwitches(void);  //Returns an octal value for switch states
byte SWL_GetSwitchesDelay(byte ms);  //As above, but ! only set if switch is still on after delay
byte SWL_GetSwitchesEdge(); //Debounced leading edge
void SWL_SetLEDs(uint mask); //Sets leds to state described by mask
void SWL_ClearLEDs (void); //clears (shuts off) all 3 LEDs
void SWL_ToggleLEDs (int LEDs); //Toggle specified LED(s)

/////////////////////////////////////////////////////////////////////////////
// Hidden Helpers (local to implementation only)
/////////////////////////////////////////////////////////////////////////////

#endif

