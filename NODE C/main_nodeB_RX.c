/* main_nodeB_RX.c */
#include<LPC21XX.H>
#include"header.h"
void servo_init(void);
void delay(unsigned int);
main(){	
	
	CAN2_MSG m2;
	can2_init();
	servo_init();
	while(1){
	
			can2_rx(&m2);
			if(m2.id==0x101)
			{	
			  PWMMR5=60000;
			  PWMLER=(1<<5);
			  delay(3000);
			  PWMMR5=120000;
			  PWMLER=(1<<5);
			  delay(3000);
			}
}
		
}
void servo_init(void)
{
    PINSEL1 |= (1 << 10);
    PWMTCR = (1 << 1);
    PWMMR0 = 12000000;
    PWMMR5 = 60000;
    PWMMCR = (1 << 1);
    PWMPCR = (1 << 13);
    PWMLER = (1 << 0) | (1 << 5);
    PWMTCR = (1 << 0) | (1 << 3);
}
void delay(unsigned int ms)
{
T0PR=15000-1;
T0TCR=0X01;
while(T0TC<ms);
T0TCR=0X03;
T0TCR=0X00;
}
