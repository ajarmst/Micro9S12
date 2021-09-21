/////////////////////////////////////////////////////////////////////////////
// HC12 Program:  Demo 5 - Timer and Port J Interrupts
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:       Demonstrates timer interrupts using both a library config-
//                    uration, direct setup of a different timer, responding
//                    to Port J interrupts from on-board switches.
// Date:          19 Sep 2021
// Revision History : 20211019 - Initial implementation
//  each revision will have a date + desc. of changes

/////////////////////////////////////////////////////////////////////////////
#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */

// other system includes or your includes go here
#include "pll.h"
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
  // main entry point
  _DISABLE_COP();
  EnableInterrupts; //Ensure our board will respond to interrupt signals.
  
  /////////////////////////////////////////////////////////////////////////////
  // one-time initializations
  /////////////////////////////////////////////////////////////////////////////
  PLL_To20MHz(); //Configure the main clock to 20 MHz (implications for timers)
  SWL_Init(); //Standard initialization for switches and LEDs
  SEG_Init(); //Standard initialization for 7-segment displays

  //Here, I'm using my original Timer setup routine from the last course, with
  //a one-line modification to enable interrupts.  The "1" argument in the below
  //enables interupts for pin events on timer 0.

  TMR_Init(eTMR_Prescale_128, 0, 1, eTMR_Pin_Toggle); 

  //The above does the following for Timer Channel 0:
  // (1) Set the timer prescale to 2^7 (128), for a tick interval of 6.4 μs
  //     which will consume 15,625 ticks for 100 ms.
  // (2) Have the first event be immediate (delay of 0 ticks).
  // (3) Enables the interrupt (our new feature).
  // (4) Configures the output pin (IOC0, pin 9) to change state (toggle) on
  //     every timer event.

  // My TMR_Init routine is hard-coded to use Channel 0. Now, I'm going to set
  // up Channel 7 (IOC7, pin 18) directly in main (although I would ordinarily
  // either create a new setup routine or adapt my existing one to specify a 
  // channel). NB: I use Channel 6 for my Timer Sleep functionality, so I avoid
  // using it for other functionality.


  // Now, set up the system to respond to Port J interrupts on bit 0 (PJ0 button).


  /////////////////////////////////////////////////////////////////////////////
  // main program loop
  /////////////////////////////////////////////////////////////////////////////
  for (;;)
  {

  }                   
}

/////////////////////////////////////////////////////////////////////////////
// Functions
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Interrupt Service Routines
/////////////////////////////////////////////////////////////////////////////
