#include "pwm.h"
#include "pll.h"
#include "rti.h"
long int const TRI_Amber = 0xFF6400,
               TRI_Aqua = 0x32FFFF,
               TRI_Black = 0x000000,
               TRI_Blue = 0x0000FF,
               TRI_Cyan = 0x00FFFF,
               TRI_Gold = 0xFFDE1E,
               TRI_Green = 0x00FF00,
               TRI_Jade = 0x00FF28,
               TRI_Magenta = 0xFF0014,
               TRI_Orange = 0xFF2800,
               TRI_Pink = 0xF25AFF,
               TRI_Purple = 0xB400FF,
               TRI_Red = 0xFF0000,
               TRI_Teal = 0x00FF78,
               TRI_White = 0xFFFFFF,
               TRI_Yellow = 0xFF9600;

long int const TRI_Rainbow[] = {TRI_Red,TRI_Orange,TRI_Yellow,
                   TRI_Green,TRI_Blue,TRI_Purple};

//Starts a 50% (approx) duty cycle on the specified pin.
//does not strive to optimize scale values to be exact by 
//factoring.  Rather, attempts to select finest resolution
//possible to reduce maximum error.
int PWM_Init(ePWM_Channel chan, // Which channel
             unsigned long int freq,// Frequency of waveform (hz)
             ePWM_Resolution res, // 8 or 16 bit?
             ePWM_DutyPolarity pol, // Is duty a 1 or a 0
             ePWM_Range range) // Percent or hex
{
    //Variables
    unsigned long int tickFactor = 0; //Number of bus cycles per single PWM cycle
    unsigned char prescale = 0; // Prescaler value (0-7)
    unsigned long int scale = 0; //Scale value (8 or 16-bit) ; 
    unsigned int period = 0; //Period will be defined as 100, 0xFF, or 0xFFFF

    //Initial checks
    if (gPLL_CurrentBusSpeed < 0) // PLL not set up yet
        return ePWM_Err_PLL;

    //(1) Calculate my tick facto for the selected frequency, range
    //    Tick factor is the number of bus frequency cycles for a 
    //    duty of 1 unit (percent or hex). Eg, how many bus cycles on
    //    for a duty of 1%.

    switch(range) //Period will be in uSec
    {
        case ePWM_Percent: 
            tickFactor = gPLL_CurrentBusSpeed /(freq * 100ul); 
            period = 100; 
            break;
        case ePWM_Hex:
            switch (res)
            {
                case ePWM_8Bit:
                    tickFactor =  gPLL_CurrentBusSpeed / (freq * 256ul); 
                    period = 0xFF;
                    break;
                case ePWM_16Bit:
                    tickFactor =  gPLL_CurrentBusSpeed / (freq * 65536ul); 
                    period = 0xFFFF;
                    break;
            }
    }
    //Can we even do this frequency at the specified resolution and range?
    if (!tickFactor) return ePWM_Err_FreqOutofRange;

    //(2) Calculate smallest prescale (0-7) that will permit a scale that fits 
    //    into the available register range (256 max for 8-bit, 65536 for 16-bit).
    //    Associated scale value is generated as a side effect.
    
    switch(res)
    {
        case ePWM_8Bit:
            while ((scale = (tickFactor / (0x01ul << prescale))) > 0xFF 
                        && prescale < 8)
                prescale++;
            if(scale > 0xFF) return ePWM_Err_FreqOutofRange;
            break; 
        case ePWM_16Bit:
            while ((scale = (tickFactor / (0x01ul << prescale))) > 0xFFFF 
                    && prescale < 8)
                prescale++;
            if(scale > 0xFFFF) return ePWM_Err_FreqOutofRange;
            break; 
    }
    //Can we even do this frequency at the specified resolution and range?
    if (prescale >= 8) return ePWM_Err_FreqOutofRange;

    //Ok, if we're here, we should be able to use the values we just calculated:
    //last term is just a quick and dirty '50%' (i.e. period/2).
    return PWM_InitChannel(chan,prescale,scale,res,pol,period,period>>1);
}

//Meant to be called from above.
int PWM_InitChannel(ePWM_Channel chan, // Which channel
             ePWM_Prescaler prescale,// Prescale from 0 - 7
             unsigned char scale,
             ePWM_Resolution res, // 8 or 16 bit?
             ePWM_DutyPolarity pol, // Is duty a 1 or a 0
             unsigned int period, // number of ticks in period
             unsigned int duty // number of ticks in duty
             )
{
    //Disable the channel while we're fooling around
    PWME &= ~(1<<chan);

    //Select prescaler for clock
    if(Chan2Clock(chan)) //Clock B
        PWMPRCLK = (PWMPRCLK & 0x0F) | (prescale << 4);
    else //Clock A
        PWMPRCLK = (PWMPRCLK & 0xF0) | (prescale);

    //Select scale for clock
    if(scale) //Non-zero means use SA/SB for that channel and set
    {
        //Turn on SA/SB for that channel
        PWMCLK |= (1 << chan);
        //Now, set the scaler (nb: automatically multiplied by 2, hence division)
        if(Chan2Clock(chan)) // Clock B
            PWMSCLB = scale/2;
        else // Clock A
            PWMSCLA = scale/2;
    }
    else //Not using SA/SB
        PWMCLK &= ~(1 << chan);

    //8 or 16 bit?
    if(res) switch (chan)//OK, 16 bit
    {
        case ePWM_Chan0:
            PWMCTL |= PWMCTL_CON01;
            PWMPER01 = period;
            if(pol) PWMPOL |= PWMPOL_PPOL0_MASK;
            else PWMPOL &= ~(PWMPOL_PPOL0_MASK);
            PWMDTY01 = duty;
            PWME |= PWME_PWME0_MASK;
        case ePWM_Chan2:
            PWMCTL |= PWMCTL_CON23;
            PWMPER23 = period;
            if(pol) PWMPOL |= PWMPOL_PPOL2_MASK;
            else PWMPOL &= ~(PWMPOL_PPOL2_MASK);
            PWMDTY23 = duty;
            PWME |= PWME_PWME2_MASK;
        case ePWM_Chan4:
            PWMCTL |= PWMCTL_CON45;
            PWMPER45 = period;
            if(pol) PWMPOL |= PWMPOL_PPOL4_MASK;
            else PWMPOL &= ~(PWMPOL_PPOL4_MASK);
            PWMDTY45 = duty;
            PWME |= PWME_PWME4_MASK;
        case ePWM_Chan6:
            PWMCTL |= PWMCTL_CON67;
            PWMPER67 = period;
            if(pol) PWMPOL |= PWMPOL_PPOL6_MASK;
            else PWMPOL &= ~(PWMPOL_PPOL6_MASK);
            PWMDTY67 = duty;
            PWME |= PWME_PWME6_MASK;

        //case ePWM_chan1: ePWM_chan3: ePWM_chan5: ePWM_chan7:
        default: //Invalid channel for 16-bit
            return ePWM_ERR_InvalidChannel;
    }

    // Set period, polarity, duty, then enable
   else switch(chan) //8-bit
    {
        case ePWM_Chan0:
            PWMPER0 = period;
            if(pol) PWMPOL |= PWMPOL_PPOL0_MASK;
            else PWMPOL &= ~(PWMPOL_PPOL0_MASK);
            PWMDTY0 = duty;
            PWME |= PWME_PWME0_MASK; break;
        case ePWM_Chan1:
            PWMPER1 = period;
            if(pol) PWMPOL |= PWMPOL_PPOL1_MASK;
            else PWMPOL &= ~(PWMPOL_PPOL1_MASK);
            PWMDTY1 = duty;
            PWME |= PWME_PWME1_MASK; break;
        case ePWM_Chan2:
            PWMPER2 = period;
            if(pol) PWMPOL |= PWMPOL_PPOL2_MASK;
            else PWMPOL &= ~(PWMPOL_PPOL2_MASK);
            PWMDTY2 = duty;
            PWME |= PWME_PWME2_MASK; break;
        case ePWM_Chan3:
            PWMPER0 = period;
            if(pol) PWMPOL |= PWMPOL_PPOL3_MASK;
            else PWMPOL &= ~(PWMPOL_PPOL3_MASK);
            PWMDTY3 = duty;
            PWME |= PWME_PWME3_MASK; break;
        case ePWM_Chan4:
            PWMPER0 = period;
            if(pol) PWMPOL |= PWMPOL_PPOL4_MASK;
            else PWMPOL &= ~(PWMPOL_PPOL4_MASK);
            PWMDTY4 = duty;
            PWME |= PWME_PWME4_MASK; break;
        case ePWM_Chan5:
            PWMPER5 = period;
            if(pol) PWMPOL |= PWMPOL_PPOL5_MASK;
            else PWMPOL &= ~(PWMPOL_PPOL5_MASK);
            PWMDTY5 = duty;
            PWME |= PWME_PWME5_MASK; break;
        case ePWM_Chan6:
            PWMPER6 = period;
            if(pol) PWMPOL |= PWMPOL_PPOL6_MASK;
            else PWMPOL &= ~(PWMPOL_PPOL6_MASK);
            PWMDTY6 = duty;
            PWME |= PWME_PWME6_MASK; break;
        case ePWM_Chan7:
            PWMPER7 = period;
            if(pol) PWMPOL |= PWMPOL_PPOL7_MASK;
            else PWMPOL &= ~(PWMPOL_PPOL7_MASK);
            PWMDTY7 = duty;
            PWME |= PWME_PWME7_MASK; break;
        default: //Invalid channel for 8-bit
            return ePWM_ERR_InvalidChannel;

    }
    // All done.  Re-enable the channel
    PWME |= (1<<chan);
    return 0;
}

//Changes a given channel to a new duty
//valid range specified by resolution and range
int PWM_SetDuty(ePWM_Channel chan, unsigned int duty)
{
    switch(chan)
    {
        case ePWM_Chan0:
            if (duty > PWMPER0) return ePWM_ERR_DutyExceedsPeriod;
            PWMDTY0 = duty; break;
        case ePWM_Chan1:
            if (duty > PWMPER1) return ePWM_ERR_DutyExceedsPeriod;
            PWMDTY1 = duty; break;
        case ePWM_Chan2:
            if (duty > PWMPER2) return ePWM_ERR_DutyExceedsPeriod;
            PWMDTY2 = duty; break;
        case ePWM_Chan3:
            if (duty > PWMPER3) return ePWM_ERR_DutyExceedsPeriod;
            PWMDTY3 = duty; break;
        case ePWM_Chan4:
            if (duty > PWMPER4) return ePWM_ERR_DutyExceedsPeriod;
            PWMDTY4 = duty; break;
        case ePWM_Chan5:
            if (duty > PWMPER5) return ePWM_ERR_DutyExceedsPeriod;
            PWMDTY5 = duty; break;
        case ePWM_Chan6:
            if (duty > PWMPER6) return ePWM_ERR_DutyExceedsPeriod;
            PWMDTY6 = duty; break;
        case ePWM_Chan7:
            if (duty > PWMPER7) return ePWM_ERR_DutyExceedsPeriod;
            PWMDTY7= duty; break;
    }
    return 0;

}

//Helper function.  Maps channel to clock.  O is clock A, 1 is clock B
ePWM_Clock Chan2Clock(ePWM_Channel chan)
{
    return (chan/2) % 2;
}

// Drivers for the Tricolour LED
// Red - Channel 4, Green - 1, Blue - 0

// Initialize the tricolour to a hex colour (0xRRGGBB)
int TRI_Init(long int colour)
{
    //Initialize my three channels
    PWM_InitChannel(ePWM_Chan0,ePWM_PreSc4,50,
            ePWM_8Bit,ePWM_High,0xFF,colour&0x0000FF);
    PWM_InitChannel(ePWM_Chan1,ePWM_PreSc4,50,
            ePWM_8Bit,ePWM_High,0xFF,(colour&0x00FF00)>>8);
    PWM_InitChannel(ePWM_Chan4,ePWM_PreSc4,50,
            ePWM_8Bit,ePWM_High,0xFF,(colour&0xFF0000)>>16);
    return 0;
}

// Change the colour
int TRI_SetColour(long int colour)
{
    PWM_SetDuty(ePWM_Chan0,colour&0x0000FF);
    PWM_SetDuty(ePWM_Chan1,(colour&0x00FF00)>>8);
    PWM_SetDuty(ePWM_Chan4,(colour&0xFF0000)>>16);
    return 0;
}

//Cycle through a set of colours
//args are number of entries in array colours[],
//time is number of milliseconds to take to do the cycle
//depends on RTI
int TRI_Cycle(long int colours[], int count, int time)
{
    int i = 0; //Loop counter
    TRI_Init(colours[0]);
    for(i = 0; i < count; ++i)
    {
        if(i) TRI_SetColour(colours[i]);
        else TRI_Init(colours[i]);
        RTI_BlockingDelay(time/count);
    }
    return 0;
}
