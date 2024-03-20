#ifndef PWMH
#define PWMH

#include <hidef.h>      // Common defines and macros
#include "derivative.h" // Derivative-specific definitions
///////////////////////////////
//Type Definitions
///////////////////////////////

//I use negative return values to indicate errors
typedef enum ePWM_Error
{
    ePWM_Err_InvalidArgs = -1, //At least one argument not valid
    ePWM_Err_PLL = -2, //PLL not configured
    ePWM_Err_FreqOutofRange = -3, //selected frequency not available
    ePWM_ERR_InvalidChannel = -4,  //i.e trying 16 bit on invalid channel
    ePWM_ERR_DutyExceedsPeriod = -5
} ePWM_Error;

//Which PWM Channel
typedef enum ePWM_Channel
{
    ePWM_Chan0 = 0,
    ePWM_Chan1 = 1,
    ePWM_Chan2 = 2,
    ePWM_Chan3 = 3,
    ePWM_Chan4 = 4,
    ePWM_Chan5 = 5,
    ePWM_Chan6 = 6,
    ePWM_Chan7 = 7
} ePWM_Channel;

//Which clock
typedef enum ePWM_Clock
{
    ePWM_ClockA = 0,
    ePWM_ClockB = 1
} ePWM_Clock;

//Prescaler Setting for Clocks A, B
typedef enum ePWM_Prescaler
{
    ePWM_PreSc1 = 0,
    ePWM_PreSc2 = 1,
    ePWM_PreSc4 = 2,
    ePWM_PreSc8 = 3,
    ePWM_PreSc16 = 4,
    ePWM_PreSc32 = 5,
    ePWM_PreSc64 = 6,
    ePWM_PreSc128 = 7,
} ePWM_Prescaler;

//Is a given channel using A/B or SA/SB
typedef enum ePWM_ClockSel
{
    ePWM_Clock_Unscaled = 0,
    ePWM_Clock_Scaled = 1
} ePWM_ClockSel;

//What polarity is the duty part of the cycle?
typedef enum PWM_DutyPolarity
{
    ePWM_Low = 0,
    ePWM_High = 1
} ePWM_DutyPolarity;

//What range of duties? (percent is 0 - 100, hex is 0 - 255)
typedef enum ePWM_Range
{
    ePWM_Percent = 0, //0-100
    ePWM_Hex = 1 //0-255 or 0-65535
} ePWM_Range;

//8-bit or 16-bit?
typedef enum ePWM_Resolution
{
    ePWM_8Bit = 0,
    ePWM_16bit = 1
} ePWM_Resolution;


//Macros

//Constants

// Tricolour LED colours (some of these from adafruit drivers)

extern long int const TRI_Amber,
               TRI_Aqua,
               TRI_Black,
               TRI_Blue,
               TRI_Cyan,
               TRI_Gold,
               TRI_Green,
               TRI_Jade,
               TRI_Magenta,
               TRI_Orange,
               TRI_Pink,
               TRI_Purple,
               TRI_Red,
               TRI_Teal,
               TRI_White,
               TRI_Yellow;

extern long int const TRI_Rainbow[];

//Functions

//Starts a 50% (approx) duty cycle on the specified pin.
int PWM_Init(ePWM_Channel chan, // Which channel
             unsigned int freq,// Frequency of waveform (best attempt)
             ePWM_Resolution res, // 8 or 16 bit?
             ePWM_DutyPolarity pol, // Is duty a 1 or a 0
             ePWM_Range range); // Percent or hex
             

//The helper function the above would call 
int PWM_InitChannel(ePWM_Channel chan, // Which channel
             ePWM_Prescaler prescale,// Prescale from 0 - 7
             unsigned char scale,
             ePWM_Resolution res, // 8 or 16 bit?
             ePWM_DutyPolarity pol, // Is duty a 1 or a 0
             unsigned int period, // number of ticks in period
             unsigned int duty); // number of ticks in duty
             
//Changes a given channel to a new duty
//valid range specified by resolution and range
int PWM_SetDuty(ePWM_Channel chan, unsigned int duty);

//Helper to determine clock from channel
ePWM_Clock Chan2Clock(ePWM_Channel chan);

// Drivers for the Tricolour LED
// Red - Channel 4, Green - 1, Blue - 0

// Initialize the tricolour to a hex colour (0xRRGGBB)
int TRI_Init(long int colour);

// Change the colour
int TRI_SetColour(long int colour);

//Cycle through a set of colours
//args are number of entries in array colours[],
//time is number of milliseconds to take to do the cycle
int TRI_Cycle(long int colours[], int count, int time);

#endif