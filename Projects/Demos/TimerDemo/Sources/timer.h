/////////////////////////////////////////////////////////////////////////////
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:       Switch and indicator LED library
// Revision History:
// Feb 2022 - Fork by aja for 1212
/////////////////////////////////////////////////////////////////////////////

// Prescaler Constants
typedef enum eTMRPrescale
{
  TMRPrescale1 = 0b000,
  TMRPrescale2 = 0b001,
  TMRPrescale4 = 0b010,
  TMRPrescale8 = 0b011,
  TMRPrescale16 = 0b100,
  TMRPrescale32 = 0b101,
  TMRPrescale64 = 0b110,
  TMRPrescale128 = 0b111
} eTMRPrescale;

// Options for OC Pin Behaviour
typedef enum eTMRPinAction
{
  TMRPinDisco = 0b00,
  TMRPinToggle = 0b01,
  TMRPinClear = 0b10,
  TMRPinSet = 0b11
} eTMRPinAction;

// Identifiers for which OC channel is being used
typedef enum eTMROC
{
  TMROC0 = 0b00000001,
  TMROC1 = 0b00000010,
  TMROC2 = 0b00000100,
  TMROC3 = 0b00001000,
  TMROC4 = 0b00010000,
  TMROC5 = 0b00100000,
  TMROC6 = 0b01000000,
  TMROC7 = 0b10000000
} eTMROC;

// Errors and return values
typedef enum eTMRResult
  {
    TMRSuccess = 0,
    TMRGeneralError = -1,
    TMRInvalid = -2,
    TMROutOfRange = -3
  } eTMRResult;

///////////////////////////////////////////////////////////////
// Globals
///////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Library Prototypes
/////////////////////////////////////////////////////////////////////////////

// Inialize timer with prescale
// NB: WILL MODIFY CURRENT PRESCALER SETTINGS
int TMRInit (
      unsigned int busClock, // current bus clock speed in MHz (typically 8 or 20)
      eTMRPrescale prescale, // enum specifying OC timer speed (busclock/2^n)
      eTMROC channel, // which OC timer channel to use (typically 0)
      unsigned int offset, // initial offset from TCNT (first event time) in ticks
      int enableInt, // flag for enabling interrupts
      eTMRPinAction pinAction); // action pin should take on event

// Configure a timer event 
// return >0 == offset for next event with the same duration
// Leverages above for initialization
// NB: WILL MODIFY CURRENT PRESCALER SETTINGS
unsigned int TMRInitms (
      unsigned int busClock, // current bus clock speed in MHz (typically 8 or 20)
      eTMROC channel, // which OC timer channel to use (typically 0)
      unsigned int duration, // requested delay in ms
      int enableInt,              // enable interrupts?
      eTMRPinAction pinAction); // action pin should take on event

// Blocking delay for x ms - REQUIRES PRE-INITIALIZATION FROM ONE OF THE ABOVE
// Calculates delays based on current prescaler and bus settings
// return error code (-1) on error
// uses OC6, no pin action for timing
// leverages TMRInitms above
int TMRSleep (
      unsigned int duration); // Duration in ms


/////////////////////////////////////////////////////////////////////////////
// Hidden Helpers (local to implementation only)
/////////////////////////////////////////////////////////////////////////////



