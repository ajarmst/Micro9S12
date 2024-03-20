/////////////////////////////////////////////////////////////////////////////
// HC12 Program:  PWM Demo
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:       Demo of using PWM to control the Tricolour LED.
// Date:          Nov 2023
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

/////////////////////////////////////////////////////////////////////////////
// Local Prototypes
/////////////////////////////////////////////////////////////////////////////

//Enum to map PWM channels to Tricolour LED elements
typedef enum ColourChannel {
  chanBlue = 0,
  chanGreen = 1,
  chanRed = 4
} ColourChannel;

void CheckButtons(void); //Function to see if a button is being pressed
void DisplayChannel(void); //Function to show the current channel and duty on 7segs
void IncrementColour(void); //Function to Increase brightness of current channel
void DecrementColour(void); //Function to Decrease brightness of current channel

/////////////////////////////////////////////////////////////////////////////
// Global Variables
/////////////////////////////////////////////////////////////////////////////

//Which colour am I currently controlling?
volatile ColourChannel colChan = chanBlue;

/////////////////////////////////////////////////////////////////////////////
// Constants
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Main Entry
/////////////////////////////////////////////////////////////////////////////

void main(void)
{
  // Variables
 
  _DISABLE_COP();        // No watchdog

  /////////////////////////////////////////////////////////////////////////////
  // One-Time Initializations
  /////////////////////////////////////////////////////////////////////////////
  PLL_To20MHz();                         // Configure the main clock to 20 MHz (implications for timers)
  SWL_Init();                            // Standard initialization for switches and LEDs
  SEG_Init();                            // Standard initializaton for 7-seg displays
  RTI_Init();                            // Initialize RTI timer

  // Set up my two Port J buttons to call my increment and decrement functions
  // My libraries allow me to just assign a function to each button, similar
  // to what you've already seen for the RTI.

  PTJ_InitButton(ePTJ_Btn0, ePTJ_Rising, IncrementColour);
  PTJ_InitButton(ePTJ_Btn1, ePTJ_Rising, DecrementColour);

  // This demonstration uses the Tricolour LED to generate colours in response to 
  // user inputs.  Recall that, on our board, the PWM module is connected to the 
  // tricolour LED as follows:
  // PWM0 --> Blue
  // PWM1 --> Green
  // PWM4 --> Red
  // All three channels use Clock A or SA.

  // The internet tells me that humans can percieve LED flicker at anything below 100 Hz
  // or so, so as long as my PWM frequency is above that, the light will be percieved
  // as steady, so I can use the duty cycle to control percieved brightness (0% is off,
  // 100% is full brightness).

  // Configure Clock A for a tick period of 10 uSec.  That corresponds to a /200 divider
  // on our bus clock of 20 MHz.  I'm going to accomplish that by setting Clock A's prescaler
  // to /4, and the SA scaler to a further /50.

  //NB: This is *not* the period of the PWM signal: it is the smallest change in duty that is
  //possible.

  PWMPRCLK = 0b00000010; //Clock prescaler select: B is /1, A is /4
  PWMCLK |= PWMCLK_PCLK0_MASK | PWMCLK_PCLK1_MASK | PWMCLK_PCLK4; // Channels 0,1,4 to use SA
  PWMSCLA = 25; //Divide by 50 (NB: the divider is twice the value of this register.)

  // A period of 100 ticks is nice for using a percentage duty cycle.  That will give a PWM
  // period of 100*10 uSec = 1 mSec (1 kHz), which should be percieved without flicker.
  // Another way to go would be to use the full scale period of 255, which would allow
  // us to directly use Hex HTML color codes (i.e. Khaki is #F0E68C or 240,230,140 rgb.)
  // There is a useful list of some colours as part of the Adafruit tricolour LED library
  // (https://docs.circuitpython.org/projects/led-animation/en/latest/api.html#adafruit-led-animation-color)

  PWMPER0 = PWMPER1 = PWMPER4 = 100; //Set all three channels to a period of 100 ticks

  // I'll use a polarity where the duty part of the cycle is 1 (5 v) for all three:
  PWMPOL |= PWMPOL_PPOL0_MASK | PWMPOL_PPOL1_MASK | PWMPOL_PPOL4_MASK;

  // And we'll start with an initial duty cycle of 50% on all three channels

  PWMDTY0 = PWMDTY1 = PWMDTY4 = 50; //Set all three channels to a duty of 50 ticks

  // Finally, enable my three PWM channels

  PWME |= PWME_PWME0_MASK | PWME_PWME1_MASK | PWME_PWME4_MASK;

 
  //Now that I'm set up, start checking the buttons.  I'm going to use my RTI to determine the intervals
  RTI_RegisterEvent(0, CheckButtons, 100); //Check buttons 10 times per second

  //Regularly display the currrent channel and duty on the 7Segs
  RTI_RegisterEvent(1, DisplayChannel, 250);


  /////////////////////////////////////////////////////////////////////////////
  // Main Program Loop
  /////////////////////////////////////////////////////////////////////////////

  EnableInterrupts; // Ensure our board will respond to interrupt signals.
  for (;;)
  {
    //Nothing to do
    asm wai;
  }
}
/////////////////////////////////////////////////////////////////////////////
// Functions
/////////////////////////////////////////////////////////////////////////////
//Used by RTI to get events since last read, calculate frequency, display.

//Function to Increase brightness of current channel (assigned to PJ0)
void IncrementColour(void)
{
  // Increase the duty of the channel by 10%
  // I handle wrapping from 100 -> 0 using modulus
  switch(colChan)
  {
    case chanBlue:
      PWMDTY0 = (PWMDTY0 + 10) % 100;  
    break;
    case chanGreen:
      PWMDTY1 = (PWMDTY1 + 10) % 100;  
    break;
    case chanRed:
      PWMDTY4 = (PWMDTY4 + 10) % 100;  
  }
}

 //Function to Decrease brightness of current channel (assigned to PJ1)
void DecrementColour(void)
{
  // Decrease the duty of the channel by 10%
  // I handle wrapping from 100 -> 100 using modulus
  switch(colChan)
  {
    case chanBlue:
      PWMDTY0 = (PWMDTY0 - 10) % 100;  
    break;
    case chanGreen:
      PWMDTY1 = (PWMDTY1 - 10) % 100;  
    break;
    case chanRed:
      PWMDTY4 = (PWMDTY4 - 10) % 100;  
  }
}

// Function to check the buttons, and change current colour if needed
// this will be periodically run by the RTI (it has to be frequent)
// enough that we don't miss presses.  10 times per second is usually good
// (implies that a button press < 100 msec long might not get noticed.)
void CheckButtons(void)
{
  uint buttonState = 0;
  
  // Get current state 
  buttonState = SWL_GetSwitches();

  // Set current colour channel to corresponding button press
  // Note: if multiple buttons are pressed, the one later in
  // the list will dominate.
  if (buttonState & eLeft) colChan = chanRed;
  if (buttonState & eMiddle) colChan = chanGreen;
  if (buttonState & eRight) colChan = chanBlue;
}

// Display the currently selected channel (0,1 or 4 for Blue,Green,Red)
// on the top 7Segs and current duty for that channel on bottom
void DisplayChannel(void)
{
  SEG_16D(colChan,0);
  switch(colChan)
  {
    case chanBlue:
      SEG_16D(PWMDTY0,1);  
    break;
    case chanGreen:
      SEG_16D(PWMDTY1,1); 
    break;
    case chanRed:
      SEG_16D(PWMDTY4,1);
  }
}

/////////////////////////////////////////////////////////////////////////////
// Interrupt Service Routines
/////////////////////////////////////////////////////////////////////////////
