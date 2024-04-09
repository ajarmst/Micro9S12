/////////////////////////////////////////////////////////////////////////////
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:       Functions for Demonstrating GPIO Switch and LED manip.
// Revision History
//      Created:  7 Feb 2021
//      Rev. 01: Added comments to show different mask techniques
/////////////////////////////////////////////////////////////////////////////
//#pragma once
#ifndef SWLEDH
#define SWLEDH

#define SWLBUTTONCOUNT 5 // 5 different buttons
#define SWLEVENTCOUNT 2 // 2 possible events (down, up)
#define SWLDEBOUNCEDELAY 10 //millisec between button checks

typedef unsigned int uint;
typedef unsigned char byte;

typedef enum eSWL_LED{
  eGreen = 32,
  eYellow = 64,
  eRed = 128,
  eAllLEDs = 224 //Sum of the above
} eSWL_LED;

typedef enum eSWL_SWITCH{
  eMiddle = 1, //0b0001
  eRight = 2,  //0b0010
  eBottom = 4,   //0b0100
  eLeft = 8,   //0b1000
  eTop = 16,    //0b0001 0000
  eAllSwitches = 31 //Sum of above = 2 to the 5th -1 0010 0000 - 1 = 0001 1111
} eSWL_SWITCH;

typedef enum eSWL_EVENT{
  eUp = 0,
  eDown = 1
} eSWL_EVENT;

//Array of function  pointers to manage button events
//Note weird syntax for declaring arrays of function ptrs
typedef void(*EventHandler)(void); 
//extern volatile void (*swlEvents[SWLBUTTONCOUNT][SWLEVENTCOUNT])(void);
extern volatile EventHandler swlEvents[SWLBUTTONCOUNT][SWLEVENTCOUNT]; 

/////////////////////////////////////////////////////////////////////////////
// Library Prototypes
/////////////////////////////////////////////////////////////////////////////

void SWL_Init(void); // Set up GPIO port and button server
byte SWL_GetSwitches(void);  //Returns an octal value for switch states
void SWL_SetLEDs(uint mask); //Sets leds defined by mask
void SWL_ClearLEDs (uint mask); //clears (shuts off) leds def by mask
void SWL_ToggleLEDs (uint mask); //Toggle specified LEDs
//void SWL_RegisterEvent (eSWL_SWITCH switch, eSWL_EVENT event, EventHandler handler);
//The below meant to be called by RTI at some specified debounce delay
void SWL_SwitchService(void); //Function to check switches and call events
//Converts a switch enum to an index (effectively LOG_2)
int SWL_2In(eSWL_SWITCH button);

/////////////////////////////////////////////////////////////////////////////
// Hidden Helpers (local to implementation only)
/////////////////////////////////////////////////////////////////////////////

#endif
