#include<lpc21xx.h>
#define LCD_D 0XFF<<0
#define RS 1<<8
#define E 1<<9
void delay(int ms)
{
 unsigned int i;
 for(;ms>0;ms--)
 for(i=12000;i>0;i--);
}
void lcd_cmd(unsigned char cmd)
{
 IOCLR0=LCD_D;
 IOSET0=cmd;
 IOCLR0=RS;
 IOSET0=E;
 delay(2);
 IOCLR0=E;
}
void lcd_data(unsigned char d)
{
 IOCLR0=LCD_D;
 IOSET0=d;
 IOSET0=RS;
 IOSET0=E;		
 delay(2);
 IOCLR0=E;
}
void lcd_init(void)
{
 IODIR0=LCD_D|RS|E;
 lcd_cmd(0X01);
 lcd_cmd(0X02);
 lcd_cmd(0X0C);
 lcd_cmd(0X38);
  lcd_cmd(0X80);
}
void LCD_STR(unsigned char *s)
{
 while(*s)
 {
 lcd_data(*s++);
 }
}
 void LCD_INTEGER(int n)
 {
  unsigned char arr[5];
  signed char i=0;
  if(n==0)
  lcd_data('0');
  else
  {
   if(n<0)
   {
    lcd_data('-');
	n=-n;
   }
   while(n>0)
   {
    arr[i++]=n%10;
	n/=10;
   }
   for(i=i-1;i>=0;i--)
   {
    lcd_data(arr[i]+'0');
   }
  }
 }
