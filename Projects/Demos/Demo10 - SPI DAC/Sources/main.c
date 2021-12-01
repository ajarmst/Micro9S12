/////////////////////////////////////////////////////////////////////////////
// HC12 Program:  Demo 10 - SPI DAC
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:       Connect and control an MCP4812 DAC via SPI.
// Date:          25 Oct 2021
// Revision History :
/////////////////////////////////////////////////////////////////////////////

#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */

// other system includes or your includes go here
#include <string.h>
#include <math.h>
#include <stdio.h>
#include "pll.h"
#include "swled.h"
#include "segs.h"
#include "timer.h"
#include "lcd.h"

/////////////////////////////////////////////////////////////////////////////
// Local Prototypes
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Global Variables
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Constants
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Main Entry
/////////////////////////////////////////////////////////////////////////////

int main(void)
{
  unsigned int command = 0; //Command for DAC
  unsigned char junk = 0; //Used to read empty messages from DAC
  _DISABLE_COP();
  EnableInterrupts; // Ensure our board will respond to interrupt signals.

  /////////////////////////////////////////////////////////////////////////////
  // One-Time Initializations
  /////////////////////////////////////////////////////////////////////////////
  PLL_To20MHz(); // Configure the main clock to 20 MHz
  SWL_Init();    // Standard initialization for switches and LEDs
  SEG_Init();    // Standard initialization for 7-segment displays
  LCD_Init_Simon();    // Standard initialization for LCD
  
 //We're going to use GPIO M0 as our enable (!SS) for the device
  PTM |= 0x01;  //Ensure  pin M0 is high
  DDRM |= 0x01;  //Enable pin M0 as output
  
  //I will be using SPI0, normal mode, 10 MHz
  SPI0CR1 = 0b01010000;
  SPI0CR2 = 0b00000000;
  SPI0BR = 0b00000000;

  /////////////////////////////////////////////////////////////////////////////
  // Main Program Loop
  /////////////////////////////////////////////////////////////////////////////

  for (;;) 
  {
     //Start with my base command for the DAC
     command = 0x3400; // Ch. A, Gain 1, No shtdwn, lvl 100
     
     //I'm going to use the current tick timer (TCNT)
     //to figure out where I am in my waveform
     //TCNT's range is 0 to 65,535. I'm going to have
     //my waveform repeat every 1000 ticks, so modular
     //arithmetic to the rescue
     switch((TCNT % 1000) / 4) //4 regions
     {
      case 0: break; // Level 0, no change
    /*  case 1: // Level 500/1024
        command |= 500 << 2;
      break;             
      case 2: // Level 750/1024 
        command |= 750 << 2;
      break;
      case 3: // Back to 500/1024  
        command |= 500 << 2;
      break;   */
     }
     
     //Prep DAC by pulling SS Low
     PTM &= 0xFE;
     
     //Wait for SPTEF to go high
     while(!SPI0SR_SPTEF);
     
     //Send MSB to DAC
     SPI0DR = (unsigned char) (command >> 8);  
     
     //Wait for SPTEF to go high
     while(!SPI0SR_SPTEF);
     
     //Send LSB to DAC
     SPI0DR = (unsigned char) command;     
     
     //Wait for SPIF to go high
     while(!SPI0SR_SPIF);    
     
     //Read a meaningless byte from the DAC
     junk = SPI0DR;     
     
     //Wait for SPIF to go high
     while(!SPI0SR_SPIF);      
     
     //Read a meaningless byte from the DAC
     junk = SPI0DR;   
     
     //Stop talking to DAC
     PTM |= 0x01; 
  }
}
/////////////////////////////////////////////////////////////////////////////
// Functions
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Interrupt Service Routines
/////////////////////////////////////////////////////////////////////////////
