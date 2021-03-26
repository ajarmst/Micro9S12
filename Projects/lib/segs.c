#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */

#include "segs.h"
#include "timer.h"

/////////////////////////////////////////////////////////////////////////////
// Globals and Constants
/////////////////////////////////////////////////////////////////////////////

//For doing spinners.  First value is count of remaining values.
const int SEGS_Clockwise[] = {7,64,32,16,1,8,2};
const int SEGS_Widdershins[] = {7,64,2,8,1,16,32};
const int SEGS_Snake[] = {8,64,32,4,8,1,16,4,2};

/////////////////////////////////////////////////////////////////////////////
// Function Implementations
/////////////////////////////////////////////////////////////////////////////

// setup ports to speak with 7-segs
void SEGS_Init (void)
{
  PORTA |= 0x03; // Set Port Pins high (write pin should idle high)
  DDRA |= 0x03; //Configure as output
  DDRB |= 0xFF; //Configure as output
}

// show HEX decoding (changes all of display to HEX, w/wo dp)
void SEGS_Normal (byte Addr, byte Value, eSEGS_DPOption dp)
{
  Addr &= 0x07; //Trim addr to three bits
  //Add remainder of command: A,Normal,Decode,Hex,No data
  Addr |= 0b01011000;
  // Turn on decimal point?
  if (dp) Value &= (~0x80);
  else Value |= 0x80;

  // Put command in
  PORTB = Addr;
  SEGS_MH;
  SEGS_WLATCH;

  //Put data in
  PORTB = Value;
  SEGS_ML;
  SEGS_WLATCH;
}

// control segs manually
void SEGS_Custom (byte Addr, byte Value, eSEGS_DPOption dp)
{
  //Basically the same as above, but no decode.
  Addr &= 0x07; //Trim addr to three bits
  //Add remainder of command: A,Normal,no Decode,Hex,No data
  Addr |= 0b01111000;
   // Turn on decimal point?
  if (dp) Value &= (~0x80);
  else Value |= 0x80;

  // Put command in
  PORTB = Addr;
  SEGS_MH;
  SEGS_WLATCH;

  //Put data in
  PORTB = Value;
  SEGS_ML;
  SEGS_WLATCH;

}

// go code B (changes all of display to code b)
void SEGS_CodeB (byte Addr, byte Value)
{
  //Basically the same as above, but code B.
  Addr &= 0x07; //Trim addr to three bits
  //Add remainder of command: B,Normal,Decode,Hex,No data
  Addr |= 0b01010000;

  // Put command in
  PORTB = Addr;
  SEGS_MH;
  SEGS_WLATCH;

  //Put data in
  PORTB = Value;
  SEGS_ML;
  SEGS_WLATCH;
}

// show a 16-bit value on the upper or lower display
void SEGS_16H (uint Value, byte Line)
{     
  int i = 0; // Loop counter
  //Discard digits to the left of the first four
  Value &= 0xFFFF;
  //Write em
  for(i = 0; i < 4; ++i)
    SEGS_Normal(i + (Line?4:0),//Address
                (Value&(0xF << (4*(3-i))))>>(4*(3-i)), //Value
                0); //Decimal point
}

// show a decimal value on the first or second line of the 7-segs
void SEGS_16D (uint Value, byte Line)
{                    
  int i = 0; // Loop counter
  // I really want to avoid using pow(), and this allows shifting
  const int placeval[] = {1000,100,10,1};
  // Discard decimal digits to left of 9999
    Value %= 10000;

    for(i = 0; i < 4; ++i)
      {
        SEGS_Normal(i + (Line?4:0),
                    Value/placeval[i], 0);
        Value %= placeval[i];
      }
}

// show the 8-bit value starting on the digit as addr (0-6)
void SEGS_8 (byte Addr, byte Value)
{

}

// clear the display
void SEGS_Clear(void)
{         
  int i = 0; // Loop counter
  for(i = 0; i < 8; ++i)
    SEGS_Custom(i,0,0);
}


      // say 'help' as best the 7-segs can show
void SEGS_SayHelp (void)
{

}

// say Err# where # is a hex value
void SEGS_Error (int errNo)
{

}

// Segment animation. Wait the specifed delay, then change the addressed
// digit to the next state, as defined by the array passed in.  Returns
// value for next state.
int SEGS_Animate(byte Addr, int pattern[], int state, uint delayms)
{
  //The array we got has the various segment values, 
  //preceded (in position [0]) the count of symbols
  //0 index is a special case.
  
  //Rationalize the state to a valid number
  state %= pattern[0] + 1; //Pattern[0] is the number of steps in the animation
  if(!state) state = 1;
  //Delay?
  if (delayms) TMR_Sleep(delayms);
  //Put the relevant symbol into the specified address
  SEGS_Custom(Addr,pattern[state],0);
  return ++state;
}
