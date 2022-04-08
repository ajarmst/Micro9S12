/////////////////////////////////////////////////////////////////////////////
// HC12 Program:  Demo 2022 - Miscellaneous
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:
// Date:          21 Mar 2022
// Revision History :
//
/////////////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <stdio.h>
#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */
#include "pll.h"        /* Adjust clock speed */
#include "swled.h"
#include "timer.h"
#include "segs.h"
//#include "lcd.h"

/////////////////////////////////////////////////////////////////////////////
// Local Prototypes
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Global Variables
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Constants
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Main Entry
/////////////////////////////////////////////////////////////////////////////
void main(void)
{
  // Variables
  uint counter = 0;
  int stateD = 0;     // For animation
  int stateA = 0;     // ditto
  char szBuffer[256]; // Scratch buffer for sending strings to LCD
  // main entry point
  _DISABLE_COP();
  EnableInterrupts;

  /////////////////////////////////////////////////////////////////////////////
  // one-time initializations
  /////////////////////////////////////////////////////////////////////////////

  PLL_To20MHz();
  SWL_Init();
  TMR_Init(eTMR_Prescale_128, 0, 0, eTMR_Pin_Toggle);
  SEG_Init();

  /////////////////////////////////////////////////////////////////////////////
  // main program loop
  /////////////////////////////////////////////////////////////////////////////

  SWL_ToggleLEDs(eRed | eYellow | eGreen);
  TMR_Sleep(1000);

  // clear pending flag (may or may not be set)
  TFLG1 = 1;

  // arm for event, now + 100ms
  TC0 = (uint)(TCNT + 15625); // 15625;

  // done! timer is armed to go off on chan0 100ms from now!

  for (;;)
  {
    // wait for TC0 event.  Throttling my main to not run faster than 10 hz
    //while (!TFLG1_C0F) // this bit goes to 1  when flag triggers
      ;                // Remember that while requires a semi
    // clear pending OC0 flag  (so the while loop above resets)
    TFLG1 = 1;
    // rearm for another 100ms
    TC0 = TC0 + 15625;

    // This routine Returns true iff debounced leading edge (button down)
    switch (SWL_GetSwitchesEdge())
    {
    case eMiddle:
      counter = 0;
      break;
    case eLeft:
      counter--;
      break;
    case eRight:
      counter++;
      break;
    case eUp:
      break;
    case eDown:
      break;
    default: // do nothing
      break;
    }
  // Use LEDs to display 3 lsb on count
    SWL_SetLEDs((counter % 8)<<5);
    // If there's a non-zero count; throw it to 7 segs:
    if(counter) 
      SEG_16D(counter,0); 
    else
      SEG_ClearAll(); 
  }

}

/////////////////////////////////////////////////////////////////////////////
// Functions
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Interrupt Service Routines
/////////////////////////////////////////////////////////////////////////////
