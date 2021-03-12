//~///////////////////////////////////////////////////////////////////////////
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
typedef unsigned char byte;
typedef unsigned long ulong;

// not specifically useful, but documents code a little better
typedef enum eTMR_Prescale
  {
    eTMR_Prescale_1 = 0,
    eTMR_Prescale_2 = 1,
    eTMR_Prescale_4 = 2,
    eTMR_Prescale_8 = 3,
    eTMR_Prescale_16 = 4,
    eTMR_Prescale_32 = 5,
    eTMR_Prescale_64 = 6,
    eTMR_Prescale_128 = 7
  } eTMR_Prescale;

// actions pins can take on compare event
typedef enum eTMR_PinAction
  {
    eTMR_Pin_Disco = 0,
    eTMR_Pin_Toggle = 1,
    eTMR_Pin_Clear = 2,
    eTMR_Pin_Set = 3
  } eTMR_PinAction;

// Errors and return values
typedef enum eTMR_Result
  {
    eTMR_Success = 0,
    eTMR_GeneralError = -1,
    eTMR_Invalid = -2,
    eTMR_OutOfRange = -3
  } eTMR_Result;


/////////////////////////////////////////////////////////////////////////////
// Timer Globals
/////////////////////////////////////////////////////////////////////////////

// Current prescale value
int gTMR_Prescale = eTMR_Invalid;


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
void TMR_Init (TMR_Prescale prescale,
            unsigned int count, int enableInt, TMR_PinAction pinAction);

// blocking delay for x ms - requires previous InitTimer call
// calculates values required to generate 1ms delay (may not be perfectly accurate)
//  then loops ms times
// return error code (-1) on error
// uses OC6, no pin action for timing
int TMR_Sleep (unsigned int ms);


/////////////////////////////////////////////////////////////////////////////
// Helper Functions
/////////////////////////////////////////////////////////////////////////////

#endif
