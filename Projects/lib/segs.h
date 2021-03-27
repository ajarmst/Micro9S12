#pragma once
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
#define SEGS_WLATCH PORTA &= (~0x01); PORTA |= 0x01;

//Set the mode bit low
#define SEGS_ML PORTA &= (~0x02);

//Set the mode line lowe
#define SEGS_MH PORTA |= 0x02;

//For doing spinners.  First value is count of remaining values.
extern const int SEGS_Clockwise[];
extern const int SEGS_Widdershins[];
extern const int SEGS_Snake[];
extern const int SEGS_All_ClockWise[];

/////////////////////////////////////////////////////////////////////////////
// Types
/////////////////////////////////////////////////////////////////////////////

typedef unsigned char byte;
typedef unsigned int uint;
typedef unsigned long int ulong;

// for functions that want to add/kill the decimal point
typedef enum eSEGS_DPOption
  {
    eSEGS_DP_Off, eSEGS_DP_On
  } eSEGS_DPOption;

/////////////////////////////////////////////////////////////////////////////
// Library Prototypes
/////////////////////////////////////////////////////////////////////////////

// setup ports to speak with 7-segs
void SEGS_Init (void);

// control segs manually
void SEGS_Custom (byte Addr, byte Value, eSEGS_DPOption dp);

// show HEX decoding (changes all of display to HEX, w/wo dp)
void SEGS_Normal (byte Addr, byte Value, eSEGS_DPOption dp);

// go code B (changes all of display to code b)
void SEGS_CodeB (byte Addr, byte Value);

// show a 16-bit value on the upper or lower display
void SEGS_16H (uint Value, byte Line);

// show a decimal value on the first or second line of the 7-segs
void SEGS_16D (uint Value, byte Line);

// show the 8-bit value starting on the digit as addr (0-6)
void SEGS_8H (byte Addr, byte Value);
// show the 8-bit value starting on the digit as addr (0-6)

void SEGS_8D (byte Addr, byte Value);

// clear the display
void SEGS_ClearLine(byte Line);

void SEGS_ClearAll();

// say 'help' as best the 7-segs can show
void SEGS_HelpA (byte Line); // Using A

void SEGS_HelpB (byte Line); // Using B

// say Err# where # is a hex value
void SEGS_Err (int errNo, byte Line);

void SEGS_ErrDebug(int errNo, uint debugCode);
// Segment animation. Wait the specifed delay, then change the addressed
// digit to the next state, as defined by the array passed in.  Returns
// value for next state.
int SEGS_AnimateDigit(byte Addr, int pattern[], int state, int delayms);
int SEGS_AnimateAll(int pattern[], int state, uint delayms);

#endif///
