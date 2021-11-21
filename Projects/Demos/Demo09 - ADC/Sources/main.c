/////////////////////////////////////////////////////////////////////////////
// HC12 Program:  Demo 8 - Serial Interrupts
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:       Demonstrates basic SCI operation using the DB-9 connector
//                using interrupts.
// Date:          25 Oct 2021
// Revision History :
/////////////////////////////////////////////////////////////////////////////

#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */

// other system includes or your includes go here
#include <string.h>
#include <math.h>
#include <stdio.h>
#include "pll.h"
#include "swled.h"
#include "segs.h"
#include "timer.h"
#include "lcd.h"

/////////////////////////////////////////////////////////////////////////////
// Local Prototypes
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Global Variables
/////////////////////////////////////////////////////////////////////////////

// Buffer for current ADC values (8 channels)
// volatile because it may get updated from outside
volatile uint ADVal[8] = {0};

//String buffer
char szBuffer[256] = {0};

//Constant with our Vref
const float kVref = 5.115;

/////////////////////////////////////////////////////////////////////////////
// Constants
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Main Entry
/////////////////////////////////////////////////////////////////////////////

int main(void)
{
  unsigned int i = 0; //Counter for main loop
  _DISABLE_COP();
  EnableInterrupts; // Ensure our board will respond to interrupt signals.

  /////////////////////////////////////////////////////////////////////////////
  // One-Time Initializations
  /////////////////////////////////////////////////////////////////////////////
  PLL_To20MHz(); // Configure the main clock to 20 MHz (implications for
                 // timers)
  SWL_Init();    // Standard initialization for switches and LEDs
  SEG_Init();    // Standard initialization for 7-segment displays
  LCD_Init_Simon();    // Standard initialization for LCD

//Configure ADC (using code from old notes)
DDR1AD0 = 0b00000000; //All channels input
ATD0DIEN = 0b00000000; //All channels analog

ATD0CTL2 = 0b11100010; //Enable intrpt, no ext trigr, on, fast, cont in wai
//Quick 50 mikes busy wait to allow ADC to power up
asm LDX #134;
asm DBNE X,*;

ATD0CTL3 = 0b00000010; //8 conversions per sequence, continue b4 freeze
ATD0CTL4 = 0b00100110; //div. 14 clock -> 7 mikes per sample (56 / set)
ATD0CTL5 = 0b10110000; //fill from bottom, sample all 8, continuous, right just

  /////////////////////////////////////////////////////////////////////////////
  // Main Program Loop
  /////////////////////////////////////////////////////////////////////////////

  for (i=0;;++i) //Loop forever but keep track of how many loops in i 
  {
    SEG_16D(ADVal[0],0); 
    //Only update the LCD every 1000 loops
    if(!(i%1000)) {
        (void) sprintf(szBuffer,"%6.2f V", (ADVal[0] / 1024.0) * kVref);
        LCD_StringRC(0,0,szBuffer);
    }
  }
}
/////////////////////////////////////////////////////////////////////////////
// Functions
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Interrupt Service Routines
/////////////////////////////////////////////////////////////////////////////

interrupt VectorNumber_Vatd0 void INT_AD0 (void) 
{ 
  ADVal[0] = ATD0DR0; 
}
