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

  (void) TMR_Init(eTMR_Prescale_32, 62500, 1, eTMR_Pin_Toggle); 

  //The above does the following for Timer Channel 0:
  // (1) Set the timer prescale to 2^5 (32), for a tick interval of 1.6 μs
  //     which will consume 625 ticks for 1 ms.
  // (2) Have the first event be in 100 ms (delay of 62500 ticks).
  // (3) Enables the interrupt (our new feature).
  // (4) Configures the output pin (IOC0, pin 9) to change state (toggle) on
  //     every timer event.

  // My TMR_Init routine is hard-coded to use Channel 0. Now, I'm going to set
  // up Channel 7 (IOC7, pin 18) directly in main (although I would ordinarily
  // either create a new setup routine or adapt my existing one to specify a 
  // channel). NB: I use Channel 6 for my Timer Sleep functionality, so I avoid
  // using it for other functionality.

  // NB: We only have one prescaler and counter, which I have already configured
  // for a prescale of 32, so all timers have to work with that.

 //Enable channel 7
  TIOS |= 0b10000000;

  //Enable interrupts for 7
  TIE_C7I = 1;

  //Set pin action to toggle on pin 18
  //NB: Channels 4-7 are on TCTL1, 0-3 on TCTL2
  TCTL1_OL7 = 1;
  TCTL1_OM7 = 0;

  //Clear any outstanding flag on 7
  TFLG1 |= 0x10000000;

  //Launch event trigger for 43 ms (26875 ticks) from now
  TC7 = TCNT + 26875; 

  /////////////////////////////////////////////////////////////////////////////
  // Configure Port J interrupts (PJ0, PJ1 buttons).
  /////////////////////////////////////////////////////////////////////////////
 
  //Clear any pending interrupts on J0:1
  PTJ &= 0b11111100;

  //Configure J0:1 as inputs
  DDRJ &= 0b11111100;

  //Configure J0:1 to trigger on rising edge (button press)
  PPSJ |= 0b00000011;

  //Configure J0:1 to cause interrupts
  PIEJ |= 0b00000011;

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

  //Configure 16-bit PIT 0 for 500ms (50,000 of the ticks spec. above)
  //16-bit max is 65,535 (plus 1)
  PITLD0 = 49999;

  //Enable periodic interrupts, count even in WAI, no count in freeze
  PITCFLMT = 0b10100000; 

  /////////////////////////////////////////////////////////////////////////////
  // main program loop
  /////////////////////////////////////////////////////////////////////////////
  
  for (;;)
  {
    //Throw  the current count to the top 7-segs
    SEG_16D(count,0); 
    //All of my processing is in ISRs.  Just pause if we're not in one.
    asm wai;
  }                   
}

/////////////////////////////////////////////////////////////////////////////
// Functions
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Interrupt Service Routines
/////////////////////////////////////////////////////////////////////////////

//Periodic Interrupt Timer Channel 0 (500 ms)
interrupt VectorNumber_Vpit0 void PIT0Int (void)
{
  //Acknowledge interrupt by clearing flag 0 (only!)
  PITTF = PITTF_PTF0_MASK;
  //Action to be taken every interrupt
  SWL_ToggleLEDs(eGreen);
}

//Timer Channel 0 Interrupts (every 100 ms)
interrupt VectorNumber_Vtimch0 void IOC0 (void)
{
  TFLG1 = TFLG1_C0F_MASK; //Ack interrupt
  TC0 = TC0 + 62500; //Rearm for next event
  SWL_ToggleLEDs(eRed); //Toggle the Red LED
}

//Timer Channel 1 Interrupts (every 43 ms)
interrupt VectorNumber_Vtimch7 void IOC7 (void)
{
  TFLG1 = TFLG1_C7F_MASK; //Ack interrupt
  TC7 = TC7 + 26875; //Rearm for next event
  SWL_ToggleLEDs(eYellow); //Toggle the Yellow LED
}

//All Port J Interrupts share the same handler
interrupt VectorNumber_Vportj void IntJ (void)
{
  //We need to figure out what caused the interrupt
  if (PIFJ_PIFJ0) //It was pin 0
  {
    //Increment count once per press
    count++;
    PIFJ = PIFJ_PIFJ0_MASK; //Ack by clearing THAT BIT ONLY
    //On keypress events, I don't re-enable interrupts
    //until the handler is done to hopefully reduce extra
    //bounce events. Other ways: (1) add a delay, but that's
    //to be avoided in interrupt handlers, which must be fast;
    //(2) decline to process a new event until a number of ticks
    //have passed (you can get the current tick count from TCNT)
  }

  if (PIFJ_PIFJ1) // It was pin 1
  {
    //(Un)Pause the system
    if (paused) // we're paused, so unpause
    {
      //Enable our two timer interrupts
       TIE_C0I = 1; 
       TIE_C7I = 1;
       paused = 0;
    }
    else // we weren't already paused, so let's pause
    {
      //Disable our two timer interrupts
       TIE_C0I = 0; 
       TIE_C7I = 0;
       paused = 1;
    }
  PIFJ = PIFJ_PIFJ1_MASK; //Ack by clearing THAT BIT ONLY
  }
}