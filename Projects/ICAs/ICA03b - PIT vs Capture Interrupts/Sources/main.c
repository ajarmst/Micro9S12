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
  // Configure 10ms periodic interrupt on PIT 0.
  /////////////////////////////////////////////////////////////////////////////
 
  //Enable interrupt on PIT Channel 0 (only)
  PITINTE = 0b00000001;

  //Turn on channel0 (only)
  PITCE = 0b00000001;

  //Configure 8-bit micro timer 0 base to 200 (remember it auto adds 1)
  //Note that we are not tied to the timer prescaler on these, just
  //the bus clock. 8-bit max is 255
  PITMTLD0 = 19; //Base tick = (19 + 1) * 1/(20 * 10^6 Hz) = 1 μs

  //Configure 16-bit PIT 0 for 10ms (10,000 of the ticks spec. above)
  //16-bit max is 65,535 (plus 1)
  PITLD0 = 9999;

  //Enable periodic interrupts, count even in WAI, no count in freeze
  PITCFLMT = 0b10100000;

  /////////////////////////////////////////////////////////////////////////////
  // main program loop
  /////////////////////////////////////////////////////////////////////////////
  
  #define PARTB
  #define PARTC
  
  for (;;)
  {
    asm wai;
    
    #ifdef PARTB
    asm sei; //Disable interrupts   
    SWL_ToggleLEDs(eGreen);
    TMR_Sleep(20); //Blocking delay    
    SWL_ToggleLEDs(eGreen);
    asm cli; //Re-enable interrupts
    #endif
  }                   
}

/////////////////////////////////////////////////////////////////////////////
// Functions
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Interrupt Service Routines
/////////////////////////////////////////////////////////////////////////////


//Timer Channel 0 Interrupts (every 10 ms)
interrupt VectorNumber_Vtimch0 void IOC0 (void)
{
  static uint count = 0;
  SEG_16D(count++,0);
  TFLG1 = TFLG1_C0F_MASK; //Ack interrupt
  
  #ifdef PARTC
  TC0 = TCNT + 3125;
  #else
  TC0 = TC0 + 3125; //Rearm for next event
  #endif
  
  if (count > 999) 
  {
    SEG_16D(0,0);
    SWL_ToggleLEDs(eRed);
    TIE_C0I = 0; //Disable interrupts on Channel 0
  }
}

//Periodic Interrupt Timer Channel 0 (10 ms)
interrupt VectorNumber_Vpit0 void PIT0Int (void)
{  
  static uint count = 0;
  SEG_16D(count++,1);
  //Acknowledge interrupt by clearing flag 0 (only!)
  PITTF = PITTF_PTF0_MASK;
  if (count > 999) 
  {
    SEG_16D(0,1);
    SWL_ToggleLEDs(eYellow);
    PITINTE &= ~0b00000001;
  }
}
