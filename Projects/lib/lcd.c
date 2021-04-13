 #include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */

#include "lcd.h"
#include "timer.h"

/////////////////////////////////////////////////////////////////////////////
// Globals and Constants
/////////////////////////////////////////////////////////////////////////////


/////////////////////////////////////////////////////////////////////////////
// Function Implementations
/////////////////////////////////////////////////////////////////////////////

//Set up the Hitachi
void LCD_Init (void)
{

}


void LCD_Busy(void) //Block until LCD is accepting input
{
  byte inVal = 0; //Buffer for input
  LCD_RSDown; //RS = 0 Instruction
  LCD_RWUp; // RW = 1 Reading from

  do //Read current state
    {
      LCD_EUp;
      LCD_MicroDelay;
      inVal = PTH;
      LCD_EDown;
    }
  while(inVal & 0x80);
}

//Execute a command on the Hitachi
void LCD_Inst (byte val)
{
  LCD_Busy(); //Wait until device is ready
  LCD_RWDown;  //Writing
  LCD_RSDown; //Command

  PTH = val; //Put command on port H

  //Strobe Enable line to execute
  LCD_EUp;
  LCD_EDown;
}

//Pass data to the Hitachi
void LCD_Data (byte val)
{
  LCD_Busy(); //Wait until device is ready
  LCD_RWDown; //Writing
  LCD_RSUp;  //Data

  PTH = val;  // Put data on the h port

  //Strobe the enable to latch data
  LCD_EUp;
  LCD_EDown;
}

void LCD_Addr (byte addr)
{

}


void LCD_AddrXY (unsigned char ix, unsigned char iy)
{

}

void LCD_String (char const * straddr)
{

}

void LCD_StringXY (unsigned char ix, unsigned char iy, char const * const straddr)
{

}

void LCD_DispControl (unsigned char curon, unsigned char blinkon)
{

}

void LCD_Clear (void)
{

}

void LCD_Home (void)
{

}

void LCD_ShiftL (void)
{

}

void LCD_ShiftR (void)
{

}

void LCD_CGAddr (unsigned char addr)
{

}

void LCD_CGChar (unsigned char cgAddr, unsigned char const * const cgData)
{

}
