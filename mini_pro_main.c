#include<lpc21xx.h>
#include "delay.h"
#include "UART_header.h"
#include "rtc_header.h"
#include "4BIT_LCD_header.h"
#define MT1 (1<<18)
#define TRIG (1<<6)
#define ECHO (1<<7)
u8 dis;
u8 flag=0;

void alertanddrive(u8 water_lvl)
{							                          
 uart0_str("AT\r\n");
 delay_ms(300);

 uart0_str("AT+CMGF=1\r\n");
 delay_ms(300);

if((water_lvl<10)&& (flag==0))
{
IOCLR0|=MT1;
uart0_str("AT+CMGS=\"+916382727887\"\r\n"); 
 delay_ms(300);
uart0_str("Tank filled,turned OFF!!\r\n");
 uart0_tx(0X1A);
 flag=1;
  delay_ms(300);
}
else if((water_lvl>30)&&(flag))
{
 
 flag=0;
 uart0_str("AT+CMGS=\"+916382727887\"\r\n"); 
 delay_ms(300);

uart0_str("Tank is empty,turned ON:\r\n");
uart0_tx(0X1A);

IOSET0|=MT1;
delay_ms(3000);
}

 delay_ms(500);
}


u8 sense_waterlvl(void)
{
    unsigned int duration_us;  
   
    IOCLR0 = TRIG;
    //delay_mcs(2);

    IOSET0 = TRIG;
    delay_mcs(10);
    IOCLR0 = TRIG;

  
    while (!(IOPIN0 & ECHO)); 

  
    T1TCR = 0x02; 
    //T1TCR = 0x00;
    //T1TC = 0;
    T1TCR = 0x01; 

    
    while (IOPIN0 & ECHO);

    
    T1TCR = 0x00;
    duration_us = T1TC; 

   
    dis = (u8)(duration_us / 58U);

    uart0_str("\r\ndistance:");
    uart0_int(dis);
    delay_ms(300);
    return dis;
}

void rtc_dis(u8 n)

{

	u8 min;
	u8 hr;
	u8 sec;	
 lcd_cmd(0X01);
 delay_ms(10);
 
 if(n<10)
 {
  lcd_str(" TANK FILLED ON:");
 }
 else if(n>30)
 {
  lcd_str("TANK EMPTY ON:");

 }	


	 lcd_cmd(0xC0);
    delay_ms(2);

    hr = i2c_eeprom_read(0x68, 0x02); 
    lcd_data(((hr >> 4) & 0x0F) + '0');
    lcd_data((hr & 0x0F) + '0');
    lcd_data(':');

    min = i2c_eeprom_read(0x68, 0x01);
    lcd_data(((min >> 4) & 0x0F) + '0');
    lcd_data((min & 0x0F) + '0');
    lcd_data(':');

    sec = i2c_eeprom_read(0x68, 0x00); 
    lcd_data(((sec >> 4) & 0x0F) + '0');
    lcd_data((sec & 0x0F) + '0');


}


int main()
{
 u8 water_lvl;
  T1PR = 15-1;
// 
// IODIR0|=MT1|TRIG;
// IOCLR0|= MT1;
// init_i2c(); 
// lcd_init();
 uart0_config();
//
// lcd_str(" AUTOMATIC AQUA SENSE WATER LVL:");
// 
// delay_sec(2);
//
 while(1)
 {
  water_lvl=sense_waterlvl();
//  delay_ms(100);
//
//  if((water_lvl<10)||(water_lvl>30))
//  {
//   rtc_dis(water_lvl);
//   alertanddrive(water_lvl);
//  
//  }
 }
}
