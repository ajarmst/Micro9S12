/////////////////////////////////////////////////////////////////////////////
// HC12 Program:  Demo 02 - Timers
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:       Fork of ICA 01 for GPIO Demonstration
// Date:          29 Jan 2021
// Revision History :
//    20210129.0 - Initial port of code from ICA 02
//    20210129.1 - First use of code for live demonstration
//    20210222.2 - Added PLL support.
/////////////////////////////////////////////////////////////////////////////
#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */
#include "pll.h" /* Adjust clock speed */
#include "swled.h"
#include "timer.h"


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
  int yFlag = 0;
  int gFlag = 0;

  // main entry point
  _DISABLE_COP();
  EnableInterrupts;

  /////////////////////////////////////////////////////////////////////////////
  // one-time initializations
  /////////////////////////////////////////////////////////////////////////////

  PLL_To20MHz();
  configureSwitchesLEDs();

  //Timer Configuration
  //TSCR1 = 0b10000000; // 7.3.2.6
  TSCR1_TEN = 1;
  //TSCR1 |= TSCR1_TEN_MASK;

  // set prescale to /128
  TSCR2 = 0b00000111;

  // turn on chan 0 as output compare
  TIOS |= 0b00000001;
  //TIOS_IOS0 = 1;

  //Set pin 9 to toggle (pin 9, TC0)
  TCTL2_OL0 = 1;
  TCTL2_OM0 = 0;

  // clear pending flag (may or may not be set)
  TFLG1 = 1;

  // arm for event, now + 100ms
  TC0 = TCNT + 15625;

  // done! timer is armed to go off on chan0 100ms from now!

  /////////////////////////////////////////////////////////////////////////////
  // main program loop
  /////////////////////////////////////////////////////////////////////////////

         gTMR_Prescale = 7;
  toggleLEDs(eRed | eYellow | eGreen);
  TMR_Sleep(10000);

  for (;;)
  {
    // wait for TC0 event
    while (!TFLG1_C0F) // this bit goes to 1  when flag triggers
      ; //Remember that while requires a semi

   // clear pending OC0 flag  (so the while loop above resets)
    TFLG1 = 1;

    // rearm for another 100ms
    TC0 = TC0 + 15625;

    //Toggle the red led
    toggleLEDs(eRed);

    //Alternate toggling the yellow
    if (yFlag)
    {
      yFlag = 0;
      toggleLEDs(eYellow);
      //alternate toggling the green
      if (gFlag)
      {
        gFlag = 0;
        toggleLEDs(eGreen);
      }
      else
      {
        gFlag = 1;
      }
    }
    else
    {
     yFlag = 1;
    }
  }
}

/////////////////////////////////////////////////////////////////////////////
// Functions
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Interrupt Service Routines
/////////////////////////////////////////////////////////////////////////////
