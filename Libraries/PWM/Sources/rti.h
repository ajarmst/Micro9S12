#ifndef RTIH
#define RTIH
#include <hidef.h>      /* common defines and macros */
#include "derivative.h" 

#define RTIEVENTCOUNT 10 /* number of events in event array*/

typedef void (*EventHandler)(void);

typedef struct rtiEvent
{
    unsigned int period;
    EventHandler function;
} rtiEvent;

extern volatile rtiEvent rtiEvents[RTIEVENTCOUNT];

extern volatile unsigned int rtiCount; // global counter incremented each time

void RTI_Init(void); //Set up RTI for 1 ms intervals, enable interrupts

void RTI_BlockingDelay(unsigned int delay); //Blocking delay in msec

//Register a void/void function to be called with a period in ms.
void RTI_RegisterEvent(int eventNo, void(*fp)(void), 
                        unsigned int period); //Tell the RTI to call a function when triggered

#endif