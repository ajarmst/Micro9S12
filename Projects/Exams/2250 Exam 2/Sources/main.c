/////////////////////////////////////////////////////////////////////////////
// HC12 Program:  Demo 9 - Basic ADC
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:       Demonstrates basic use of ADC channel 0.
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

// Buffer for current ADC values (8 channels)
// volatile because it may get updated from outside
volatile uint ADVal[8] = {0};
volatile unsigned char bPIT = 0;
//0 buffer
char szBuffer[256] = {0};

//Constant with our Vref
const float kVref = 5.115;

/////////////////////////////////////////////////////////////////////////////
// Constants
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Main Entry
/////////////////////////////////////////////////////////////////////////////

int main(void)
{
  unsigned int i = 0; //Counter for main loop
  unsigned int j = 0; //Counter for SCI updates
  char c = 0; //Holder for calculated character

  _DISABLE_COP();
  EnableInterrupts; // Ensure our board will respond to interrupt signals.

  /////////////////////////////////////////////////////////////////////////////
  // One-Time Initializations
  /////////////////////////////////////////////////////////////////////////////
  (void) PLL_To20MHz(); // Configure the main clock to 20 MHz (implications for
  // timers)
  (void) SWL_Init();    // Standard initialization for switches and LEDs
  (void) SEG_Init();    // Standard initialization for 7-segment displays
  (void) TMR_Init(eTMR_Prescale_1, 0, 0, eTMR_Pin_Toggle);
  (void) LCD_Init_Simon();    // Standard initialization for LCD

  ///////////////////////////;//////////////////////////////////////////////////
  // ADC Initializations
  /////////////////////////////////////////////////////////////////////////////

  //Configure ADC (using code from old notes)
  DDR1AD0 = 0b00000000; //All channels input
  ATD0DIEN = 0b00000000; //All channels analog


  ATD0CTL2 = 0b11100010; //Enable intrpt, no ext trigr, on, fast, cont in wai
  //Quick 50 mikes busy wait to allow ADC to power up
  asm LDX #134;
  asm DBNE X,*;

  ATD0CTL3 = 0b00000010; //8 conversions per sequence, continue b4 freeze
  ATD0CTL4 = 0b00100110; //div. 14 clock -> 7 mikes per sample (56 / set)
  ATD0CTL5 = 0b10110000; //fill from bottom, sample all 8, continuous, right just

  /////////////////////////////////////////////////////////////////////////////
  // SCI Initializations
  /////////////////////////////////////////////////////////////////////////////

  SCI0BD = 33;             // 38400 Baud is 20 M / (38400 * 16) = 32.55
  SCI0CR1 = 0b00000000;     // Use 8N1 Framing (the default)
  SCI0CR2 = 0b00001100;     // Enable Tx/Rx on SCI0 (my dB9 port), no interrupts
  SCI0CR2_RIE = 1;          // Enable receive buffer full interrupts

  /////////////////////////////////////////////////////////////////////////////
  // PIT Initializations
  /////////////////////////////////////////////////////////////////////////////

  //Enable interrupt on PIT Channel 0 (only)
  PITINTE = 0b00000001;

  //Turn on channel0 (only)
  PITCE = 0b00000001;

  //Configure 8-bit micro timer 0 base to 200 (remember it auto adds 1)
  //Note that we are not tied to the timer prescaler on these, just
  //the bus clock. 8-bit max is 255
  PITMTLD0 = 199; //Base tick = (199 + 1) * 1/(20 * 10^6 Hz) = 10 micros

  //Configure 16-bit PIT 0 for 100ms (10,000 of the ticks spec. above)
  //16-bit max is 65,535 (plus 1)
  PITLD0 = 9999;

  //Enable periodic interrupts, count even in WAI, no count in freeze
  PITCFLMT = 0b10100000;

  /////////////////////////////////////////////////////////////////////////////
  // Configure PWM Channel.
  /////////////////////////////////////////////////////////////////////////////
  // channel 7 is a B channel!
  // set Clock B to divide by 2 (8.3.2.4)
  PWMPRCLK &= 0b10001111;
  PWMPRCLK |= 0b00000000; // 2^1 = 2 (upper nibble for B)
  // set Clock SB to divide by 2 (8.3.2.10)
  PWMSCLB = 5; // remember: it does x 2
  // must use fast clocks if PER is high (lots of counts)
  // select Clock SB for channel 2 (8.3.2.3)
  PWMCLK_PCLK7 = 1; // 1 means use clock SB
  // set polarity as start low, go high (does not matter here) (8.3.2.2)
  PWMPOL_PPOL7 = 1;
  SWL_ClearLEDs();
  SWL_SetLEDs(eGreen);
  // program period (8.3.2.13
  //PWMPER6 = 0x80;
  //PWMPER7 = 0x00;
  //or
  PWMPER67 = 1000; // nice, support file has 16-bit registers defined
  // program duty (8.3.2.14)
  //PWMDTY6 = 0x40; // half period, so 50% duty
  //PWMDTY7 = 0x00;
  PWMDTY67 = 500; // 16-bit values provide *much* higher control over period and duty ratio
  // set as a 16-bit channel (the actual 16-bit concatenation)
  PWMCTL_CON67 = 1;
  // enable channel (8.3.2.1)
  PWME_PWME7 = 1;

  /////////////////////////////////////////////////////////////////////////////
  // Configure Port J interrupts (PJ0, PJ1 buttons).
  /////////////////////////////////////////////////////////////////////////////

  //Clear any pending interrupts on J0:1
  PTJ &= 0b11111100;
  //Configure J0:1 as inputs
  DDRJ &= 0b11111100;
  //Configure J0:1 to trigger on rising edge (button press)
  PPSJ |= 0b00000011;

  //Configure J0:1 to cause interrupts
  PIEJ |= 0b00000011;

  /////////////////////////////////////////////////////////////////////////////
  // Main Program Loop
  /////////////////////////////////////////////////////////////////////////////

  for (i = 0 ; ; ++i)
   {
     SEG_16H(ADVal[5],0);
     PWMDTY67 = (unsigned int)((ADVal[5]/1024.0)*81 + 10)*10;
     if (bPIT && SCI0SR1) //Can I send?
       {
         //         SCI0DRL = TCNT%26 + 'A';
         c = 'A' + (char) (ADVal[5] / 1024.0 * 26);
         SCI0DRL = c;
         SEG_16H(c,1);
         bPIT = 0;
         j++;
       }

     if (i % 1000 )
       {
         (void) sprintf(szBuffer,"%6.2f V", (ADVal[5] / 1024.0) * kVref);
         LCD_StringRC(0,0,szBuffer);
       }
   }
}

/////////////////////////////////////////////////////////////////////////////
// Functions
/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// Interrupt Service Routines
/////////////////////////////////////////////////////////////////////////////

/***** ATD0 Event Handler *****/
interrupt VectorNumber_Vatd0 void INT_AD0 (void)
{
  ADVal[0] = ATD0DR0;
  ADVal[5] = ATD0DR5;
}

/***** SCI O Event Handler *****/
interrupt VectorNumber_Vsci0 void ISR_SCI0 (void)
{
  unsigned char status = SCI0SR1; //Status register 1 for SCI0
  if (status & SCI0SR1_RDRF_MASK)
    {
      //What to do with incoming bytes
    }
}

/***** Periodic Timer Event Handler *****/
interrupt VectorNumber_Vpit0 void IOC0 (void)
{
  //Acknowledge interrupt by clearing flag 0 (only!)
  PITTF = PITTF_PTF0_MASK;
  // Set Flag
  bPIT = 1;
}

/***** Port J Event Handler *****/
interrupt VectorNumber_Vportj void IntJ (void)
{
  //We need to figure out what caused the interrupt
  if (PIFJ_PIFJ0) //It was pin 0
    {
      //Use Negative Polarity
      PWMPOL_PPOL7 = 0;
      SWL_ClearLEDs();
      SWL_SetLEDs(eRed);
      PIFJ = PIFJ_PIFJ0_MASK; //Ack by clearing THAT BIT ONLY
    }

  if (PIFJ_PIFJ1) // It was pin 1
    {
      //Use Positive Polarity
      PWMPOL_PPOL7 = 1;
      SWL_ClearLEDs();
      SWL_SetLEDs(eGreen);
      PIFJ = PIFJ_PIFJ1_MASK; //Ack by clearing THAT BIT ONLY
    }
}
