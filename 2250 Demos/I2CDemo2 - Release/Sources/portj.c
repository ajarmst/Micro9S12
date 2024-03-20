#include <hidef.h>      /* common defines and macros */
#include "derivative.h" 
#include "portj.h"

//Initialize my two handlers.
volatile void (*PTJ_Handlers[2])() =  {(void(*)()) 0, (void(*)()) 0};

void PTJ_InitButton(
    ePTJ_Button ptjBut,
    ePTJ_Trigger ptjTrig,
    void (*handler)())
{
    // Clear any outstanding flags
    PTJ &= ptjBut;
    // Set as input
    DDRJ &= ~(ptjBut ? DDRJ_DDRJ1_MASK : DDRJ_DDRJ0_MASK);
    // Set edge
    if (ptjTrig) //Rising edge
        PPSJ |= ptjBut ? PPSJ_PPSJ1_MASK : PPSJ_PPSJ0_MASK;
    else //trailing edge
        PPSJ &= ~(ptjBut ? PPSJ_PPSJ1_MASK : PPSJ_PPSJ0_MASK);

    // Enable Interrupt
    PIEJ |= ptjBut ? PIEJ_PIEJ1_MASK : PIEJ_PIEJ0_MASK;

    //Assign handler
    PTJ_Handlers[ptjBut] = handler;
}

//Port J Interrupt handler
interrupt VectorNumber_Vportj void Vportj_ISR(void)
{
  if (PIFJ & PIFJ_PIFJ0_MASK)
  { // PJ0 Interupt
    if(PTJ_Handlers[0]) PTJ_Handlers[0]();
    PIFJ = PIFJ_PIFJ0_MASK; // clear flag;
  }
  if (PIFJ & PIFJ_PIFJ1_MASK)
  { // PJ1 interrupt
    if(PTJ_Handlers[1]) PTJ_Handlers[1]();
    PIFJ = PIFJ_PIFJ1_MASK; // clear flag;
  }
  // Wait a tiny bit to manage bouncing?
}