#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */

#include "pll.h"
#include "timer.h"

/////////////////////////////////////////////////////////////////////////////
// Library Variables
/////////////////////////////////////////////////////////////////////////////
long gTMR_Prescale = eTMR_Invalid;

/////////////////////////////////////////////////////////////////////////////
// Constants (Macros are defined in the header)
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Function Implementations
/////////////////////////////////////////////////////////////////////////////

// Initialize timer with an initial event. Uses precision timer prescaler.
int TMR_Init(int channel, char prescale, unsigned int count,
             int enableInt, int pinAction);
{
  // Sanity check
  if (channel < 0 || channel > 7)
    return eTMR_Invalid;
  if (pinAction < 0 || pinAction > 3)
    return eTMR_Invalid;

  // Enable timer
  TSCR1_TEN = 1;

  // Enable precision timer
  TSCR1_PRNT = 1;

  // Set prescale;
  PTPSR = prescale - 1;

  // Enable channel
  TIOS |= 1 << channel;

  // Enable interrupts?
  if (enableInt)
    TIE_C0I |= 1 << channel;

  // Set up pinaction
  if (channel < 4)
  {
    TCTL2 |= (pinAction & 0b00000001) << channel * 2;
    TCTL2 |= ((pinAction & 0b00000010) ? 1 : 0) << (channel * 2 + 1);
  }
  else
  {
    TCTL1 |= (pinAction & 0b00000001) << (channel - 4) * 2;
    TCTL1 |= ((pinAction & 0b00000010) ? 1 : 0) << ((channel - 4) * 2 + 1);
  }

  // Clear any outstanding flag on channel
  TFLG1 |= 1 << channel;

  // Launch event trigger
  switch (channel)
  {
  case 0:
    TC0 = TCNT + count;
    break;
  case 1:
    TC1 = TCNT + count;
    break;
  case 2:
    TC2 = TCNT + count;
    break;
  case 3:
    TC3 = TCNT + count;
    break;
  case 4:
    TC4 = TCNT + count;
    break;
  case 5:
    TC5 = TCNT + count;
    break;
  case 6:
    TC6 = TCNT + count;
    break;
  case 7:
    TC7 = TCNT + count;
    break;
  }

  // Global variable that lets me check my prescale setting
  gTMR_Prescale = prescale;

  return eTMR_Success;
}

//

// Busy wait on channel 6 for a specified number of ms
// TODO: Check if this will work with timer interrupts enabled
// TODO: If not, modify to detect whether they are enabled and manage
int TMR_Sleep(unsigned int ms)
{
  // This routines uses system globals to detect the current
  // bus speed and timer prescaler to calculate
  long tickCount = 0;       // number of ticks on current settings for specified time
  double tickDuration = 0;  // number of ms in one tick.
  long fullCycles = 0;      // number of full cycles of the 16 bit counter
  long remainingCycles = 0; // Remainder (<65536) tick counts needed
  long l = 0;               // Loop counter

  // Added to speed up the case of a zero delay
  if (!ms)
    return eTMR_Success;

  // Sanity check
  if (gPLL_CurrentBusSpeed < 0) // PLL not set up yet
    return eTMR_Invalid;

  // Check if the timer has been set up.  If not, call TMR_Init
  // for Channel 6, Just choosing some convenient settings.
  if (gTMR_Prescale < 0)
    TMR_Init(6, gPLL_CurrentBusSpeed, 0, 0, eTMR_Pin_Disco);

  // Ok how many ticks according to current settings?
  // One bus cycle takes 1/bus speed seconds
  // it takes prescale bus cycles per tick.
  // therefore, 1 tick is 2^prescale/bus freq seconds.

  // We're going to operate in ms, though, so 1 tick will be
  // 1000 * 2^prescale/bus freq  ms.

  // lets calculate it. (nb: left shift in binary is the same
  //  as multiplying by two, so we use it for powers of two)

  tickDuration = 1000.0 * gTMR_Prescale / gPLL_CurrentBusSpeed;

  tickCount = (long)(ms / tickDuration);

  // Recall that our counters are only 16 bits, so the
  // maximum number of ticks is 65,536 (2^16)

  // we can deal with this by splitting our value into a number
  // of 65,535 full cycles and a remainder;

  fullCycles = tickCount / 65536;
  remainingCycles = tickCount % 65536;

  // Set up timer on channel 6;
  TIOS |= 0b01000000;
  // No changes to output pins
  TCTL1_OL6 = 0; // Change to one for toggling on pin17 (troubleshoot)
  TCTL1_OM6 = 0;

  // Time to start our busy waiting

  // Do full cycles
  for (l = 0; l < fullCycles; ++l)
  {
    // Clear Flag for ch 6
    TFLG1 |= 1 << 6;
    // set full duration timer
    TC6 = TCNT - 1; // Count to one less than current value
    while (!TFLG1_C6F); // Busy wait
  }

  // Do remainder

  // Clear Flag for ch 6
  TFLG1 |= 0b01000000;
  // set remaining duration timer
  TC6 = TCNT + remainingCycles;
  while (!TFLG1_C6F); // Busy wait

  // All done
  return eTMR_Success;
}
