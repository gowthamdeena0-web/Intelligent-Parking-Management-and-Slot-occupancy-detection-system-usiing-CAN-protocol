#include<LPC21xx.h>
#define LCD_d 0xff<<14
#define RS 1<<11
#define E 1<<12

typedef unsigned int U32;
typedef unsigned char U8;
typedef signed char S8;
typedef float F32;
void LCD_INIT(void);
void LCD_COMMAND(U8);
void LCD_DATA( U8);

										 
void delay_milliseconds(U32 milliseconds)
{
	T0PR = 15000-1;
	T0TCR = 0X01;
	while(T0TC<milliseconds);
	T0TCR = 0x03;
	T0TCR = 0x00;
}



void LCD_INIT(void)
{
IODIR0=LCD_d|RS|E; //port0.0 to 0.9 as GPIO OUTPUT PIN
LCD_COMMAND(0x01);	//TO CLEAR THE DISPLAY
LCD_COMMAND(0x02);	// RETURN CURSOR TO THE HOME POSITION
LCD_COMMAND(0x0c);	//dISPLAY ON,CURSOR OFF
LCD_COMMAND(0x38);	//8BIT INTERFACE MODE
}

void LCD_COMMAND(U8 cmd)
{
IOCLR0=LCD_d;
IOSET0=cmd<<14;	 //assign command byte to the data pins
IOCLR0=RS;	 //command register is selected
IOSET0=E;
delay_milliseconds(2);
IOCLR0=E;
}

void LCD_DATA(U8 d)
{
IOCLR0=LCD_d;
IOSET0=d<<14;	 //assign databyte to the data pins
IOSET0=RS;	 //data register is selected
IOSET0=E;
delay_milliseconds(2);
IOCLR0=E;
}


void LCD_STR(U8 *s)
{
	while(*s)
		LCD_DATA(*s++);
}

void LCD_INTEGER(int n)
{
	S8 arr[5],i=0;
	if(n==0)
		LCD_DATA('0');
	else
	{
		   if(n<0)
		   {
				 LCD_DATA('-');
				 n=-n;
       }
	      while(n>0)
      	{
		     arr[i++]=n%10;
		     n=n/10;
        }
        for(--i;i>=0;i--)
   	      LCD_DATA(arr[i]+48);
  }
}
void Float_display(F32 f_val)
{
  U32 number;
  number = f_val;
  LCD_INTEGER(number);
  LCD_DATA('.');
  number=(f_val-number)*100;
  LCD_INTEGER(number);	
}

