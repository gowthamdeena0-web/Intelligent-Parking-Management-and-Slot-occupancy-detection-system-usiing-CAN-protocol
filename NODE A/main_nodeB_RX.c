NODE 1
MAIN RECEIVER

#include<LPC21XX.h>
#include "header.h"
#include "lcd.h"

#define IR1 1<<6   //P0.6 AS INPUT
#define IR2 1<<7  //P0.7 AS INPUT 

void lcd_display(unsigned char);//FUNCTION DECLARATIONS

main()
{
    unsigned char hr,min,sec;
    int slot=8;

    CAN2_MSG m1;
    CAN2_MSG m2;

    m2.id=0x101;
    m2.rtr=0;
    m2.dlc=1;
    m2.byteA=0x01;

    LCD_INIT();
    can2_init();

    IODIR0 &=~IR1|IR2;//P0.6 &P0.7 AS INPUT PINS

    LCD_COMMAND(0x80);
    LCD_STR((U8 *)"SMART PARKING");

    LCD_COMMAND(0xc5);
    LCD_STR((U8 *)"AND");

    LCD_COMMAND(0x94);
    LCD_STR((U8 *)"SLOT OCCUPANCY");

    LCD_COMMAND(0xD4);
    LCD_STR((U8 *)"DETECTION SYSTEM");

    delay_milliseconds(3000);

    LCD_COMMAND(0x01);
    LCD_COMMAND(0x02);
    LCD_COMMAND(0x80);
    LCD_STR((U8 *)"TOTAL SLOT:8");

    while(1)
    {
         //CHECKING FOR IR SENSOR(ENTRY) DETECTS OR NOT.IF DETECTS COUNT--
        if((IOPIN0&IR1)==0)
        {
            if(slot>0)
            {
                slot--;

                lcd_display(slot);

                can2_rx(&m1);

                if(m1.id==0x000001AF)
                {
                    hr   = (m1.byteA >>16)& 0xFF;
                    min  = (m1.byteA >> 8) & 0xFF;
                    sec  = (m1.byteA & 0xFF);

                    LCD_COMMAND(0x94);

                    LCD_DATA((hr/16)+48);
                    LCD_DATA((hr%16)+48);

                    LCD_DATA(':');

                    LCD_DATA((min/16)+48);
                    LCD_DATA((min%16)+48);

                    LCD_DATA(':');

                    LCD_DATA((sec/16)+48);
                    LCD_DATA((sec%16)+48);
					LCD_STR(" PM");
                }

                can2_tx(m2);

                LCD_COMMAND(0xd4);
                LCD_STR((U8 *)"GATE OPEN ");

                delay_milliseconds(3000);

                LCD_COMMAND(0xd4);
                LCD_STR((U8 *)"GATE CLOSE");
            }

            delay_milliseconds(300);
        }
         //CHECKING FOR IR SENSOR 2(EXIT) DETECTS OR NOT.IF DETECTS COUNT++

        if((IOPIN0&IR2)==0)
        {
            if(slot<6)
            {
                slot++;

                lcd_display(slot);

                can2_tx(m2);

                LCD_COMMAND(0xd4);
                LCD_STR((U8 *)"GATE OPEN ");

                delay_milliseconds(3000);

                LCD_COMMAND(0xd4);
                LCD_STR((U8 *)"GATE CLOSE");
            }

            delay_milliseconds(300);
        }
    }
}
//Displaying available slots
void lcd_display(unsigned char n)
{
    LCD_COMMAND(0xc0);

    LCD_STR((U8 *)"AVAILABLE SLOT:");

    LCD_DATA(n+48);
}
