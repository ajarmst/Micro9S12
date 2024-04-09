/////////////////////////////////////////////////////////////////////////////
// HC12 Program:  Motor Control Demo
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:       Simple Demo of constant speed control on a DC motor with encoder
// Date:          Dec 2023
// Revision History :
/////////////////////////////////////////////////////////////////////////////

#include <stdio.h>      // For sprintf, etc
#include <ctype.h>      // For character utilities
#include <string.h>     // Various string utilities
#include <hidef.h>      // Common defines and macros
#include "derivative.h" // Derivative-specific definitions
#include "pll.h"        // Phase-locked loop clock control
#include "swled.h"      // GPIO switches and LEDs
#include "segs.h"       // 7-Segment Displays
#include "timer.h"      // Enhanced capture timer
#include "portj.h"      // Interrupt buttons
#include "pit.h"        // Periodic Interrupt timer
#include "rti.h"        // Realtime interrupts
#include "lcd.h"        // LCD Display
#include "sci.h"        // Serial communications interface (EIA/TIA-232)
#include "pwm.h"        // Drivers for the PWM module
#include "i2c.h"        // Carlos Estay's I2C Driver Libraries

/////////////////////////////////////////////////////////////////////////////
// Local Prototypes
/////////////////////////////////////////////////////////////////////////////

void ToggleYellow(void);
void RedOn(void);
void RedOff(void);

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
  /////////////////////////////////////////////////////////////////////////////
  // Variables
  /////////////////////////////////////////////////////////////////////////////

  /////////////////////////////////////////////////////////////////////////////
  // One-Time Initializations
  /////////////////////////////////////////////////////////////////////////////
  _DISABLE_COP();  // No watchdog
  PLL_To20MHz();   // Configure main clock to 20 MHz (implications for timers)
  RTI_Init();      // Initialize RTI timer (I use RTI everywhere, needs to be 1st)
  SWL_Init();      // Standard initialization for switches and LEDs
  SEG_Init();      // Standard initializaton for 7-seg displays
  EnableInterrupts; // Ensure our board will respond to interrupt signals.
  LCD_Init(); // My current LCD drivers need RTI and interrupts. //FIXME
  LCD_StringJustify(0,"Switch Demo",eLCD_Just_Center); //Top line, centered
  LCD_StringJustify(1,"-----------",eLCD_Just_Center); //Second line, centered

  /////////////////////////////////////////////////////////////////////////////
  // Main Program Loop
  /////////////////////////////////////////////////////////////////////////////

  //Test Button Server
  SWL_RegisterEvent(eRight,eUp,ToggleYellow);
  SWL_RegisterEvent(eLeft,eDown, ToggleYellow);
  SWL_RegisterEvent(eMiddle,eDown, RedOn);
  SWL_RegisterEvent(eMiddle,eUp, RedOff);

  for (;;)
  {
    asm WAI; //Wait for something interesting to happen
  }
}

/////////////////////////////////////////////////////////////////////////////
// Helper Functions (mostly RTI event handlers)
/////////////////////////////////////////////////////////////////////////////

void ToggleYellow(void)
{
  SWL_ToggleLEDs(eYellow);
}

void RedOn(void)
{
  SWL_SetLEDs(eRed);
}

void RedOff(void)
{
  SWL_ClearLEDs(eRed);
}
  

