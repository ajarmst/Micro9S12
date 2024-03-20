#ifndef SCIH
#define SCIH

// Library functions for the Serial Communication Interface (SCI)

typedef unsigned int uint;
typedef unsigned char byte;

typedef enum eSCI_Baud
{
  eSCI_9600,
  eSCI_19200,
  eSCI_115200
} eSCI_Baud;

typedef enum eSCI_Int
{
  eSCI_IAllDisable = 0,
  eSCI_IRxEnable,
  eSCI_ITxEnable,
  esCI_IBothEnable
} eSCI_Int;

void SCI_Init(eSCI_Baud Baud, eSCI_Int ie);
void SCI_TxByte(byte c);
byte SCI_RxByte();
void SCI_TxString(char sz[]);

#endif
