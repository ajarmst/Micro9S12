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

#define MAXFREQ 2000000ul
#define MINFREQ 25
// Available Frequency Increments
typedef enum eFreqInc
{
  e1Hz = 0,    // 1
  e10Hz = 1,   // 10
  e100Hz = 2,  // 100
  e1KHz = 3,   // 1000
  e10KHz = 4,  // 10,000
  e100KHz = 5, // 100,000
} eFreqInc;

// Available Duty Increments
typedef enum eDutyInc
{
  e1pc = 1,
  e5pc = 5,
  e10pc = 10
} eDutyInc;

// Current settings for interface. Manages two PWM channels
typedef struct sAppSetting
{
  long int freqIncrement;        // Stepsize to inc/dec frequency
  char dutyIncrement;            // Stepsize to inc/dec duty
  unsigned char selectedChannel; // Controlling which channel? 0=A, 1=B
} sAppSetting;

// Current Settings for a Channel
typedef struct sPWMSetting
{
  unsigned char channel; // 0-7
  long int frequency;    // Hz
  char duty;             // 1-99
} sPWMSetting;

// Generate 20 character string describing channel setting
// store in buffer (presumed to have at least 21 chars)
// Designed to be passed to LCD. Returns pointer to buffer.
// Channel is A or B. Selected means that this  is the currently
// controlled channel
char *SettingString(char *szBuffer, sPWMSetting s,
    char channel, int selected);

//Generate an 8 character (9 w/null terminator)
//string describing a frequency
char * Freq2String (char *szBuffer, long int freq);

// Convert an eFreqInc (power of 10) to a long int
long int FreqInc2Freq(eFreqInc inc);

//String describing the current frequency increment
char * FreqInc2String(char * szBuffer, eFreqInc inc);

// Update the Frequency of current Channel
void UpdateFrequency();
// Update the Duty of current Channel
void UpdateDuty();

// Event Handlers for Switches
void IncFrequency();  // Increment freqency by freqIncrement
void DecFrequency();  // Decrement frequency by freqIncrement
void IncDuty();       // Increment duty by dutyIncrement
void DecDuty();       // Decrement duty by dutyIncrement
void SwitchChannel(); // Toggle between controlling A or B channels

// Event Handlers for J port Interrupts
void CycleFreqScale(); // Change the increment for frequency changes
void CycleDutyScale(); // Change the increment for duty changes

// Event Handlers for RTI
void UpdateLCD();  // Display current settings and state to LCD
void UpdateSegs(); // Display current chan/duty and frequency to segs,leds

/////////////////////////////////////////////////////////////////////////////
// Global Variables
/////////////////////////////////////////////////////////////////////////////

// Buffers for string manipulation
volatile char szBuffer[256] = {0};

// Current App Settings
volatile sAppSetting appSet = {e100Hz, e5pc, 0}; // Inc by 100 hz, 10% duty, controlling Chan A
volatile sPWMSetting PWMa = {2, 100, 5};  // Start chan 2 at 100 Hz, 5%
volatile sPWMSetting PWMb = {5, 2500, 20}; // Start chan 5 at 10 Khz, 20%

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
  _DISABLE_COP(); // No watchdog
  PLL_To20MHz();  // Configure main clock to 20 MHz (implications for timers)
  RTI_Init();     // Initialize RTI timer
  SWL_Init();     // Standard initialization for switches and LEDs
  SEG_Init();     // Standard initializaton for 7-seg displays

  EnableInterrupts;                                    // Ensure our board will respond to interrupt signals.
  LCD_Init();                                          // My current LCD drivers need RTI and interrupts. //FIXME
  LCD_StringJustify(0, "PWMerator", eLCD_Just_Center); // Top line, centered

  // Set up User Interface
  SWL_RegisterEvent(eTop, eDown, IncFrequency);
  SWL_RegisterEvent(eBottom, eDown, DecFrequency);
  SWL_RegisterEvent(eRight, eDown, IncDuty);
  SWL_RegisterEvent(eLeft, eDown, DecDuty);
  SWL_RegisterEvent(eMiddle, eDown, SwitchChannel);

  PTJ_InitButton(ePTJ_Btn0, ePTJ_Rising, CycleDutyScale);
  PTJ_InitButton(ePTJ_Btn1, ePTJ_Rising, CycleFreqScale);

  RTI_RegisterEvent(1, UpdateSegs, 250);
  //RTI_RegisterEvent(2, UpdateLCD, 1000);

  //Time to start the party:
  UpdateFrequency();
  SwitchChannel();
  UpdateFrequency();
  SwitchChannel();

  UpdateLCD();

  /////////////////////////////////////////////////////////////////////////////
  // Main Program Loop
  /////////////////////////////////////////////////////////////////////////////

  for (;;)
  {
    asm WAI; // Wait for something interesting to happen
  }
}

/////////////////////////////////////////////////////////////////////////////
// Local Function Implementations
/////////////////////////////////////////////////////////////////////////////

// Generate 20 character string describing channel setting
// store in buffer (presumed to have at least 21 chars)
// Designed to be passed to LCD. Returns pointer to buffer.
// Selected means that this  is the currently controlled channel
char *SettingString(char *szBuffer, sPWMSetting s, char channel, int selected)
{
  char szScratch[256] = {0}; //For intermediate strings
  sprintf(szBuffer,"%c%c(%d):%s :%2d%%%c",
          selected?0b01111110:' ', channel, s.channel, 
          Freq2String(szScratch,s.frequency),
          s.duty,selected?0b01111111:' ');
  return szBuffer;
}

//Generate an 8 character (9 w/null terminator)
//string describing a frequency
char * Freq2String (char *szBuffer, long int freq)
{
  float mantissa = 0.0f;
  char szUnit[4] = "";
  char szMant[5] = "";
  if(freq/1000000l) //Mega
  {
    strcpy(szUnit,"MHz");
    mantissa = freq/1.0e6f;
  }
  else if (freq/1000l) //Kilo
  {
    strcpy(szUnit,"kHz");
    mantissa = freq/1.0e3f;
  }
  else //No multiplier
  {
    strcpy(szUnit,"  Hz");
    mantissa = (float) freq;
  }
  sprintf(szBuffer,"%4.3g %s", mantissa, szUnit);
  return szBuffer;
}

// Convert an eFreqInc (power of 10) to a long int
long int FreqInc2Freq(eFreqInc inc)
{
  // Probably can do this with math, but a lookup is fine
  switch (inc)
  {
  case e10Hz:
    return 10l;
    break;
  case e100Hz:
    return 100l;
    break;
  case e1KHz:
    return 1000l;
    break;
  case e10KHz:
    return 10000l;
    break;
  case e100KHz:
    return 100000l;
    break;
  default:
    return 1l;
    break; // e1Hz or anything else
  }
}

//String describing the current frequency increment
char *FreqInc2String(char *szBuffer, eFreqInc inc)
{
  switch (inc)
  {
  case e10Hz:
    strcpy(szBuffer, "  10 Hz");
    break;
  case e100Hz:
    strcpy(szBuffer, " 100 Hz");
    break;
  case e1KHz:
    strcpy(szBuffer, "  1 kHz");
    break;
  case e10KHz:
    strcpy(szBuffer, " 10 kHz");
    break;
  case e100KHz:
    strcpy(szBuffer, "100 kHz");
    break;
  default:
    strcpy(szBuffer, "   1 Hz");
    break; // e1Hz or anything else
  }
  return szBuffer;
}

// Update the Frequency of current Channel
void UpdateFrequency()
{
  sPWMSetting s = appSet.selectedChannel?PWMb:PWMa;
  DisableInterrupts;
  PWM_Init(s.channel, s.frequency,
       ePWM_8Bit,ePWM_High,ePWM_Percent);
  // Changing frequency might have changed the duty, so...
  UpdateDuty();
  EnableInterrupts;
}

// Update the duty of current Channel
void UpdateDuty()
{
  sPWMSetting s = appSet.selectedChannel?PWMb:PWMa;
  PWM_SetDuty(s.channel,s.duty);
  UpdateLCD();
}

// Event Handlers for Switches

void IncFrequency() // Increment freqency by freqIncrement
{
  switch (appSet.selectedChannel)
  {
  case 0: // Channel A
    PWMa.frequency += FreqInc2Freq(appSet.freqIncrement);
    if (PWMa.frequency > MAXFREQ)
      PWMa.frequency = MAXFREQ;
    break;
  case 1: // Channel B
    PWMb.frequency += FreqInc2Freq(appSet.freqIncrement);
    if (PWMb.frequency > MAXFREQ)
      PWMb.frequency = MAXFREQ;
    break;
  }
  UpdateFrequency();
}

void DecFrequency() // Decrement frequency by freqIncrement
{
  switch (appSet.selectedChannel)
  {
  case 0: // Channel A
    PWMa.frequency -= FreqInc2Freq(appSet.freqIncrement);
    if (PWMa.frequency < MINFREQ)
      PWMa.frequency = MINFREQ;
    break;
  case 1: // Channel B
    PWMb.frequency -= FreqInc2Freq(appSet.freqIncrement);
    if (PWMb.frequency < MINFREQ)
      PWMb.frequency = MINFREQ;
    break;
  }
  UpdateFrequency();
}

void IncDuty() // Increment duty by dutyIncrement
{
  switch (appSet.selectedChannel)
  {
  case 0: // Channel A
    PWMa.duty += appSet.dutyIncrement;
    if (PWMa.duty > 99)
      PWMa.duty = 99;
    break;
  case 1: // Channel B
    PWMb.duty += appSet.dutyIncrement;
    if (PWMb.duty > 99)
      PWMb.duty = 99;
    break;
  }
  UpdateDuty();
}

void DecDuty() // Decrement duty by dutyIncrement
{
  switch (appSet.selectedChannel)
  {
  case 0: // Channel A
    PWMa.duty -= appSet.dutyIncrement;
    if (PWMa.duty < 1)
      PWMa.duty = 1;
    break;
  case 1: // Channel B
    PWMb.duty -= appSet.dutyIncrement;
    if (PWMb.duty < 1)
      PWMb.duty = 1;
    break;
  }
  UpdateDuty();
}

void SwitchChannel() // Toggle between controlling A or B channels
{
  // Trinary op cantrip for bit flip.
  appSet.selectedChannel = appSet.selectedChannel ? 0 : 1;
  UpdateLCD();
}

// Event Handlers for J port Interrupts

void CycleFreqScale() // Change the increment for frequency changes
{
  // Basically just a simple state machine iterating over our enum
  switch (appSet.freqIncrement)
  {
  case e1Hz: // 1
    appSet.freqIncrement = e10Hz;
    break;
  case e10Hz: // 10
    appSet.freqIncrement = e100Hz;
    break;
  case e100Hz: // 100
    appSet.freqIncrement = e1KHz;
    break;
  case e1KHz: // 1,000
    appSet.freqIncrement = e10KHz;
    break;
  case e10KHz: // 10,000
    appSet.freqIncrement = e100KHz;
    break;
  default: // 100,000 or anything else
    appSet.freqIncrement = e1Hz;
    break;
  }
  UpdateLCD();
}

void CycleDutyScale() // Change the increment for duty changes
{
  // Same state machine idea as above
  switch (appSet.dutyIncrement)
  {
  case e1pc:
    appSet.dutyIncrement = e5pc;
    break;
  case e5pc:
    appSet.dutyIncrement = e10pc;
    break;
  default: // e10pc or anything else
    appSet.dutyIncrement = e1pc;
    break;
  }
  UpdateLCD();
}

// Event Handlers for RTI

void UpdateLCD() // Display current settings and state to LCD
{
  char szScratch[255] = {0};
  DisableInterrupts;
  sprintf(szBuffer,"+/-%s +/-%2d%%",
      FreqInc2String(szScratch,appSet.freqIncrement),
      appSet.dutyIncrement);
  LCD_StringJustify(1,szBuffer,eLCD_Just_Left);
  LCD_StringJustify(2,
    SettingString(szBuffer,PWMa,'A',!appSet.selectedChannel),
    eLCD_Just_Left);
  LCD_StringJustify(3,
    SettingString(szBuffer,PWMb,'B',appSet.selectedChannel),
    eLCD_Just_Left);
  EnableInterrupts;
}

void UpdateSegs() // Display current chan/duty and frequency to segs,leds
{
  float mantissa = 0;   // Used for frequency in SI scale (3 digits)
  int intissa = 0;      // Integral part of mantissa
  unsigned char dp = 0; // After which digit is decimal

  // Which of our two channels is currently the active one?
  sPWMSetting chan = appSet.selectedChannel ? PWMb : PWMa;
  // First of all, put which channel we're looking at on top leftmost
  SEG_Normal(0, appSet.selectedChannel ? 0xB : 0xA,eSEG_DP_On);
  // Now put the two digits of the duty on the top rightmost
  SEG_Normal(2, chan.duty / 10, eSEG_DP_Off);
  SEG_Normal(3, chan.duty % 10, eSEG_DP_Off);

  // Now, throw the frequency on the bottom ones
  // First, clear the LEDs, as we'll use them to indicate multiplier
  SWL_ClearLEDs(eAllLEDs);

  // Now, figure out our scale
  if (chan.frequency / 1000000l) // Mega scale
  {
    mantissa = chan.frequency / 1000000.0f;
    // Turn on Green LED for "megaHz"
    SWL_SetLEDs(eGreen);
  }
  else if (chan.frequency / 1000l) // Kilo scale
  {
    mantissa = chan.frequency / 1000.0f;
    // Turn on Yellow LED for "kiloHz"
    SWL_SetLEDs(eYellow);
  }
  else // no scale
  {
    mantissa = chan.frequency;
    // Turn on Red LED for "Hz"
    SWL_SetLEDs(eRed);
  }

  if(mantissa > 99) // Three digits
    {
    // No need for decimal (decimal after 3rd)
    dp = 2;
    intissa = (int)mantissa;
    }
  else if ((int)mantissa > 9) //Two digits
    {
    // Decimal after second
    dp = 1;
    intissa = (int)(mantissa * 10);
    }
  else //1 digit
  {
    // Decimal after first
    dp = 0;
    intissa = (int)(mantissa * 100);
  }

  SEG_Normal(5,intissa/100,
          (dp==0)?eSEG_DP_On:eSEG_DP_Off);
  intissa %=100;
  SEG_Normal(6,intissa/10,
          (dp==1)?eSEG_DP_On:eSEG_DP_Off);
  intissa%=10;
  SEG_Normal(7,intissa,eSEG_DP_Off);
}
