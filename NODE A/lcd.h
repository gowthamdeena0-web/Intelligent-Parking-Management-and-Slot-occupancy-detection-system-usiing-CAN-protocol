//lcd.h
#ifndef LCD_H
#define LCD_H

typedef unsigned int U32;
typedef unsigned char U8;
typedef signed char S8;
typedef float F32;

void delay_milliseconds(U32);
void LCD_INIT(void);
void LCD_COMMAND(U8);
void LCD_DATA(U8);

void LCD_STR(U8 *);
void LCD_INTEGER(int);
void Float_display(F32);

#endif
