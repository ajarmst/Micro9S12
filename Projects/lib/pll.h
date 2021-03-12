/////////////////////////////////////////////////////////////////////////////
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:       Functions associated with the use of on-chip timers.
// Revision History
//      Created:  27 Feb 2021
//      Rev. 01: Initial implementation for first demo.
/////////////////////////////////////////////////////////////////////////////
//#pragma once
#ifndef PLLH
#define PLLH

#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */

/////////////////////////////////////////////////////////////////////////////
// PLL Types
/////////////////////////////////////////////////////////////////////////////

//Short names for some types
typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned long ulong;

//Supported bus speed presets
typedef enum ePLL_Speed
  {
    ePLL_Speed_8MHz = 8,
    ePLL_Speed_20MHz = 20
  } ePLL_Speed;

//Result and error codes
typedef enum ePLL_Result
  {
    ePLL_Success = 0,
    ePLL_Error_UnsupportedSpeed = -1,
    ePLL_Error_UnableToDetermineSpeed = -2
  } ePLL_Result;

/////////////////////////////////////////////////////////////////////////////
// PLL Global Variables
/////////////////////////////////////////////////////////////////////////////

//Global variable containing current bus speed
long gPLL_CurrentBusSpeed = ePLL_Error_UnsupportedSpeed; //default to error state


/////////////////////////////////////////////////////////////////////////////
// PLL Function Prototypes
/////////////////////////////////////////////////////////////////////////////

// Set system to pre-defined speed
ePLL_Result PLL_SetBusSpeed(ePLL_Speed speed);

//Retrieves, calculates and returns current bus speed in Hz
long PLL_GetCurrentBusSPeed(void);

// Set System Bus to 20 MHz
void PLL_To20MHz(void);

/////////////////////////////////////////////////////////////////////////////
// Helper Functions
/////////////////////////////////////////////////////////////////////////////

#endif
