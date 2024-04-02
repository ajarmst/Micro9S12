#include <hidef.h>      /* common defines and macros */
#include "derivative.h" /* derivative-specific definitions */
#include "sci.h"

void SCI_Init(eSCI_Baud baud, eSCI_Int ie)
{
  switch (baud)
  {

  case eSCI_9600:
    SCI0BD = 130; // 9600 Baud is 20 M / (9600 * 16) = 130.2
    break;

  case eSCI_19200:
    SCI0BD = 65; // 19200 Baud is 20 M / (19200 * 16) = 65.1
    break;

  case eSCI_115200:
    SCI0BD = 11; // 115,200 Baud is 20 M / (115,200 * 16) = 10.9
  }
  SCI0CR1 = 0b00000000; // Use 8N1 Framing (the default)
  SCI0CR2 = 0b00001100; // Enable Tx/Rx on SCI0 (my dB9 port), no interrupts

  // Set up interrupts if needed
  switch (ie)
  {
  case eSCI_IRxEnable:
    SCI0CR2_RIE = 1;
    break;
  case eSCI_ITxEnable:
    SCI0CR2_TIE = 1;
    break;
  case esCI_IBothEnable:
    SCI0CR2_RIE = 1;
    SCI0CR2_TIE = 1;
  }
}

void SCI_TxByte(byte c) // blocking!
{
  // Wait for the register to be empty
  while (!SCI0SR1_TDRE)
    ;
  // Send it
  SCI0DRL = c;
}

byte SCI_RxByte() // blocking!
{
  // Wait for a byte to be available
  while (!SCI0SR1_RDRF)
    ;
  // get it
  return SCI0DRL;
}

void SCI_TxString(char sz[])
{
  int point = 0;
  while (sz[point]) // Until I get to the 0 at the end
  {
    SCI_TxByte(sz[point]);
    ++point;
  }
}
