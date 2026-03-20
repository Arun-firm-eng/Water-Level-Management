#include <lpc21xx.h>


typedef unsigned char U8;
typedef signed   char S8;
typedef unsigned short U16;
typedef signed   short S16;
typedef unsigned int  U32;
typedef signed   int  S32;
typedef float  F32;
typedef double F64;  
//defines for pin function selection
#define SCL_EN  0x00000010
#define SDA_EN  0x00000040

//defines for I2C_SPEED Configuration
#define CCLK  	60000000  //Hz
#define PCLK  	CCLK/4	//Hz
#define I2C_SPEED 100000	//Hz
#define LOADVAL   ((PCLK/I2C_SPEED)/2)

//bit defines for I2CONSET sfr

#define   AA_BIT 2
#define   SI_BIT 3
#define  STO_BIT 4
#define  STA_BIT 5
#define I2C_EN 6
void i2c_init(void)
{
 // Config the pins p0.4 & p0.6
 PINSEL0|=SCL_EN|SDA_EN;
 
 // Config the I2SCLL & I2SCLH low and high period
 I2SCLL=LOADVAL;
 I2SCLH=LOADVAL;

 // Enabling the i2c interface
 I2CONSET=1<<I2C_EN;
}
void i2c_start(void)
{
 // Generating start condition
 I2CONSET=1<<STA_BIT;

 // Waiting for SI flag to set
 while((I2CONSET>>SI_BIT)&1==0);

 // Clearing the STA bit
 I2CONCLR=1<<STA_BIT;
}

void i2c_restart(void)
{
 // Generating start condition
 I2CONSET=1<<STA_BIT;

 // Clearing the SI flag
 I2CONCLR=1<<SI_BIT;

 // Waiting for SI flag to set
 while((I2CONSET>>SI_BIT)&1==0);

 // Clearing the STA bit
 I2CONCLR=1<<STA_BIT;
}

void i2c_stop(void)
{
  // Generating stop condition
 I2CONSET=1<<STO_BIT;

  // Clearing the SI flag
 I2CONCLR=1<<SI_BIT;

 // Automatically STO_BIT will be cleared
}

void i2c_write(U8 DAT)
{
 // Assigning the data byte
 I2DAT=DAT;

 // Clearing the SI_BIT to start the writing
 I2CONCLR=1<<SI_BIT;

 // Waiting to finish writing
 while((I2CONSET>>SI_BIT)&1==0);
}

U8 i2c_nack(void)
{
  //Config NO ACK
  I2CONCLR=1<<AA_BIT;

  // Clearing the SI_BIT to start the writing
 I2CONCLR=1<<SI_BIT;

 // Waiting to finish reading
 while((I2CONSET>>SI_BIT)&1==0);

 return I2DAT;
}
U8 i2c_masterack(void)

{    

    I2CONSET = 0x04; //Assert Ack

	I2CONCLR = 1<<SI_BIT;

    while(((I2CONSET>>SI_BIT)&1)==0);

    I2CONCLR = 0x04; //Clear Assert Ack

	 return I2DAT;

}    
void i2c_dev_write(U8 SL_ADDR,U8 DWA,U8 DAT)
{
 i2c_start();
 i2c_write(SL_ADDR<<1);     // SL_ADDR + W
 i2c_write(DWA);
 i2c_write(DAT);
 i2c_stop();
 delay_ms(10);
}

U8 i2c_dev_read(U8 SL_ADDR,U8 DWA)
{
 U8 DAT;
 // Dummy write :
 i2c_start();
 i2c_write(SL_ADDR<<1);    // SL_ADDR + W
 i2c_write(DWA);

 i2c_restart();
 i2c_write(SL_ADDR<<1|1);  // SL_ADDR +R

 // NO acknowledgement
 DAT=i2c_nack();

 i2c_stop();

 return DAT;
}

void i2c_pagewrite(U8 SL_ADDR,U8 DWA,U8 *P,U8 D_BYTE)
{
 U8 i;
 i2c_start();
 i2c_write(SL_ADDR<<1); // SL_ADDR + W
 i2c_write(DWA);

 for(i=0;i<D_BYTE;i++)
 i2c_write(P[i]);

 i2c_stop();
 delay_ms(10);
}
unsigned char bcd_hex(unsigned char ch)
{
  int tens = (ch>>4)&0x0f;
  int ones = ch&0x0f;
  return tens*10+ones;
}
void i2c_pageread(U8 slaveAddr,U8 rBuffStartAddr,U8 *p,U8 nBytes)

{    U8 ch;

    U8 i;

    i2c_start();    

  i2c_write(slaveAddr<<1); //slaveAddr + w

    i2c_write(rBuffStartAddr);	//rBuffAddr

    i2c_restart();    

    i2c_write(slaveAddr<<1|1); //slaveAddr + r

    for(i=0;i<nBytes-1;i++)

    {
     ch=(i2c_masterack());
	p[i]=ch;    
   																								                                                                                                                                                                                         	 
    }

    p[i]=(i2c_nack());

    i2c_stop();
}