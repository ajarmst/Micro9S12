#pragma once
#ifndef LCDH
#define LCDH

/////////////////////////////////////////////////////////////////////////////
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:       library for Hitachi LCD Display controller via GPIO
// Revision History :
// Created : 12 Mar 2021
// 12 Mar 2021  - Initial implementation
//
/////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////
// 8-Bit interface init on LCD
// LCD is wired to PTH for data, PK0:2 for control :
// 2     1     0     PTK
// A     R/W*  E     LCD
////////////////////////////////////////////////////

////////////////////////////////////////////////////
// LCD Address Scheme (HEX):
// 00 01 ... 12 13
// 40 41 ... 52 53
// 14 15 ... 26 27
// 54 55 ... 66 67
////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////
// Macros and Constants
/////////////////////////////////////////////////////////////////////////////
#define LCD_RWUp DDRH = 0; PORTK |= 2;
#define LCD_RWDown PORTK &= (~2); DDRH = 0xFF;

//This is borderline for timing.  If problems, add microdelay
#define LCD_EUp PORTK |= 4;
#define LCD_EDown PORTK &= (~1);
#define LCD_RSUp PORTK  |= 4;
#define LCD_RSDown PORTK  &= (~4);
#define LCD_MicroDelay { char __x = 1; while(--__x); }

/////////////////////////////////////////////////////////////////////////////
// Types
/////////////////////////////////////////////////////////////////////////////

typedef enum eLCD_Commands
  {


  } eLCD_Commands;

typedef unsigned char byte;
typedef unsigned int uint;
typedef unsigned long int ulong;

/////////////////////////////////////////////////////////////////////////////
// Library Prototypes
/////////////////////////////////////////////////////////////////////////////

// note: LCD_Init initializes the timer!
void LCD_Init (void);
void LCD_Busy(void); //Block until LCD is accepting input
void LCD_Inst (unsigned char val);
void LCD_Data (unsigned char val);
void LCD_Addr (unsigned char addr);
void LCD_AddrXY (unsigned char ix, unsigned char iy);
void LCD_String (char const * straddr);
void LCD_StringXY (unsigned char ix, unsigned char iy,
                char const * const straddr);
void LCD_DispControl (unsigned char curon, unsigned char blinkon);
void LCD_Clear (void);
void LCD_Home (void);
void LCD_ShiftL (void);
void LCD_ShiftR (void);

void LCD_CGAddr (unsigned char addr);
void LCD_CGChar (unsigned char cgAddr, unsigned char const * const cgData);

#endif///
