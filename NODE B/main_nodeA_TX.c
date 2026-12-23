/* main_nodeA_TX.c */
#include "header.h"
#include "types.h"

#include "i2c.h"

#include "i2c_eeprom.h"
main(){	
	CAN2_MSG m1;
	u8 hr,min,sec;
	//m2;
	can2_init();
	init_i2c(); 
	i2c_eeprom_write(0x68,0x00,0x00);//Seconds
	i2c_eeprom_write(0x68,0x01,0x09);//Minutes
	i2c_eeprom_write(0x68,0x02,0x02);//Time
	/*sending data frame*/
	m1.id=0x000001AF;
	m1.rtr=0;//data frame	
	/*m2.id=0x5;
	m2.dlc=7;
	m2.rtr=1;*/
	while(1)
		{
		m1.dlc=3;
		hr=i2c_eeprom_read(0X68,0X02);
		min=i2c_eeprom_read(0X68,0X01);
		sec=i2c_eeprom_read(0X68,0X00);
		m1.byteA=hr<<16|min<<8|sec;
		m1.byteB=0;		
		can2_tx(m1);//data-frame
		delay_ms(1000);
		/*can2_tx(m2);//remote frame
		delay_ms(2000);*/
		//can2_rx(&m2);
		}
}
