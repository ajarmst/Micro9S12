#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */
#include "swled.h"
#include "timer.h"
#include "rti.h"

//Array of function pointers for switch events
volatile EventHandler swlEvents[SWLBUTTONCOUNT][SWLEVENTCOUNT] = {NULL};

//Set up switch and led GPIO port
//Depends on RTI
void SWL_Init(void)
{
  PT1AD1 &= 0x1F;
  DDR1AD1 = 0xE0;
  ATD1DIEN1 |= 0x1F;

  //Port should be set up. Shut off
  //the LEDs if they're on for some reason
  SWL_SetLEDs(0);

  //Start our switch server as RTI event 0;
  RTI_RegisterEvent(0,SWL_SwitchService,SWLDEBOUNCEDELAY);
}

//Return the current state of all 5 switches
byte SWL_GetSwitches(void) {
  // return switch state, masked.
  return PT1AD1 & 0x1F; //0b0001 1111
}

// Manipulate all 3 at once
void  SWL_SetLEDs(uint mask){
  // int inState, outState;
  // SWL_ClearLEDs();
  //inState = PT1AkD1;
  //mask = (mask << 5) & 0xE0; //LED bits are left of Switch bits, mask and move
   if (mask <= eAllLEDs && mask >= eGreen) PT1AD1 |= mask;
}

// turn off all LEDs
void SWL_ClearLEDs (uint mask){
  //At least three ways to do this...
  //PT1AD1 &= 0x1F;
  //PT1AD1 &= ~(eRed | eYellow | eGreen);
   if (mask <= eAllLEDs && mask >= eGreen) PT1AD1 &= ~mask;
}

//Toggle specified LED(s)
void SWL_ToggleLEDs (uint mask)
{
  if (mask <= eAllLEDs && mask >= eGreen) //Make sure it's LEDs
  {
    PT1AD1 ^= mask;
  }
}


void SWL_RegisterEvent (eSWL_SWITCH button, eSWL_EVENT event, EventHandler handler)
{
  //Convert button (which is a bitfield) to an index 0b001 -> 0, 0b100 ->2
  swlEvents[SWL_2In(button)][event] = handler;
}

//The below meant to be called by RTI at some specified debounce delay
void SWL_SwitchService(void) //Function to check switches and call events
{
  static byte lastSwitches = 0; //State of switches last time I looked
  static byte lastChanged = 0; //What switches had changed last time?
  byte currSwitches = 0; //Current state of switches
  byte currChanged = 0; //What switches have just changed?
  byte actionRequired = 0; //What switches do I need to maybe act for
  eSWL_SWITCH button = 0; //Loop counter
  EventHandler handler = 0; //Function pointer for switch actions.

  //For Debugging
  DisableInterrupts;

  //Get the current state of my switches, and figure out which are different
  //from the last time I looked.
  currSwitches = SWL_GetSwitches();
  currChanged = currSwitches ^ lastSwitches;

  //Now, the ones that changed LAST TIME but are unchanged THIS TIME
  //are the ones that need handling (debounced)
  actionRequired = lastChanged & ~currChanged;

  //Save current state as new last state
  lastSwitches = currSwitches;
  lastChanged = currChanged;

  //Now, service our action required, where the current state of the button
  //determines which of two possible events
  //Iterate through switches
  for(button = eMiddle; button < eAllSwitches; button <<= 1)
    if(button & actionRequired) //Need to do something
      {
        //Get the registered function (if it exists) from the array
        //of registrations. Second index is 0 or 1 (release or press)
        //which can be gotten from the current state
        handler = swlEvents[SWL_2In(button)][(currSwitches&button)?1:0];
        //Call it if it exists
        if(handler) handler();
      }
  //For Debugging
  EnableInterrupts;
}

//Converts a switch enum to an index (effectively LOG_2)
int SWL_2In(eSWL_SWITCH button)
{
  byte b = 0;  //return value
  //NB: b is zero-based.  So button=1 generates b=0
  while(button>>=1) b++; //Count how many right shifts to get 0
  return b;
}
