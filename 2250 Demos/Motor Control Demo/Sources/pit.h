/////////////////////////////////////////////////////////////////////////////
// Processor:     MC9S12XDP512
// Bus Speed:     20 MHz (Requires Active PLL)
// Author:        AJ Armstrong
// Details:       Functions associated with the use of the PIT timer.
// Revision History
//      Created:  Oct 2023
//      Rev. 01: Ported from Carlos' version, as I can't seem to find mine.
/////////////////////////////////////////////////////////////////////////////

typedef enum ePIT_Channel
{
    ePIT_CH0 = 0b00000001,
    ePIT_CH1 = 0b00000010,
    ePIT_CH2 = 0b00000100,
    ePIT_CH3 = 0b00001000
}ePIT_Channel;

typedef enum ePIT_MicroTimer
{
    ePIT_MT1 = 1,
    ePIT_MT0 = 0
}ePIT_MicroTimer;

typedef enum ePIT_Interrupt
{
    ePIT_IEN = 1,
    ePIT_IDIS = 0
}ePIT_Interrupt;

//Initialize a PIT Channel
void PIT_InitChannel(ePIT_Channel ch, ePIT_MicroTimer mt, ePIT_Interrupt ie);

//Configures the specified channel for a 1 millisecond delay.
void PIT_Set1msDelay(ePIT_Channel ch);

//Configures the specified channel for a microsecond scale delay
void PIT_SetDelay(ePIT_Channel ch, unsigned int us);

//Millisecond-scale blocking delay
void PIT_Sleep(ePIT_Channel ch, unsigned int ms);

//Enable the PIT subsystem (usually called after configuratio)
void PIT_Start(void);

//Configure a microsecond-scale delay on the specified channel
//NB: Not reliable because too fast if us<20 or so.
void PIT_Delay_us(ePIT_Channel ch, unsigned int us);