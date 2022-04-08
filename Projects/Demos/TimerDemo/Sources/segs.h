//#pragma once
#ifndef SEGSH
#define SEGSH

/////////////////////////////////////////////////////////////////////////////
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        Simon Walker
// Details:       library for ICM7212A 7-segment display
// Revision History :
// Created : 12 Mar 2021
// 12 Mar 2021  - Initial implementation
//
// device connection
// PA0 - W*
// PA1 - MODE
// PB0-PB7 - IDO-ID7

// note - decode applies to entire device, not per segment
//  switching decode will flip the whole device contents
// note - even in no decode commands, the device will
//  briefly change to whatever coding is present in ID6
//  so this bit, while described as 'don't care' should
//  probably be kept high to maintain HEX decoding
//  -- only use code b bit for help/help function

// muxled - for custom decode:
//   40
// 02  20
//   04
// 08  10
//   01   80(off)
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Macros and Constants
/////////////////////////////////////////////////////////////////////////////

// Pulse Port A LSB low then high to latch new value
#define SEG_WLATCH PORTA &= (~0x01); PORTA |= 0x01;

//Set the mode bit low
#define SEG_ML PORTA &= (~0x02);

//Set the mode line lowe
#define SEG_MH PORTA |= 0x02;

//For doing spinners.  First value is count of remaining values.
extern const int SEG_Clockwise[];
extern const int SEG_Widdershins[];
extern const int SEG_Snake[];
extern const int SEG_All_ClockWise[];

/////////////////////////////////////////////////////////////////////////////
// Types
/////////////////////////////////////////////////////////////////////////////

typedef unsigned char byte;
typedef unsigned int uint;
typedef unsigned long int ulong;

// for functions that want to add/kill the decimal point
typedef enum eSEG_DPOption
  {
    eSEG_DP_Off, eSEG_DP_On
  } eSEG_DPOption;

/////////////////////////////////////////////////////////////////////////////
// Library Prototypes
/////////////////////////////////////////////////////////////////////////////

// setup ports to speak with 7-segs
void SEG_Init (void);

// control segs manually
void SEG_Custom (byte Addr, byte Value, eSEG_DPOption dp);

// show HEX decoding (changes all of display to HEX, w/wo dp)
void SEG_Normal (byte Addr, byte Value, eSEG_DPOption dp);

// go code B (changes all of display to code b)
void SEG_CodeB (byte Addr, byte Value);

// show a 16-bit value on the upper or lower display
void SEG_16H (uint Value, byte Line);

// show a decimal value on the first or second line of the 7-segs
void SEG_16D (uint Value, byte Line);

// show the 8-bit value starting on the digit as addr (0-6)
void SEG_8H (byte Addr, byte Value);
// show the 8-bit value starting on the digit as addr (0-6)

void SEG_8D (byte Addr, byte Value);

// clear the display
void SEG_ClearLine(byte Line);

void SEG_ClearAll();

// say 'help' as best the 7-segs can show
void SEG_HelpA (byte Line); // Using A

void SEG_HelpB (byte Line); // Using B

// say Err# where # is a hex value
void SEG_Err (int errNo, byte Line);

void SEG_ErrDebug(int errNo, uint debugCode);
// Segment animation. Wait the specifed delay, then change the addressed
// digit to the next state, as defined by the array passed in.  Returns
// value for next state.
int SEG_AnimateDigit(byte Addr, int pattern[], int state, int delayms);
int SEG_AnimateAll(int pattern[], int state, uint delayms);

#endif
