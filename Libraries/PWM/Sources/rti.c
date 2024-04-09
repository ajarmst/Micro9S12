#include "rti.h"
#include <hidef.h> /* common defines and macros */
#include "derivative.h"

//Current count of RTI events
volatile unsigned int rtiCount = 0;

// Array of rtiEvents
volatile rtiEvent rtiEvents[RTIEVENTCOUNT];
// Pointer to handler function
void (*rtiHandler)(void) = (void (*)())0; // Casting to null ptr to
                                          // remove warning.
// Run RTI at 1ms intervals
void RTI_Init(void)
{
    int i = 0; // Loop counter
    // Initialize the rtiEvents array
    for (i = 0; i < RTIEVENTCOUNT; ++i)
    {
        rtiEvents[i].period = 0;               // Illegal period
        rtiEvents[i].function = (void (*)())0; // Null poiner
    }
    // Set RTI to decimal (bit 7), divider 2000, mod8 counter (1 ms)
    // 16 Mhz / 2000 (bits 6:4, see datasheet for RTR) / 8 (bits 3:0)
    RTICTL = 0b10010111;
    // Enable my interrupts
    CRGINT |= CRGINT_RTIE_MASK;
}

//Use RTI for a millisecond-scale blocking delay (used in LCD code)
void RTI_BlockingDelay(unsigned int delay) //Blocking delay in msec
{
    static unsigned int delayEnd = 0;
    delayEnd = rtiCount + delay; //Rticount at end of delay
    while(rtiCount != delayEnd) asm wai; //Need to let events happen.
}

// Set a callback function and delay (in ms) between function
// being called during RTI interrupt
// TODO: consider using an array of callbacks so I can set more than 1.
// ie: void RTI_SetCB(event number,function, period in ms)
// where event number references an array of structs containing function and period.
// A period of zero will be interpreted as disabling the event
void RTI_RegisterEvent(int eventNo, void (*fp)(void), unsigned int period)
{
    if (eventNo < 0 || eventNo >= RTIEVENTCOUNT)
        return;                       // Invalid
    rtiEvents[eventNo].function = fp; // Function to run
    rtiEvents[eventNo].period = period; // How many milliseconds between runs
}

// Special syntax for interupt handlers (unique to CodeWarrior, not standard C)
interrupt VectorNumber_Vrti void Vrti_ISR(void)
{
    int i = 0;                 // Loop counter
    CRGFLG = CRGFLG_RTIF_MASK; // clear flag;
    ++rtiCount;
    // Run rtiHandler if it is set and we are an even multiple of rtiInterval
    for (i = 0; i < RTIEVENTCOUNT; ++i) {
      if (rtiEvents[i].function && //If event has a function,
          rtiEvents[i].period && //and a non-zero period
          !(rtiCount % rtiEvents[i].period)) //and current time evenly divisible by period
        rtiEvents[i].function(); //then call the function.
    }
}
