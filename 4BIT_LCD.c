	  #include <LPC21xx.H>
#include "delay_ms.h"

#define LCD_D 0xf<<14   //P0.14 to P0.17   d4 - d7
#define RS 1<<12          //P0.12
#define E 1<<13           //P0.13

void LCD_INIT(void);
void LCD_CMD(unsigned char);
void LCD_DATA(unsigned char);
void LCD_INTEGER(int n) ;
void LCD_STRING(unsigned char *s);


void LCD_INIT(void){
IODIR0|=LCD_D|RS|E;
LCD_CMD(0x01); //Clear the lc display
LCD_CMD(0x02); //Move the cursor to the home position
LCD_CMD(0x0c); //display on cursor off
LCD_CMD(0x28); //two row display
LCD_CMD(0x80); //selecting the starting address of the DDRAM
}

void LCD_CMD(unsigned char cmd){
IOCLR0=LCD_D; //clearing the data pins
IOSET0=(cmd&0xf0)<<10;  //writing the command in the data pins
IOCLR0=RS;  //selecting the command register
IOSET0=E;  //latching the data pin informating which means wexecuting the command
delay_ms(2);  //internal operation
IOCLR0=E;  //de-latching for the next instruction to execute


IOCLR0=LCD_D; //clearing the data pins
IOSET0=(cmd&0x0f)<<14;  //writing the command in the data pins
IOCLR0=RS;  //selecting the command register
IOSET0=E;  //latching the data pin informating which means wexecuting the command
delay_ms(2);  //internal operation
IOCLR0=E;  //de-latching for the next instruction to execute
}

void LCD_DATA(unsigned char d){
IOCLR0=LCD_D; //clearing the data pins
IOSET0=(d&0xf0)<<10;  //writing the command in the data pins
IOSET0=RS;  //selecting the command register
IOSET0=E;  //latching the data pin informating which means wexecuting the command
delay_ms(2);  //internal operation
IOCLR0=E;  //de-latching for the next instruction to execute


IOCLR0=LCD_D; //clearing the data pins
IOSET0=(d&0x0f)<<14;  //writing the command in the data pins
IOSET0=RS;  //selecting the command register
IOSET0=E;  //latching the data pin informating which means wexecuting the command
delay_ms(2);  //internal operation
IOCLR0=E;  //de-latching for the next instruction to execute
}

void LCD_INTEGER(int n) {
    unsigned char arr[7];  // <-- semicolon added
    int i = 0;            // Use int for safer loop control
    int j;

    if (n == 0) {
        LCD_DATA('0');
        return;
    }

    if (n < 0) {
        LCD_DATA('-');
        n = -n;
    }

    // Extract digits into arr[] in reverse order
    while (n > 0) {
        arr[i++] = n % 10;
        n = n / 10;
    }

    // Print digits in correct order
    for (j = i - 1; j >= 0; j--) {
        LCD_DATA(arr[j] + '0');  // Convert digit to ASCII
    }
}


void LCD_STR(unsigned char *s){
 
  while(*s){
   LCD_DATA(*s++);
  }

}