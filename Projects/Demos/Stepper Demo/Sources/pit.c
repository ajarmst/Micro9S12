#include "pit.h"
#include "derivative.h"
#include "pll.h"

//Cribbed and modified from Carlos Estay's version, as I seem to have
//lost my original somehow.

void PIT_InitChannel(ePIT_Channel ch, ePIT_MicroTimer mt, ePIT_Interrupt ie)
{
    if(mt)
        PITMUX |= ch;
    else
        PITMUX &= ~ch;

    if(ie)
        PITINTE |= ch;
    else
        PITINTE &= ~ch;

    PITCE |= ch;     //Enable channel    
}
//---------------------------------------------------------------------------

// Configure  channel to a 1 ms event, fix connection to micro-timer1 
/// @param ch The channel to be configured
void PIT_Set1msDelay(ePIT_Channel ch)
{
    unsigned long int timeTicks = gPLL_CurrentBusSpeed / 1000;

    /*This part is only necessary if the bus speed is ever greater than 64MHZ (very unlikely)
    meaning that is getting close to maximum for 16-bit register (65535)*/
    if(timeTicks > 64000)
    {
        PITMTLD1 = 1;
        timeTicks /= 2;
    }
    else
    {
        PITMTLD1 = 0;
    } 

    //Check if channel is not already enabled
    if(!(PITCE & ch))
    {
        //If not enabled, connect to micro-timer1 with interrupt disabled
        PIT_InitChannel(ch, ePIT_MT1, ePIT_IDIS);
    }  
    switch (ch)
    {//load the time ticks into the channel to use with the delay
    case ePIT_CH0:
        PITLD0 = (unsigned int)timeTicks - 1;
        break;

    case ePIT_CH1:
        PITLD1 = (unsigned int)timeTicks - 1;
        break;

    case ePIT_CH2:
        PITLD2 = (unsigned int)timeTicks - 1;
        break;

    case ePIT_CH3:
        PITLD3 = (unsigned int)timeTicks - 1;
        break;                        
    
    default:
        break; 
    }
}

//Configures the specified channel for a microsecond scale delay
void PIT_SetDelay(ePIT_Channel ch, unsigned int us)
{
    unsigned  long timeTicks = gPLL_CurrentBusSpeed / 1000000 * us;
     //Check if channel is not already enabled
    if(!(PITCE & ch))
    {
        //If not enabled, connect to micro-timer1 with interrupt disabled
        PIT_InitChannel(ch, ePIT_MT1, ePIT_IDIS);
    }     
    switch (ch)
    {
    case ePIT_CH0:
        PITLD0 = (unsigned int)timeTicks - 1;
        break;

    case ePIT_CH1:
        PITLD1 = (unsigned int)timeTicks - 1;
        break;

    case ePIT_CH2:
        PITLD2 = (unsigned int)timeTicks - 1;
        break;

    case ePIT_CH3:
        PITLD3 = (unsigned int)timeTicks - 1;
        break;                        
    
    default:
        break; 
    }
}
//---------------------------------------------------------------------------

// Blocking delay function in milliseconds

void PIT_Sleep(ePIT_Channel ch, unsigned int ms)
{
    int i;
    PIT_Set1msDelay(ch); //configure 1[ms] event

    /*Since the timer auto-reloads the counter, such counter could be 
    anywere, this operation reloads the value so it can start a fresh count-down
    */
    PITFLT |= ch;     //Force load counter;

    PITTF = ch;       //clear flag, in case already active;

    if(!(PITCFLMT & PITCFLMT_PITE_MASK))
    {
        PIT_Start();
    }
    for (i = 0; i < ms; i++)
    {
        while(!(PITTF & ch)); //wait for flag to become active
        PITTF = ch;         //clear flag;   
    }
}
//---------------------------------------------------------------------------

// This enables the PIT. It is recommened to be called last. 
void PIT_Start()
{
    PITCFLMT |= PITCFLMT_PITE_MASK;   
}

//---------------------------------------------------------------------------

/// Microsecond-scale delay (for 10s of mics)
void PIT_Delay_us(ePIT_Channel ch, unsigned int usDelay)
{
    unsigned  int timeTicks = gPLL_CurrentBusSpeed / 1000000 * usDelay;
     //Check if channel is not already enabled
    if(!(PITCE & ch))
    {
        //If not enabled, connect to micro-timer1 with interrupt disabled
        PIT_InitChannel(ch, ePIT_MT1, ePIT_IDIS);
    }     
    switch (ch)
    {
    case ePIT_CH0:
        PITLD0 = (unsigned int)timeTicks - 1;
        break;

    case ePIT_CH1:
        PITLD1 = (unsigned int)timeTicks - 1;
        break;

    case ePIT_CH2:
        PITLD2 = (unsigned int)timeTicks - 1;
        break;

    case ePIT_CH3:
        PITLD3 = (unsigned int)timeTicks - 1;
        break;                        
    
    default:
        break; 
    }

    PITFLT |= ch;     //Force load counter
    PITTF = ch;       //clear flag, in case already active;
    PIT_Start();
    while(!(PITTF & ch)); //Killing in favour of interrupts
}