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
  int i = 0;
  long counter = 0;
  long anicount = 0; //counter for animation
  int blank = 0; // Blank 7Segs
  long wait = 0; // counter for non-busy wait
  int rate = 300; //ticks per frame for animation
  int offset = 0; //number of characters offset for animation
  int oldoffset = -1;

  char szBuffer[256] = {0}; // Scratch buffer for sending strings to LCD
  char const szCourse[] = "CMPE2250";
  char const * p = 0; //Pointer for string copying

  // main entry point
  _DISABLE_COP();
  EnableInterrupts;

  /////////////////////////////////////////////////////////////////////////////
  // one-time initializations
  /////////////////////////////////////////////////////////////////////////////

  PLL_To20MHz();
  SWL_Init();
  (void) TMR_Init(eTMR_Prescale_32, 0, 0, eTMR_Pin_Toggle);
  SEG_Init();
  LCD_Init_Simon();

  LCD_StringRC(0,0,"AJ Armstrong");
  // clear pending flag (may or may not be set)
  TFLG1 = 1;

  // arm for event, now + 1.0ms
  TC0 = (uint)(TCNT + (int)(625*1.0)); //15625;

  // done! timer is armed to go off on chan0 100ms from now!
  /////////////////////////////////////////////////////////////////////////////
  // main program loop
  /////////////////////////////////////////////////////////////////////////////

  for (;;) {
    // wait for TC0 event
    while (!TFLG1_C0F); // this bit goes to 1  when flag triggers

    // clear pending OC0 flag  (so the while loop above resets)
    TFLG1 = 1;
    // rearm for another 1.0 ms
    TC0 = TC0 + (int)(625*1.0);

    //Warning! h4x0r code!  Try to figure it out.
    offset = (anicount++/rate)%24;
    offset = offset > 12 ? 24 - offset : offset;
    if (offset != oldoffset)
      { oldoffset = offset;
        strncpy(szBuffer,"                         ",20);
        p = szCourse;
        do
          {
            szBuffer[offset++] = *(p++);
          }
        while(*p); //Do while so final 0 doesn't copy
        szBuffer[20] = 0;  //Just in case
        LCD_StringRC(3,0,szBuffer);
      }

    if(blank)
      SEG_ClearAll();
    else {
          SEG_16D(counter++/1000, 0);
          SEG_Normal(7,(counter/100)%10,0);
    }
    //Switch handler

    switch(SWL_GetSwitches())
      {
        //Two buttons simultaneously **preempts single button handlers
      case eMiddle | eLeft:
        break;
      case eMiddle | eRight:
        break;
      case eUp | eDown:
        break;
      case eLeft:
        SWL_SetLEDs(eRed);
        break;
      case eMiddle:
        SWL_SetLEDs(eYellow);
        break;
      case eRight:
        SWL_SetLEDs(eGreen);
        break;
      case eUp:
        counter = 0;
        break;
      case eDown:
        if (wait == 0)
          wait = counter + 10;
        else if (wait > counter)
          blank = 1;
        break;
      default:
        wait = 0;
        blank = 0;
        SWL_ClearLEDs();

        break;
      }
  }
}
