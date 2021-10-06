/////////////////////////////////////////////////////////////////////////////
// HC12 Program:  Demo 5 - Timer and Port J Interrupts
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:       Demonstrates timer interrupts using both a library config-
//                    uration, direct setup of a different timer, responding
//                    to Port J interrupts from on-board switches.
// Date:          19 Sep 2021
// Revision History : 20210919 - Initial implementation
//                    20210927 - Added periodic interrupts
/////////////////////////////////////////////////////////////////////////////

#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */

// other system includes or your includes go here
#include "pll.h"
#include "swled.h"
#include "segs.h"
#include "timer.h"

/////////////////////////////////////////////////////////////////////////////
// Local Prototypes
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Global Variables
/////////////////////////////////////////////////////////////////////////////

int paused = 0; // Global state variable to determine if system is paused
unsigned int count = 0; // Global state to manage the count that appears on segs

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

  /////////////////////////////////////////////////////////////////////////////
  // Configure Timer Interrupts
  /////////////////////////////////////////////////////////////////////////////
 
  //Here, I'm using my original Timer setup routine from the last course, with
  //a one-line modification to enable interrupts.  The "1" argument in the below
  //enables interupts for pin events on timer 0.

  (void) TMR_Init(eTMR_Prescale_64, 3125, 1, eTMR_Pin_Toggle); 
 

  /////////////////////////////////////////////////////////////////////////////
  // Configure 500ms periodic interrupt on PIT 0.
  /////////////////////////////////////////////////////////////////////////////
 
  //Enable interrupt on PIT Channel 0 (only)
  PITINTE = 0b00000001;

  //Turn on channel0 (only)
  PITCE = 0b00000001;

  //Configure 8-bit micro timer 0 base to 200 (remember it auto adds 1)
  //Note that we are not tied to the timer prescaler on these, just
  //the bus clock. 8-bit max is 255
  PITMTLD0 = 199; //Base tick = (199 + 1) * 1/(20 * 10^6 Hz) = 10 μs

  //Configure 16-bit PIT 0 for 10ms (1,000 of the ticks spec. above)
  //16-bit max is 65,535 (plus 1)
  PITLD0 = 1999;

  //Enable periodic interrupts, count even in WAI, no count in freeze
  PITCFLMT = 0b10100000;

  /////////////////////////////////////////////////////////////////////////////
  // main program loop
  /////////////////////////////////////////////////////////////////////////////
  
  for (;;)
  {
    
    asm wai;
  }                   
}

/////////////////////////////////////////////////////////////////////////////
// Functions
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Interrupt Service Routines
/////////////////////////////////////////////////////////////////////////////

//Periodic Interrupt Timer Channel 0 (10 ms)
interrupt VectorNumber_Vpit0 void PIT0Int (void)
{
  //Acknowledge interrupt by clearing flag 0 (only!)
  PITTF = PITTF_PTF0_MASK;
  //Action to be taken every interrupt
}

//Timer Channel 0 Interrupts (every 10 ms)
interrupt VectorNumber_Vtimch0 void IOC0 (void)
{
  static uint count = 0;
  SEG_16D(1,count++);
  TFLG1 = TFLG1_C0F_MASK; //Ack interrupt
  TC0 = TC0 + 3125; //Rearm for next event
  if (count > 9999) 
  {
    SEG_16D(1,0);
    SWL_SetLEDs(eYellow);
    TIE_C0I = 0; //Disable interrupts on Channel 0
  }
}
