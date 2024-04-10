/////////////////////////////////////////////////////////////////////////////
// HC12 Program:  Motor Control Demo
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:       Simple Demo of constant speed control on a DC motor with encoder
// Date:          Dec 2023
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
#include "portj.h"      // Interrupt buttons
#include "pit.h"        // Periodic Interrupt timer
#include "rti.h"        // Realtime interrupts
#include "lcd.h"        // LCD Display
#include "sci.h"        // Serial communications interface (EIA/TIA-232)
#include "pwm.h"        // Drivers for the PWM module
#include "i2c.h"        // Carlos Estay's I2C Driver Libraries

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

void main(void)
{
  /////////////////////////////////////////////////////////////////////////////
  // Variables
  /////////////////////////////////////////////////////////////////////////////

  /////////////////////////////////////////////////////////////////////////////
  // One-Time Initializations
  /////////////////////////////////////////////////////////////////////////////
  _DISABLE_COP();  // No watchdog
  PLL_To20MHz();   // Configure main clock to 20 MHz (implications for timers)
  RTI_Init();      // Initialize RTI timer
  SWL_Init();      // Standard initialization for switches and LEDs
  SEG_Init();      // Standard initializaton for 7-seg displays

  EnableInterrupts; // Ensure our board will respond to interrupt signals.
  LCD_Init(); // My current LCD drivers need RTI and interrupts. //FIXME
  LCD_StringJustify(0,"PWMERATOR",eLCD_Just_Center); //Top line, centered
  LCD_StringJustify(1,"---------",eLCD_Just_Center); //Second line, centered

  // PWM Sanity Check
  //PWM_InitChannel(ePWM_Chan5,ePWM_PreSc8,125,ePWM_8Bit,ePWM_High,100,5);
  //PWM_Init(ePWM_Chan5,100,ePWM_8Bit,ePWM_High,ePWM_Percent);
  //PWM_SetDuty(ePWM_Chan5,10);

  //Testing Algorithm for Generating a PWM Waveform
  //Problem: Generate a 120 Hz, 23% PWM Signal on Channel 5
  //(1) n = 20e6 Hz/(120Hz.100) = 1667
  //(2) p = ceil(log2(1667/512)) = 2
  //(3) c = 1667/2^(2+1) = 208

  //Load into board for channel 5
  PWMCLK |= (1 << 5); //Set bit 5 (chan 5) to 1 to use Clock SA
  PWMPRCLK = (PWMPRCLK & 0xF0) | 2; //Prescale A gets p 
  PWMSCLA = 208; //Clock A gets c
  PWMPOL |= (1<<5); //Channel 5 gets high polarity
  PWMDTY5 = 23; // 23% duty
  PWMPER5 = 100; //Percentage scale
  PWMCAE &= ~(1<<5); //Left-alignment
  PWME |= (1<<5); //Enable Channel 5
  

  /////////////////////////////////////////////////////////////////////////////
  // Main Program Loop
  /////////////////////////////////////////////////////////////////////////////
  
  for (;;)
  {
    //Tricolour rainbow
    //TRI_Cycle(TRI_Rainbow,6,5000);
    asm WAI; //Wait for something interesting to happen
  }
}
