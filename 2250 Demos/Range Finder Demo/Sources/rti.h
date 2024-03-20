#ifndef RTIH
#define RTIH
#include <hidef.h>      /* common defines and macros */
#include "derivative.h" 

#define RTIEVENTCOUNT 10 /* number of events in event arrayy*/

typedef struct rtiEvent
{
    unsigned int period;
    void(*function)(void);
} rtiEvent;

extern volatile rtiEvent rtiEvents[RTIEVENTCOUNT];

extern volatile unsigned int rtiCount; // global counter incremented each time
//Note: extern just means that this variable exists but is defined elsewhere
extern volatile unsigned int rtiInterval; // How freqently (in ms) to run the callback

void RTI_Init(void); //Set up RTI for 1 ms intervals, enable interrupts

//Register a void/void function to be called with a period in ms.
void RTI_RegisterEvent(int eventNo, void(*fp)(void), 
                        unsigned int period); //Tell the RTI to call a function when triggered

#endif