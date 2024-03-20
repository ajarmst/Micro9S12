#ifndef SCIH
#define SCIH

//Library functions for the Serial Communication Interface (SCI)

typedef unsigned int uint;
typedef unsigned char byte;

typedef enum SCIBaud
  {
    SCI_9600,
    SCI_19200

  } SCI_Baud;

void SCI_Init(SCI_Baud Baud);
void SCI_TxByte(byte c);
byte SCI_RxByte();
void SCI_TxString(char sz[]);

#endif
