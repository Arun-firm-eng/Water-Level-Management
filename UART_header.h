#include <lpc21xx.h>
void uart0_config(void)
{
 PINSEL0|=0X05; // SELECTING P0.0 AS TX_D AND P0.1 AS RX_D
 U0LCR=0X83; // DLAB = 1 AND 8N1 DATA FRAME
 U0DLL=97; // 9600 BAUD RATE
 U0DLM=0;  
 U0LCR=0X03; // DLAB =0 
}

void uart0_tx (unsigned char tx_byte)
{
 while(!(U0LSR&(1<<5))); //WAITING TILL THR TO EMPTY
 U0THR=tx_byte;
}
unsigned char uart0_rx (void)
{
 while((U0LSR&1)==0); //WAITING TILL RBR TO RECEIVE
 return U0RBR;
}
void uart0_str(unsigned char *str)
{
 while(*str)
 {
  uart0_tx(*str++);
 }
}
void uart0_int(int n)
 {
  unsigned char arr[12];
  signed char i=0;
  if(n==0)
  uart0_tx('0');
  else
  {
   if(n<0)
   {
    uart0_tx('-');
	n=-n;
   }
   while(n>0)
   {
    arr[i++]=n%10;
	n/=10;
   }
   for(i=i-1;i>=0;i--)
   {
    uart0_tx(arr[i]+'0');
   }
  }
 }
