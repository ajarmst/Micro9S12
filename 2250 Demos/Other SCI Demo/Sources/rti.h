#ifndef RTIH
#define RTIH
#include <hidef.h>      /* common defines and macros */
#include "derivative.h" 

extern volatile unsigned int rtiCount; // global counter incremented each time
//Note: extern just means that this variable exists but is defined elsewhere
extern volatile unsigned int rtiInterval; // How freqently (in ms) to run the callback

void RTIInit(void); //Set up RTI for 1 ms intervals, enable interrupts
void RTISetCallback(void(*fp)(void), unsigned int count); //Tell the RTI to call a function when triggered

#endif