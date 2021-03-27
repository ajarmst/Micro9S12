/////////////////////////////////////////////////////////////////////////////
// HC12 Program:  Demo 03 - Seven Segments
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:
// Date:          21 Mar 2021
// Revision History :
//
/////////////////////////////////////////////////////////////////////////////
#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */
#include "pll.h" /* Adjust clock speed */
#include "swled.h"
#include "timer.h"
#include "segs.h"
//#include "stdlib.h"
//#include "stdio.h"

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
  //Variables
  uint counter = 0;
  int stateD = 0; //For animation
  int stateA = 0; // ditto
  // main entry point
  _DISABLE_COP();
  EnableInterrupts;

  /////////////////////////////////////////////////////////////////////////////
  // one-time initializations
  /////////////////////////////////////////////////////////////////////////////

  PLL_To20MHz();
  configureSwitchesLEDs();
  TMR_Init(eTMR_Prescale_128, 0, 0, eTMR_Pin_Toggle);
  SEGS_Init();

  /////////////////////////////////////////////////////////////////////////////
  // main program loop
  /////////////////////////////////////////////////////////////////////////////

  toggleLEDs(eRed | eYellow | eGreen);
  TMR_Sleep(1000);

  // clear pending flag (may or may not be set)
  TFLG1 = 1;

  // arm for event, now + 100ms
  TC0 = (uint)(TCNT + 15625); //15625;

  // done! timer is armed to go off on chan0 100ms from now!

  for (;;)
    {
      // wait for TC0 event
      while (!TFLG1_C0F) // this bit goes to 1  when flag triggers
        ; //Remember that while requires a semi
      // clear pending OC0 flag  (so the while loop above resets)
      TFLG1 = 1;
      // rearm for another 100ms
      TC0 = TC0 + 15625;

      // If a button is pressed, don't do seg update
      if (getSwitches())
        {
          //Left is clear, Middle is animate
          switch(getSwitches())
            {
            case eLeft:
              SEGS_ClearAll();
              break;
            case eMiddle:
              stateD = SEGS_AnimateDigit(0,SEGS_Snake,stateD,0);
              break;
            case eRight:
              stateA = SEGS_AnimateAll(SEGS_All_ClockWise, stateA,0);
              break;
            case eMiddle | eLeft: //Both buttons simultaneously
              counter = 0;
              break;
            }
        }
      else
        { //Update display with count
          // Use LEDs to display 3 lsb on count
          setLEDs(counter % 8);
          SEGS_16H(counter,0);
          SEGS_16D(counter++,1);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
// Functions
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Interrupt Service Routines
/////////////////////////////////////////////////////////////////////////////
