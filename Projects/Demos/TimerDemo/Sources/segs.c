#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */

#include "segs.h"
#include "timer.h"

/////////////////////////////////////////////////////////////////////////////
// Globals and Constants
/////////////////////////////////////////////////////////////////////////////

//For doing spinners.  First value is count of remaining values.
const int SEG_Clockwise[] = {7,64,32,16,1,8,2};
const int SEG_Widdershins[] = {7,64,2,8,1,16,32};
const int SEG_Snake[] = {8,64,32,4,8,1,16,4,2};
const int SEG_All_ClockWise[] = {16, 0x00C0, 0x01C0, 0x02C0, 0x03C0,
  0x03A0, 0x0390, 0x07A0, 0x0790, 0x0781, 0x0681, 0x0581, 0x0481,
  0x0488, 0x0482, 0x0088, 0x0082};

/////////////////////////////////////////////////////////////////////////////
// Function Implementationsx
/////////////////////////////////////////////////////////////////////////////

// setup ports to speak with 7-segs
  void SEG_Init (void)
  {
    PORTA |= 0x03; // Set Port Pins high (write pin should idle high)
    DDRA |= 0x03; //Configure as output
    DDRB |= 0xFF; //Configure as output
    
    //Blank all 8 in case old state is latched
    SEG_ClearAll();
  }

// show HEX decoding (changes all of display to HEX, w/wo dp)
  void SEG_Normal (byte Addr, byte Value, eSEG_DPOption dp)
  {
    Addr &= 0x07; //Trim Addr to three bits
    //Add remainder of command: A,Normal,Decode,Hex,No data
    Addr |= 0b01011000;
    // Turn on decimal point?
    if (dp) Value &= (~0x80);
    else Value |= 0x80;

    // Put command in
    PORTB = Addr;
    SEG_MH;
    SEG_WLATCH;

    //Put data in
    PORTB = Value;
    SEG_ML;
    SEG_WLATCH;
  }

// control segs manually
void SEG_Custom (byte Addr, byte Value, eSEG_DPOption dp)
{
  //Basically the same as above, but no decode.
  Addr &= 0x07; //Trim Addr to three bits
  //Add remainder of command: A,Normal,no Decode,Hex,No data
  Addr |= 0b01111000;
  // Turn on decimal point?
  if (dp) Value &= (~0x80);
  else Value |= 0x80;

  // Put command in
  PORTB = Addr;
  SEG_MH;
  SEG_WLATCH;

  //Put data in
  PORTB = Value;
  SEG_ML;
  SEG_WLATCH;

}

// go code B (changes all of display to code b)
void SEG_CodeB (byte Addr, byte Value)
{
  //Basically the same as above, but code B.
  Addr &= 0x07; //Trim Addr to three bits
  //Add remainder of command: B,Normal,Decode,Hex,No data
  Addr |= 0b01010000;

  // Put command in
  PORTB = Addr;
  SEG_MH;
  SEG_WLATCH;

  //Put data in
  PORTB = Value;
  SEG_ML;
  SEG_WLATCH;
}

// show a 16-bit value on the upper or lower display
void SEG_16H (uint Value, byte Line)
{
  int i = 0; // Loop counter
  //Discard digits to the left of the first four
  Value &= 0xFFFF;
  //Write em
  for(i = 0; i < 4; ++i)
    SEG_Normal(i + (Line?4:0),//Address
                (Value&(0xF << (4*(3-i))))>>(4*(3-i)), //Value
                0); //Decimal point
}

// show a decimal value on the first or second line of the 7-segs
void SEG_16D (uint Value, byte Line)
{
  int i = 0; // Loop counter
  // I really want to avoid using pow(), and this allows shifting
  const int placeval[] = {1000,100,10,1};
  // Discard decimal digits to left of 9999
    Value %= 10000;

    for(i = 0; i < 4; ++i)
      {
        SEG_Normal(i + (Line?4:0),
                    Value/placeval[i], 0);
        Value %= placeval[i];
      }
}

// show the 8-bit value starting on the digit as Addr (0-6)     
//FIXME: Swap order of arguments of this
void SEG_8H (byte Addr, byte Value)
{
  //Valid Addr?
  if(Addr >= 6) return; //TODO: add error value returning.
  SEG_Normal(Addr, Value >> 4, 0);
  SEG_Normal(Addr + 1, Value & 0x0F, 0);
}

// show the 8-bit value starting on the digit as Addr (0-6) 
//FIXME: Swap order of arguments of this
void SEG_8D (byte Addr, byte Value)
{
  //Valid Addr?
  if(Addr >= 6) return; //TODO: add error value returning.
  Value %= 100; //Keep value under 100
  SEG_Normal(Addr, Value / 10, 0);
  SEG_Normal(Addr + 1, Value % 10, 0);

}
// clear the display
void SEG_ClearLine(byte Line)
{
  int i = 0; // Loop counter
  for(i = 0; i < 4; ++i)
    SEG_Custom(i + (Line?4:0),0,0);
}

void SEG_ClearAll()
{
  SEG_ClearLine(0);
  SEG_ClearLine(1);
}

// say 'help' as best the 7-segs can show using custom chars
// uses Code A, which affects both lines
void SEG_HelpB (byte Line)
{
  //Using b set; affects both lines
  SEG_CodeB(0 + (Line?4:0), 0xC);
  SEG_CodeB(1 + (Line?4:0), 0xB);
  SEG_CodeB(2 + (Line?4:0), 0xD);
  SEG_CodeB(3 + (Line?4:0), 0xE);
}

// say 'help' as best the 7-segs can show
// uses Code B, which affects both lines
void SEG_HelpA (byte Line)
{
  //Using b set; affects both lines
  SEG_Custom(0 + (Line?4:0), 0x3E, 0); //H
  SEG_Normal(1 + (Line?4:0), 0xE, 0); //E
  SEG_Custom(2 + (Line?4:0), 0x1E, 0); //L
  SEG_Custom(3 + (Line?4:0), 0x6E, 0); //P
}

// say Err# where # is a hex value
void SEG_Err (int errNo, byte Line)
{
  // I generally use negative ints when returning errors,
  //so display the absolute value plus a decimal pt if negative
  int dp = (errNo < 0)?0:1; // 0 means yes, decimal point
  errNo = (errNo < 0)? -errNo : errNo; //abs val
  SEG_Normal(0 + (Line?4:0), 0xE, 0); //E
  SEG_Custom(1 + (Line?4:0), 0xC, 0); //r
  SEG_Custom(2 + (Line?4:0), 0xC, 0); //r
  SEG_Normal(3 + (Line?4:0), errNo, dp); //Error Number
}

// Prints error message on top line, debug code (hex) on bottom.
void SEG_ErrDebug(int errNo, uint debugCode)
{
  SEG_Err(errNo, 0);
  SEG_16H(debugCode,1);
}

// Prints error message on top line, Help on
// bottom
void SEG_ErrHelp(int errNo)
{
  Segs_Err(errNo,0);
  Segs_HelpA(1);
}

// Segment animation. Wait the specifed delay, then change the addressed
// digit to the next state, as defined by the array passed in.  Returns
// value for next state.
int SEG_AnimateDigit(byte Addr, int pattern[], int state, uint delayms)
{
  //The array we got has the various segment values,
  //preceded (in position [0]) the count of symbols
  //0 index is a special case.

  //Rationalize the state to a valid number
  state %= (pattern[0] + 1); //Pattern[0] is the number of steps in the animation
  if(!state) state = 1;
  //Delay?
  if (delayms) TMR_Sleep(delayms);
  //Put the relevant symbol into the specified Address
  SEG_Custom(Addr, pattern[state],0);
  return ++state;
}

//Animate whole dispaly. Pattern entries are first nibble is Addr (0x0 to  0x7)
// Second Nibble is custom led pattern
int SEG_AnimateAll(int pattern[], int state, uint delayms)
{
  byte Addr = 0;
  byte value = 0;

  //See comments in previous function.
  state %= (pattern[0] + 1);
  if(!state) state = 1;

  //Clear the current digit
  Addr = (pattern[state] & 0x0700) >> 8;
  SEG_Custom(Addr, 0, 0);
  //Show next
  ++state;
  state %= (pattern[0] + 1);
  if(!state) state = 1;

  Addr = (pattern[state] & 0x0700) >> 8;
  value = (pattern[state] & 0x00FF);
  SEG_Custom(Addr, value, 0);
  if(delayms) TMR_Sleep(delayms);
  return state;
}
