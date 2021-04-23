 #include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */

#include "lcd.h"
#include "timer.h"

/////////////////////////////////////////////////////////////////////////////
// Globals and Constants
/////////////////////////////////////////////////////////////////////////////


/////////////////////////////////////////////////////////////////////////////
// Function Implementations
/////////////////////////////////////////////////////////////////////////////

//Set up the Hitachi
//NOTE:  Assumes Timer already set up!
void LCD_Init (void)
{
  //Initial state of portH and portK pins
  DDRH = 0xFF;
  DDRK |= 0x07;
  LCD_EDown; //Idle state
  LCD_RWDown;
  LCD_RSDown;
  //Just like the algorithm in the part manual (see notes)
  //Wait for stable power, interface boot, then
  //Send first initialization Commands
  LCD_Inst_Delay(eLCD_Setup,100);
  //Wait for at least 4.1, then strobe
  LCD_Inst_Delay(eLCD_Setup, 15);
  //At least 100 microseconds (very conservative)
  //One last strobe
  LCD_Inst_Delay(eLCD_Setup, LCD_INST_DELAY_DEFAULT);

  //(Theoretically, my busy flag should now be available)
  LCD_Inst(eLCD_Setup);// We mean it as a command this time
  LCD_Inst(eLCD_Clear);
  LCD_Inst(eLCD_Entry_Mode_PFX
           | eLCD_EM_LtoR
           | ~eLCD_EM_Shift_Enabled);
  //AFter this, manual says we can use the busy flag.  No more delays.
  //Clear the display in case there's something lurking
  LCD_Clear();
}

//Simon's variant of above. Ported for some debugging
void LCD_Init_Simon (void)
{
  // use the timer for delays, not assembly delays
  //Timer_Init (20000000, Timer_Prescale_32, 0, 0, Timer_Pin_Disco); // 1.6us ticks

  PTH = 0x38;       // Function Set = 8 bit i.f., 2 line, 5 * 7

  LCD_EDown;        // not enabled
  LCD_RWDown;       // writing
  LCD_RSDown;       // command

  DDRK |= (0x07);     // set port K0:2 as outputs

  // all pins now are low
  // e could have been running a little high
  // cause delay to allow LCD to get it together
  // spec says 40ms after Vcc > 2.7V, but seems to need much longer
  (void)TMR_Sleep (100);

  // once
  LCD_EUp;
  LCD_EDown;
  (void)TMR_Sleep (15);

  // twice
  LCD_EUp;
  LCD_EDown;
  (void)TMR_Sleep (1);

  // busy flag valid now
  // 3rd time, after busy has completed (init)
  LCD_Inst (0x38);
  LCD_Inst (0x0c);     // Disp Control = Disp On, no cursor, no blink
  LCD_Inst (0x01);     // Clear Disp
  LCD_Inst (0x06);     // Entry Mode Set = inc + no disp shift
}

void LCD_Busy(void) //Block until LCD is accepting input
{
  byte inVal = 0; //Buffer for input
  //Uncomment below for debugging, convert busy flag detection
  // to simple delay loop.
  //{TMR_Sleep(LCD_INST_DELAY_DEFAULT); return;}

  LCD_RSDown; //RS = 0 Instruction
  LCD_RWUp; // RW = 1 Reading from

  do //Read current state
    {
      LCD_EUp;
      LCD_MicroDelay;
      inVal = PTH;
      LCD_EDown;
    }
  while(inVal & 0x80);
}

//Execute a command on the Hitachi, preceded by fixed delay in ms
void LCD_Inst_Delay (byte val, byte ms)
{
  TMR_Sleep(ms); //Wait specified

  LCD_RWDown;  //Writing
  LCD_RSDown; //Command

  PTH = val; //Put command on port H

  //Strobe Enable line to execute
  LCD_EUp;
  LCD_MicroDelay;
  LCD_EDown;
}


//Execute a command on the Hitachi paying attention to busy flag
void LCD_Inst (byte val)
{
  LCD_Busy(); //Wait until device is ready
  LCD_RWDown;  //Writing
  LCD_RSDown; //Command

  PTH = val; //Put command on port H

  //Strobe Enable line to execute
  LCD_EUp;
  LCD_MicroDelay;
  LCD_EDown;
}

//P/ass data to the Hitachi
void LCD_Data (byte val)
{
  LCD_Busy(); //Wait until device is ready
  LCD_RWDown; //Writing
  LCD_RSUp;  //Data

  PTH = val;  // Put data on the h port

  //Strobe the enable to latch data
  LCD_EUp;
  LCD_MicroDelay;
  LCD_EDown;
}

//Move to specified location (actual index)
void LCD_Addr (byte addr)
{
  LCD_Inst(eLCD_Set_DDAddr_PFX | addr);
}

//Go to specified location (inferred from col,row) 0,0 is top left
//This is the naive version. Discuss why it doesn't work
void LCD_AddrRC (byte row, byte col)
{
  byte addr = 0;
  //Sanitize input using modulus
  row %= LCD_ROWS;
  col %= LCD_COLS;

  //Start with offset to first cell on that row
  switch(row)
    {
    case 0: addr = 0x00; break;
    case 1: addr = 0x40; break;
    case 2: addr = 0x14; break;
    case 3: addr = 0x54; break;
    }
  //Add the column number to the offset to get the cell
  addr += col;
  LCD_Addr(addr);
}

void LCD_String (char szaddr[])
{
  int curr = 0; //Position counter
  while(szaddr[curr] && curr < 20)
    LCD_Data(szaddr[curr++]);
}

void LCD_StringRC ( byte row, byte col, char szaddr[])
{
  LCD_AddrRC(row,col);
  LCD_String(szaddr);
}

void LCD_DispControl (unsigned char curon, unsigned char blinkon)
{
  LCD_Inst(eLCD_Display_PFX
           | eLCD_DP_Display_On
           | curon ? eLCD_DP_Cursor_Visible : 0
           | blinkon ? eLCD_DP_Cursor_Blink : 0);
}

void LCD_Clear (void)
{
  LCD_Inst(eLCD_Clear);
}

void LCD_Home (void)
{
  LCD_Inst(eLCD_Home);
}

//Shift count spaces in direction (true is left)
//Pause is number of ms between each shift
void LCD_Shift (byte direction, byte count, byte pause)
{  // Turn on shifting
  int i = 0;
  LCD_Inst(eLCD_Entry_Mode_PFX
           | eLCD_EM_LtoR
           | eLCD_EM_Shift_Enabled);

// Shift
  for (i = 0; i < count; ++i)
    {
      LCD_Inst(eLCD_CursorShift_PFX
               | eLCD_CS_Shift_Display
               | direction ? eLCD_CS_RtoL : 0);
      TMR_Sleep(pause);
    }
  // Turn off shifting
  LCD_Inst(eLCD_Entry_Mode_PFX
           | eLCD_EM_LtoR
           | ~eLCD_EM_Shift_Enabled);
}

void LCD_CGAddr (unsigned char addr)
{

}

void LCD_CGChar (unsigned char cgAddr, unsigned char const * const cgData)
{

}
