/////////////////////////////////////////////////////////////////////////////
// HC12 Program:  Demo 8 - Serial Interrupts
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:       Demonstrates basic SCI operation using the DB-9 connector
//                using interrupts.
// Date:          25 Oct 2021
// Revision History :
/////////////////////////////////////////////////////////////////////////////

#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */

// other system includes or your includes go here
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

const char kszGetty[] =
    "\nFour score and seven years ago our fathers brought forth \n"
    "upon this continent, a new nation, conceived in Liberty, \n"
    "and dedicated to the proposition that all men are created equal. \n"
    "Now we are engaged in a great civil war, testing whether that nation, \n"
    "or any nation so conceived and so dedicated, can long endure. We are \n"
    "met on a great battle-field of that war. We have come to dedicate a \n"
    "portion of that field, as a final resting place for those who here \n"
    "gave their lives that that nation might live. It is altogether \n"
    "fitting and proper that we should do this.\n"
    "\n"
    "But, in a larger sense, we can not dedicate--we can not consecrate--we \n"
    "can not hallow--this ground. The brave men, living and dead, \n"
    "who struggled here, have consecrated it, far above our poor power to add "
    "\n"
    "or detract. The world will little note, nor long remember what we say "
    "here, \n"
    "but it can never forget what they did here. It is for us the living, "
    "rather, \n"
    "to be dedicated here to the unfinished work which they who fought here "
    "have \n"
    "thus far so nobly advanced. It is rather for us to be here dedicated to \n"
    "the great task remaining before us--that from these honored dead we take "
    "\n"
    "increased devotion to that cause for which they gave the last full "
    "measure \n"
    "of devotion--that we here highly resolve that these dead shall not have \n"
    "died in vain--that this nation, under God, shall have a new birth of \n"
    "freedom--and that government of the people, by the people, for the "
    "people, \n"
    "shall not perish from the earth.\n";
/////////////////////////////////////////////////////////////////////////////
// Main Entry
/////////////////////////////////////////////////////////////////////////////
int main(void) {
  char *p = kszGetty;  // For pointer walk through string
  unsigned char a = 0; // address on LC
  // main entry point
  _DISABLE_COP();
  EnableInterrupts; // Ensure our board will respond to interrupt signals.

  /////////////////////////////////////////////////////////////////////////////
  // one-time initializations
  /////////////////////////////////////////////////////////////////////////////
  PLL_To20MHz(); // Configure the main clock to 20 MHz (implications for
                 // timers)
  SWL_Init();    // Standard initialization for switches and LEDs
  SEG_Init();    // Standard initialization for 7-segment displays
  LCD_Init();    // Standard initialization for LCD

  LCD_DispControl(42, 13); // Blinkencursor
  /////////////////////////////////////////////////////////////////////////////
  // Configure SCI UART 0
  /////////////////////////////////////////////////////////////////////////////

  SCI0BD = 130;             // 9600 Baud is 20 M / (9600 * 16) = 130.2
  SCI0CR1 = 0b00000000;     // Use 8N1 Framing (the default)
  SCI0CR2 = 0b00001100;     // Enable Tx/Rx on SCI0 (my dB9 port), no interrupts

  /////////////////////////////////////////////////////////////////////////////
  // main program loop
  /////////////////////////////////////////////////////////////////////////////

  for (;;) {
    // if the transmitter buffer is empty, load a new byte to send (TX)
    if (SCI0SR1_TDRE /*&& SWL_Transition (SWL_CTR)*/)
      if (*p)
        SCI0DRL = *(p++);
    // if a byte has been received, pull it!
    if (SCI0SR1_RDRF) {
      if (SCI0DRL == 0x08) { // Backspace
        if (a)
          a--; // Move back unless home
        LCD_Addr(a % 40);
        LCD_Data(' '); // Use space to erase
      } else {
        SEG_8H(2, SCI0DRL);
        LCD_Addr((a++) % 40);
        LCD_Data(SCI0DRL);
      }
    }
  }
}

/////////////////////////////////////////////////////////////////////////////
// Functions
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Interrupt Service Routines
/////////////////////////////////////////////////////////////////////////////
