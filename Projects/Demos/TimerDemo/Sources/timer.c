/////////////////////////////////////////////////////////////////////////////
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:       Switch and indicator LED library
// Revision History:
// Feb 2022 - Fork by aja for 1212
/////////////////////////////////////////////////////////////////////////////

#include "pll.h"
#include "timer.h"

///////////////////////////////////////////////////////////////
// Globals
///////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Library Prototypes
/////////////////////////////////////////////////////////////////////////////

// Inialize timer with prescale
// NB: WILL MODIFY CURRENT PRESCALER SETTINGS
int TMRInit (
      eTMRPrescale prescale, // enum specifying OC timer speed (busclock/2^n)
      eTMROC channel, // which OC timer channel to use (typically 0)
      unsigned int offset, // initial offset from TCNT (first event time) in ticks
      int enableInt, // flag for enabling interrupts
      eTMRPinAction pinAction) // action pin should take on event
{
  // Sanity check
  if(prescale < 0 || prescale > 7) return TMRInvalid;
  if(pinAction < 0 || pinAction > 3) return TMRInvalid;

  //Enable timer
  TSCR1_TEN = 1;

  //Set prescale;
  TSCR2 = prescale;

  //Set Channel On
  TIOS |= channel;

  //Enable interrupts?
  if (enableInt) TIE_C0I = 1;

  //Set up pinaction
   switch (channel)
  {
    case TMROC0:
      TCTL2_OL0 = pinAction & 0b00000001;
      TCTL2_OM0 = (pinAction & 0b00000010) ? 1 : 0;
      break;
    case TMROC1:
      TCTL2_OL1 = pinAction & 0b00000001;
      TCTL2_OM1 = (pinAction & 0b00000010) ? 1 : 0;
      break;
    case TMROC2:
      TCTL2_OL2 = pinAction & 0b00000001;
      TCTL2_OM2 = (pinAction & 0b00000010) ? 1 : 0;
      break;
    case TMROC3:
      TCTL2_OL3 = pinAction & 0b00000001;
      TCTL2_OM3 = (pinAction & 0b00000010) ? 1 : 0;
      break;
    case TMROC4:
      TCTL2_OL4 = pinAction & 0b00000001;
      TCTL2_OM4 = (pinAction & 0b00000010) ? 1 : 0;
      break;
    case TMROC5:
      TCTL2_OL5 = pinAction & 0b00000001;
      TCTL2_OM5 = (pinAction & 0b00000010) ? 1 : 0;
      break;
    case TMROC6:
      TCTL2_OL6 = pinAction & 0b00000001;
      TCTL2_OM6 = (pinAction & 0b00000010) ? 1 : 0;
      break;
    case TMROC7:
      TCTL2_OL7 = pinAction & 0b00000001;
      TCTL2_OM7 = (pinAction & 0b00000010) ? 1 : 0;
      break;
    default: //Yeah, that's not a valid channel
      return TMROutOfRange;
  }

  //Clear any outstanding flag on channel by writing a 1
  TFLG1 |= channel;

  //Launch event trigger
  switch (channel)
  {
    case TMROC0:
      TC0 = TCNT + offset; break;
    case TMROC1:
      TC1 = TCNT + offset; break;
    case TMROC2:
      TC2 = TCNT + offset; break;
    case TMROC3:
      TC3 = TCNT + offset; break;
    case TMROC4:
      TC4 = TCNT + offset; break;
    case TMROC5:
      TC5 = TCNT + offset; break;
    case TMROC6:
      TC6 = TCNT + offset; break;
    case TMROC7:
      TC7 = TCNT + offset; break;
    default: //Yeah, that's not a valid channel
      return TMROutOfRange;
  }
  return TMRSuccess;
}

// Configure a timer event 
// return >0 == offset for next event with the same duration
// Leverages above for initialization
// NB: WILL MODIFY CURRENT PRESCALER SETTINGS
unsigned int TMRInitms (
      unsigned int busClock, // current bus clock speed in MHz (typically 8 or 20)
      eTMROC channel, // which OC timer channel to use (typically 0)
      unsigned int duration, // requested delay in ms
      int enableInt,              // enable interrupts?
      eTMRPinAction pinAction) // action pin should take on event
{

}

// Blocking delay for x ms - REQUIRES PRE-INITIALIZATION FROM ONE OF THE ABOVE
// Calculates delays based on current prescaler and bus settings
// return error code (-1) on error
// uses OC6, no pin action for timing
// leverages TMRInitms above
int TMRSleep (
      unsigned int duration) // Duration in ms
{

}


/////////////////////////////////////////////////////////////////////////////
// Hidden Helpers (local to implementation only)
/////////////////////////////////////////////////////////////////////////////



