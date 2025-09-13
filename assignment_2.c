#include<reg52.h>
#define LEDLen 6
#define mode 0x03;
unsigned char xdata *CAddr=0xe100;
unsigned char xdata *OUTBIT=0xe101;
unsigned char xdata *CLK164=0xe102;
unsigned char xdata *DAT164=0xe102;
unsigned char xdata *IN=0xe103;
unsigned char LEDBuf[6];
void Delay(unsigned char CNT);
void DisplayLED();
unsigned char GetKey(); 
unsigned char TestKey();
code unsigned char LEDMAP[] = {  
  0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07,
  0x7f, 0x6f, 0x77, 0x7c, 0x39, 0x5e, 0x79, 0x71
};

code unsigned char KeyTable[] = { 
           0x00, 0x01, 0x04, 0x07 ,
           0x0f, 0x02, 0x05, 0x08,
           0x0e, 0x03, 0x06, 0x09 ,
           0x0d, 0x0c, 0x0b, 0x0a ,
           0x10,0x11,0x12,0x13,0x14,
           0x15,0x16,
};


void main()
{  unsigned char data a;
   *CAddr = mode;
   LEDBuf[0] = 0x3f;
   LEDBuf[1] = 0x5b;
   LEDBuf[2] = 0x3f;
   LEDBuf[3] = 0x06;
   LEDBuf[4] = 0x5b;
   LEDBuf[5] = 0x07;

   while (1) {
     DisplayLED();
      if (TestKey())
	  {for(a=0;a<5;a++)
	  LEDBuf[a] = LEDBuf[a+1];
	  LEDBuf[5] = LEDMAP[GetKey() & 0x0f];
   	   }
   }
}
void Delay(unsigned char CNT){
  unsigned char i;
  while (CNT-- !=0)
    for (i=100; i !=0; i--);
}

void DisplayLED()  ʾ Ӻ   
{
  unsigned char i, j;
  unsigned char Pos;
  unsigned char LED;

  Pos = 0x20;
  for (i = 0; i < LEDLen; i++) {
      	  *OUTBIT = 0;
      	  LED = LEDBuf[i];
    for (j = 0; j < 8; j++) {
      if (LED & 0x80) *DAT164 = 1; else *DAT164 = 0;
      *CLK164 = *CLK164|0x02;
      *CLK164 = *CLK164&0xfd;
      LED <<= 1;
    }
    *OUTBIT = Pos;
    Delay(1);
    Pos >>= 1;
  }
}

unsigned char TestKey()	
{			
   *OUTBIT = 0;         
   return (~*IN & 0x0f);
}

unsigned char GetKey()	
{
  unsigned char Pos;	
  unsigned char i;	
  unsigned char k;	

  i = 6;		   ̹       
  Pos = 0x20;           
  do {
    *OUTBIT = ~ Pos;	
    Pos >>= 1;		
    k = ~*IN & 0x0f;	
  } while ((--i != 0) && (k == 0));


  if (k != 0) {			   
    i *= 4;
    if (k & 2)			   
      i += 1;
    else if (k & 4)		   
      i += 2;
    else if (k & 8)		   
      i += 3;
    *OUTBIT = 0;		   
    do Delay(10); while (TestKey());

    return(KeyTable[i]);  	        Ӧ   ֵļ   
  } else return(0xff);		       뷵  
}
