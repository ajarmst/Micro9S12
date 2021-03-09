/////////////////////////////////////////////////////////////////////////////
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:       Functions associated with the use of on-chip timers.
// Revision History
//      Created:  27 Feb 2021
//      Rev. 01: Initial implementation for first demo.
/////////////////////////////////////////////////////////////////////////////
#pragma once
#ifndef TIMERH
#define TIMERH


#include <hidef.h>      /* common defines and macros */

/////////////////////////////////////////////////////////////////////////////
// Timer Types
/////////////////////////////////////////////////////////////////////////////

typedef unsigned int uint;
// not specifically useful, but documents code a little better
typedef enum Timer_Prescale
{
  Timer_Prescale_1 = 0,
  Timer_Prescale_2 = 1,
  Timer_Prescale_4 = 2,
  Timer_Prescale_8 = 3,
  Timer_Prescale_16 = 4,
  Timer_Prescale_32 = 5,
  Timer_Prescale_64 = 6,
  Timer_Prescale_128 = 7
} Timer_Prescale;

// actions pins can take on compare event
typedef enum Timer_PinAction
{
  Timer_Pin_Disco = 0,
  Timer_Pin_Toggle = 1,
  Timer_Pin_Clear = 2,
  Timer_Pin_Set = 3
} Timer_PinAction;

/////////////////////////////////////////////////////////////////////////////
// Timer Function Prototypes
/////////////////////////////////////////////////////////////////////////////

// timer general (uses OC0)
// prescale value as 2^N (0 - 7 as argument = bus / (1 to 128)) in general,
// In general, 7 would be used (div by 128)
//  now uses enum, so division value is readily documented
// uiOffset is initial offset from TCNT (first event time)
// enableInt is flag for enabling interrupts on OC0
// pin action is action pin should take on event
void Timer_Init (unsigned long ulBusClock, Timer_Prescale prescale,
              unsigned int uiOffset, int enableInt, Timer_PinAction pinAction);

// blocking delay for x ms - requires previous InitTimer call
// calculates values required to generate 1ms delay (may not be perfectly accurate)
//  then loops ms times
// return error code (-1) on error
// uses OC6, no pin action for timing
int Timer_Sleep (unsigned int ms);


/////////////////////////////////////////////////////////////////////////////
// Helper Functions
/////////////////////////////////////////////////////////////////////////////

#endif
