/////////////////////////////////////////////////////////////////////////////
// HC12 Program:  Exam 1 - Solution
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:       Demo of voltage measurement
// Date:          Oct 2023
// Revision History :
/////////////////////////////////////////////////////////////////////////////

#include <stdio.h>      // For sprintf, etc
#include <ctype.h>      // For character utilities
#include <string.h>     // Various string utilities
#include <hidef.h>      // Common defines and macros
#include "derivative.h" // Derivative-specific definitions
#include "pll.h"        // Phase-locked loop clock control
#include "swled.h"      // GPIO switches and LEDs
#include "segs.h"       // 7-Segment Displays
#include "timer.h"      // Enhanced capture timer
#include "pit.h"        // Periodic Interrupt timer
#include "rti.h"        // Realtime interrupts
#include "lcd.h"        // LCD Display
#include "sci.h"        // Serial communications interface (EIA/TIA-232)

/////////////////////////////////////////////////////////////////////////////
// Local Prototypes
/////////////////////////////////////////////////////////////////////////////
void blinkg(void);      // Toggle green LED
void sendSCI(void);     // Send hello message on SCI
void sendSCIchar(void); // Send one character of the task above
/////////////////////////////////////////////////////////////////////////////
// Global Variables
/////////////////////////////////////////////////////////////////////////////
const int delays[] = {250, 500, 1000};
volatile int currDelay = 0; // Current delay setting (index of above)
const char szMessage[] = "Hello, CMPE2250\r\n";
volatile char *currChar = szMessage; // Pointer for char in szMessage
volatile int sending = 0;            // Boolean for if I am currently sending on SCI

/////////////////////////////////////////////////////////////////////////////
// Constants
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Main Entry
/////////////////////////////////////////////////////////////////////////////

void main(void)
{
  // Variables
  char szBuff[40] = {0}; // String buffer for LCD
  int prevDelay = -1;    // Track if the delay has changed (-1 means no previous)
  int swState = 0;       // Current state of buttons (added for troubleshooting)
  _DISABLE_COP();        // No watchdog

  /////////////////////////////////////////////////////////////////////////////
  // One-Time Initializations
  /////////////////////////////////////////////////////////////////////////////
  PLL_To20MHz();                         // Configure the main clock to 20 MHz (implications for timers)
  SWL_Init();                            // Standard initialization for switches and LEDs
  SEG_Init();                            // Standard initializaton for 7-seg displays
  RTI_Init();                            // Initialize RTI timer
  LCD_Init();                            // Initialize LCD display
  SCI_Init(eSCI_115200, eSCI_IRxEnable); // Initialize RS-232

  // Configure PIT 0/0 with interrupts
  PIT_InitChannel(ePIT_CH0, ePIT_MT0, ePIT_IEN);
  // Set up the specified delay
  PIT_SetDelay(ePIT_CH0, delays[currDelay]);

  // Set starting conditions
  LCD_StringRC(3, 8, "AJ Armstrong");
  PIT_Start();
  RTI_RegisterEvent(0, blinkg, 500);
  RTI_RegisterEvent(1, sendSCI, 500);

  /******************************************************
   *  Set up J port (bits 0 and 1) as hardware interrupts
   ******************************************************/
  // Clear any outstanding flags
  PTJ &= 0b11111100;
  // Set PJ0 and PJ1 as inputs
  DDRJ &= ~(DDRJ_DDRJ1_MASK | DDRJ_DDRJ0_MASK);
  // Set edges for PJ0 and PJ1
  PPSJ |= PPSJ_PPSJ1_MASK; // rising edge, PRESS
  PPSJ |= PPSJ_PPSJ0_MASK; // rising edge, PRESS

  // Enable Interrupts for PJ1 and PJ0
  PIEJ |= PIEJ_PIEJ1_MASK | PIEJ_PIEJ0_MASK;

  /////////////////////////////////////////////////////////////////////////////
  // Main Program Loop
  /////////////////////////////////////////////////////////////////////////////

  EnableInterrupts; // Ensure our board will respond to interrupt signals.
  for (;;)
  {
    // SEG_16D(delays[currDelay],1);
    if (prevDelay != currDelay) // My event rate has changed
    {
      prevDelay = currDelay; // So I can detect next count
      SEG_16D(currDelay, 0);
      SEG_16D(delays[currDelay], 1);
      PIT_SetDelay(ePIT_CH0, delays[currDelay]);
      // Put the data on the LCD
      sprintf(szBuff, "Time: %4d [us]", delays[currDelay]);
      LCD_StringRC(0, 0, szBuff);
      // Put the data on the SCI
      sprintf(szBuff, "Time: %4d [us]\r\n", delays[currDelay]);
      SCI_TxString(szBuff);
    }
    // Check whether I should be sending SCI
    swState = SWL_GetSwitchesDelay(10);
    if (swState & eUp)
    {
      sending = 1;
      SWL_SetLEDs(eYellow);
    }
    if (swState & eDown)
    {
      sending = 0;
      SWL_ClearLEDs(eYellow);
    }
  }
}
/////////////////////////////////////////////////////////////////////////////
// Functions
/////////////////////////////////////////////////////////////////////////////
void blinkg(void) { SWL_ToggleLEDs(eGreen); }
void sendSCI(void)
{
  // Send the message on SCI. Some issues with interrupt contention, so
  // splitting up.
  if (sending)
  {
    // Set pointer in string, will be sent a character at a time
    // by a different callback (sendSCIchar)
    currChar = szMessage;
    SCI_TxString(szMessage);
  }
}
void sendSCIchar(void)
{
  // Send one character if possible
  if (*currChar)
  {
    if (SCI0SR1_TDRE) // Can I send?
      SCI0DRL = *(currChar++);
  }
}

/////////////////////////////////////////////////////////////////////////////
// Interrupt Service Routines
/////////////////////////////////////////////////////////////////////////////
// Our main timer will be Pit 0 on microtimer 0
interrupt VectorNumber_Vpit0 void Vpit0_Handler(void)
{
  PITTF = PITTF_PTF0_MASK; // clear flag;
  SWL_ToggleLEDs(eRed);
}

// Port J Interupts
interrupt VectorNumber_Vportj void Vportj_ISR(void)
{
  if (PIFJ & PIFJ_PIFJ0_MASK)
  { // PJ0 was detected an edge
    if (currDelay == 2)
      currDelay = 0;
    else
      ++currDelay;
    PIFJ = PIFJ_PIFJ0_MASK; // clear flag;
  }
  if (PIFJ & PIFJ_PIFJ1_MASK)
  { // PJ1 detected an edge
    if (!currDelay)
      currDelay = 2;
    else
      --currDelay;
    PIFJ = PIFJ_PIFJ1_MASK; // clear flag;
  }
  // Wait a tiny bit to manage bouncing?
}

// SCI O Event Handler
interrupt VectorNumber_Vsci0 ISR_SCI0(void)
{
  if (SCI0SR1 | SCI0SR1_RDRF_MASK) //ACK interrupt
  {
    switch (tolower(SCI0DRL))
    {
    case 'a':
      currDelay = 0;
      break;
    case 'b':
      currDelay = 1;
      break;
    case 'c':
      currDelay = 2;
      break;
    }
  }
}