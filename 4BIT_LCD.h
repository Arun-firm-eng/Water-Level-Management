	  #include <LPC21xx.h>
#include "delay.h"

// LCD pins P0.14–P0.17 (D4–D7), P0.12 (RS), P0.13 (E)
#define LCD_D   (0xF << 14)
#define RS      (1 << 12)
#define E       (1 << 13)

//--------------------------------------
// Send command in 4-bit mode
//--------------------------------------
void lcd_cmd(unsigned char cmd)
{
    IOCLR0 = LCD_D;                       
    IOSET0 = ((cmd >> 4) & 0x0F) << 14;   // Upper nibble
    IOCLR0 = RS;
    IOSET0 = E;
    delay_ms(1);
    IOCLR0 = E;

    IOCLR0 = LCD_D;
    IOSET0 = (cmd & 0x0F) << 14;          // Lower nibble
    IOCLR0 = RS;
    IOSET0 = E;
    delay_ms(1);
    IOCLR0 = E;
}

//--------------------------------------
// Send data (character)
//--------------------------------------
void lcd_data(unsigned char d)
{
    IOCLR0 = LCD_D;
    IOSET0 = ((d >> 4) & 0x0F) << 14;     // Upper nibble
    IOSET0 = RS;
    IOSET0 = E;
    delay_ms(1);
    IOCLR0 = E;

    IOCLR0 = LCD_D;
    IOSET0 = (d & 0x0F) << 14;            // Lower nibble
    IOSET0 = RS;
    IOSET0 = E;
    delay_ms(1);
    IOCLR0 = E;
}

//--------------------------------------
// LCD Initialization
//--------------------------------------
void lcd_init(void)
{
IODIR0 |= LCD_D | RS | E;
lcd_cmd(0x01); //Clear the lc display
lcd_cmd(0x02); //Move the cursor to the home position
lcd_cmd(0x0c); //display on cursor off
lcd_cmd(0x28); //two row display
lcd_cmd(0x80);  // Clear
    delay_ms(2);
}

//--------------------------------------
// Print integer on LCD
//--------------------------------------
void lcd_int(int n)
{
    unsigned char arr[10];
    int i = 0, j;

    if (n == 0) { lcd_data('0'); return; }

    if (n < 0) { lcd_data('-'); n = -n; }

    while (n > 0) {
        arr[i++] = (n % 10);
        n /= 10;
    }

    for (j = i - 1; j >= 0; j--)
        lcd_data(arr[j] + '0');
}

//--------------------------------------
void lcd_str(unsigned char *s)
{
    while (*s) lcd_data(*s++);
}

//--------------------------------------
int main()
{
    lcd_init();
    lcd_str("4bit LCD Working");

    lcd_cmd(0xC0);       // Move to 2nd line
    lcd_str("Value = ");
    lcd_int(1234);

    while (1);
}
