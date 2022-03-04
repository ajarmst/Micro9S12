/////////////////////////////////////////////////////////////////////////////
// Basic HC9S12 Output Compare Timer Functionality
/////////////////////////////////////////////////////////////////////////////

#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */

#include "pll.h"
#include "swled.h"

void Wait10ms(); //Wait for 10 ms using ch 0
int DebouncedButtonState(eSWLSwitch butt); //Return state of switch consistent over 10ms


/////////////////////////////////////////////////////////////////////////////
// Main Entry
/////////////////////////////////////////////////////////////////////////////
void main(void)
{
  int LastButtonState = 0; //0 for up, 1 for down
  int CurrentButtonState = 0; //0 for up, 1 for down

  // main entry point - these two lines must appear first
  _DISABLE_COP();
  EnableInterrupts;
  
  /////////////////////////////////////////////////////////////////////////////
  // one-time initializations
  /////////////////////////////////////////////////////////////////////////////
  PLL_To20MHz();
  (void) SWLInit();

  //Initialize Timer.  OC0
  // Turn the thing on
  TSCR1 = 0b10000000; //TSCR1_TEN is bit 7.  Turn it on. 7.3.2.6
  // Set Prescale of 128
  TSCR2 = 7; //0b00000111;  //Timer rate = BUSSPD/2^7 = 20 MHz/128 = 156.25 KHz (6.4 us tick) 
  // Use channel 0 OC
  TIOS |= 0b00000001; //1
  // Toggle the pin for channel 0 (pin 9)
  TCTL2 = 0b0000001;

  //Timer for OC0 is currently set up. Let's use it.
  // 1 - Clear any pending flags
  TFLG1 = 1; // Yes, 1 clears.  Not 0

  //Main loop
  for (;;)
  {
    CurrentButtonState = DebouncedButtonState(SWLMiddle);
    if (CurrentButtonState != LastButtonState)
    {
      //the button has changed!
      if(CurrentButtonState) // button is now down
        (void) SWLToggle(SWLAll); //Toggle all 3 LEDs

      //update Last state
      LastButtonState = CurrentButtonState;
    }
  } 
}

/////////////////////////////////////////////////////////////////////////////
// Functions
/////////////////////////////////////////////////////////////////////////////

//Assumes timer already set up
void Wait10ms() //Wait for 10 ms using ch 0
{
   //Clear pending flag on 0
  TFLG1 |= 0x00000001;
  //Arm for an event in 10 ms
  TC0 = TCNT + 156;// 10 ms / 6.4 us = 156
  while(!(TFLG1 & 0x00000001)); //Wait until it happens
  return;
}

int DebouncedButtonState(eSWLSwitch butt) //Return state of switch consistent over 10ms
{
  int firstState = 0;
  int secondState = 0;
  do
  {
    //Get current state
    firstState = SWLRead(butt);
    Wait10ms();
    secondState = SWLRead(butt);
  } while (firstState != secondState);
  return firstState;
}

/////////////////////////////////////////////////////////////////////////////
// Interrupt Service Routines
/////////////////////////////////////////////////////////////////////////////