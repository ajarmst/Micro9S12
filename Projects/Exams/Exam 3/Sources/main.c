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
  int barlength = 0;
  uint counter = 0;
  int frozen = 0;

  double ratio = 0;
  char szBuffer[256] = {0}; // Scratch buffer for sending strings to LCD
  char szBar[256] = {0};
  // main entry point
  _DISABLE_COP();
  EnableInterrupts;

  /////////////////////////////////////////////////////////////////////////////
  // one-time initializations
  /////////////////////////////////////////////////////////////////////////////

  PLL_To20MHz();
  SWL_Init();
  TMR_Init(eTMR_Prescale_32, 0, 0, eTMR_Pin_Toggle);
  SEG_Init();
  LCD_Init_Simon();

  LCD_StringRC(0,9,"A Armstrong");
  // clear pending flag (may or may not be set)
  TFLG1 = 1;

  // arm for event, now + 2.5ms
  TC0 = (uint)(TCNT + (int)(625*2.5)); //15625;

  // done! timer is armed to go off on chan0 100ms from now!
  /////////////////////////////////////////////////////////////////////////////
  // main program loop
  /////////////////////////////////////////////////////////////////////////////

  for (;;) {
    // wait for TC0 event
    while (!TFLG1_C0F); // this bit goes to 1  when flag triggers

    // clear pending OC0 flag  (so the while loop above resets)
    TFLG1 = 1;
    // rearm for another 2.5 ms
    TC0 = TC0 + (int)(625*2.5);

    SWL_SetLEDs(eYellow);
    if (counter == 0 || counter > 9999){
      counter = 0;
      LCD_StringRC(1,0,"Ratio: ");
    }


    SEG_16D(counter, 0);

    ratio = counter/9999.0;
    sprintf(szBuffer,"%4.2f", ratio);
    LCD_StringRC(1, 7, szBuffer);
    barlength = (int)(ratio*20);
    LCD_AddrRC(3,0);
    for (i = 0; i < barlength ; ++i)
      LCD_Data(0xFF);
    while(i++ < 20)
      LCD_Data(' ');
    if (!frozen) counter++;


    //Switch handler

    switch(SWL_GetSwitches())
      {
        //Two buttons simultaneously **preempts single button handlers
        /* case eMiddle | eLeft: */
        /*   break; */
        /* case eMiddle | eRight: */
        /*   break; */
        /* case eUp | eDown: */
        /*   break; */
      case eLeft:
        frozen = 1;
        counter = 0;
        break;
        /* case eMiddle: */
        /*   break; */
      case eRight:
        frozen = 1;
        counter = 9999;
        break;
        /* case eUp: */
        /*   break; */
        /* case eDown: */
        /*   break; */
      default:
        frozen = 0;
      }
    SWL_SetLEDs(0);
  }
}

/////////////////////////////////////////////////////////////////////////////
// Functions
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Interrupt Service Routines
/////////////////////////////////////////////////////////////////////////////
