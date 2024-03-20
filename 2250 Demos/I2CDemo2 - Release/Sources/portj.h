/////////////////////////////////////////////////////////////////////////////
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:       Functions associated with the 
//                use of Port J interrupts.
// Revision History
//      Created:  Oct 2023
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef PORTJH
#define PORTJH

//Functions to call when we trigger the interrupt
extern volatile void (*PTJ_Handlers[2])();

typedef enum ePTJ_Button
{
    ePTJ_Btn0 = 0,
    ePTJ_Btn1 = 1
} ePTJ_Button;

typedef enum ePTJ_Trigger
{
    ePTJ_Falling = 0,
    ePTJ_Rising = 1
} ePTJ_Trigger;

//Initialize button with associated edge, handler

void PTJ_InitButton(
    ePTJ_Button ptjBut,
    ePTJ_Trigger ptjTrig,
    void(*handler)());
#endif