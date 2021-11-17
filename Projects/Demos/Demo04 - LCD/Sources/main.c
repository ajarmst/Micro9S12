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

#include <stdlib.h>
#include <stdio.h>
#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */
#include "pll.h" /* Adjust clock speed */
#include "swled.h"
#include "timer.h"
#include "segs.h"
#include "lcd.h"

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
  char szBuffer[256]; // Scratch buffer for sending strings to LCD
  // main entry point
  _DISABLE_COP();
  EnableInterrupts;

  /////////////////////////////////////////////////////////////////////////////
  // one-time initializations
  /////////////////////////////////////////////////////////////////////////////

  PLL_To20MHz();
  SWL_Init();
  TMR_Init(eTMR_Prescale_128, 0, 0, eTMR_Pin_Toggle);
  SEG_Init();
  LCD_Init_Simon();

  /////////////////////////////////////////////////////////////////////////////
  // main program loop
  /////////////////////////////////////////////////////////////////////////////

  SWL_ToggleLEDs(eRed | eYellow | eGreen);
  TMR_Sleep(1000);
  //Turn on das blinkencursor
  LCD_DispControl(42,13);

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
    if (SWL_GetSwitches())
      {
        //Left is clear, Middle is animate
        switch(SWL_GetSwitchesDelay(100))
          {
          case eLeft:
              SEG_ClearAll();
            break;
          case eMiddle:
            stateD = SEG_AnimateDigit(0,SEG_Snake,stateD,0);
            break;
          case eRight:
            stateA = SEG_AnimateAll(SEG_All_ClockWise, stateA,0);
            break;
          case eMiddle | eLeft: //Both buttons simultaneously
            counter = 0;
            //LCD_Shift(1,20,1000);
            break;
          case eUp:
            LCD_StringRC(0,0,"I'm not a bomb!");
            LCD_StringRC(1,0,"Just a harmless science project!");
            break;
          case eDown:
            sprintf(szBuffer,"%s: %6d","Counter",counter); //Create string from format
            LCD_StringRC(3,2,szBuffer);
            break;
          case eUp | eDown:
            LCD_Clear();
            break;
          case eMiddle | eRight:
            //LCD_Shift(0,20,1000);
            break;
          }
      }
    else
      { //Update display with count
        // Use LEDs to display 3 lsb on count
        SWL_SetLEDs(counter % 8);
        if (!(counter % 8)){
          LCD_AddrRC(0,0); //Top left
          LCD_Data('0' + (counter/8)%10); //ASCII offset trick.
        }
        SEG_16H(counter,0);
        SEG_16D(counter++,1);
      }
  }
}

/////////////////////////////////////////////////////////////////////////////
// Functions
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Interrupt Service Routines
/////////////////////////////////////////////////////////////////////////////
