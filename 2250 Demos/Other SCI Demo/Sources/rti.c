#include "rti.h"
#include <hidef.h>      /* common defines and macros */
#include "derivative.h" 
#include "swled.h"

//Current count of RTI events
volatile unsigned int rtiCount = 0;
//Number of RTI events between calling handler
volatile unsigned int rtiInterval = 1;
//Pointer to handler function
void (*rtiHandler)(void) = 0;


//Run RTI at 1ms intervals
void RTIInit(void)
{
    //Set RTI to decimal, divider 2000, mod8 counter (1 ms)
    RTICTL = 0b10010111;
    //Enable my interrupts
    CRGINT |= CRGINT_RTIE_MASK;
}

//Set a callback function and delay (in ms) between function
//being called during RTI interrupt
void RTISetCallback(void(*fp)(void), unsigned int count)
{
    rtiHandler = fp; //Function to run
    //A count of zero (illegal) is treated as a count of 1 (no delay).
    rtiInterval = count?count:1; // How many milliseconds between runs
}

//Special syntax for interupt handlers (unique to CodeWarrior, not standard C)
interrupt VectorNumber_Vrti void Vrti_ISR(void)
{
    CRGFLG = CRGFLG_RTIF_MASK; //clear flag;
    ++rtiCount;
    //Run rtiHandler if it is set and we are an even multiple of rtiInterval
    if (rtiHandler && !(rtiCount % rtiInterval))
        rtiHandler();
}