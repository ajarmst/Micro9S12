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

//Available Frequency Increments
typedef enum eFreqInc
{
  e1Hz = 1,
  e10Hz = 10,
  e100Hz = 100,
  e1KHz = 1000,
  e10KHz = 10000,
  e100KHz = 100000,
  e1MHz = 1000000
} eFreqInc;

//Available Duty Increments
typedef enum eDutyInc
{
  e1pc = 0,
  e5pc = 5,
  e10pc = 10
} eDutyInc;

//Current settings for interface. Manages two PWM channels
typedef struct sAppSetting
{
  unsigned long int freqIncrement; // Stepsize to inc/dec frequency
  unsigned char dutyIncrement; // Stepsize to inc/dec duty
  unsigned char selectedChannel; // Controlling which channel? 0=A, 1=B
} sAppSetting;

//Current Settings for a Channel
typedef struct sPWMSetting
{
  unsigned char channel; // 0-7
  unsigned long int frequency; //Hz
  unsigned char duty; // 0-100
} sPWMSetting;

//Generate 20 character string describing channel setting
//store in buffer (presumed to have at least 21 chars)
//Designed to be passed to LCD. Returns pointer to buffer.
//Selected means that this  is the currently controlled channel
char * SettingString(char * szBuffer,sPWMSetting s,int selected);

//Event Handlers for Switches
void IncFrequency(); //Increment freqency by freqIncrement
void DecFrequency(); //Decrement frequency by freqIncrement
void IncDuty(); //Increment duty by dutyIncrement
void DecDuty(); //Decrement duty by dutyIncrement
void SwitchChannel(); //Toggle between controlling A or B channels

//Event Handlers for J port Interrupts
void CycleFreqScale(); //Change the increment for frequency changes
void CycleDutyScale(); //Change the increment for duty changes

//Event Handlers for RTI
void UpdateLCD(); //Display current settings and state to LCD
void UpdateSegs(); //Display current chan/duty and frequency to segs,leds

/////////////////////////////////////////////////////////////////////////////
// Global Variables
/////////////////////////////////////////////////////////////////////////////

//Buffer for string manipulation
char szBuffer[256] = {0};

//Current App Settings
sAppSetting appSet = {100,10,0}; //Inc by 100 hz, 10% duty, controlling Chan A
sPWMSetting pwmA = {2,1000,50}; //Start chan 2 at 1 KHz, 50%
sPWMSetting pwmB = {5,10000,20}; //Start chan 5 at 10 Khz, 20%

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

  //Set up User Interface
  SWL_RegisterEvent(eTop, eDown, IncFrequency);
  SWL_RegisterEvent(eBottom, eDown, DecFrequency);
  SWL_RegisterEvent(eRight, eDown, IncDuty);
  SWL_RegisterEvent(eLeft, eDown, DecDuty);
  SWL_RegisterEvent(eMiddle, eDown, SwitchChannel);

  PTJ_InitButton(ePTJ_Btn0, ePTJ_Rising, CycleDutyScale);
  PTJ_InitButton(ePTJ_Btn1, ePTJ_Rising, CycleFreqScale);

  /////////////////////////////////////////////////////////////////////////////
  // Main Program Loop
  /////////////////////////////////////////////////////////////////////////////

  for (;;)
    {
      asm WAI; //Wait for something interesting to happen
    }
}

/////////////////////////////////////////////////////////////////////////////
// Local Function Implementations
/////////////////////////////////////////////////////////////////////////////

//Generate 20 character string describing channel setting
//store in buffer (presumed to have at least 21 chars)
//Designed to be passed to LCD. Returns pointer to buffer.
//Selected means that this  is the currently controlled channel
char * SettingString(char * szBuffer,sPWMSetting s,int selected)
{

}

//Event Handlers for Switches

void IncFrequency() //Increment freqency by freqIncrement
{

}

void DecFrequency() //Decrement frequency by freqIncrement
{

}

void IncDuty() //Increment duty by dutyIncrement
{

}

void DecDuty() //Decrement duty by dutyIncrement
{

}

void SwitchChannel() //Toggle between controlling A or B channels
{

}

//Event Handlers for J port Interrupts

void CycleFreqScale() //Change the increment for frequency changes
{

}

void CycleDutyScale() //Change the increment for duty changes
{

}

//Event Handlers for RTI

void UpdateLCD() //Display current settings and state to LCD
{

}

void UpdateSegs() //Display current chan/duty and frequency to segs,leds
{

}
