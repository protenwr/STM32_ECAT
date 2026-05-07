#include "config.h"
#include "s25lf.h"
#include "drv_spi.h"



/*
#define WREN        0x06    // Write Enable
#define WRDI        0x04    // Write Disable
#define RDSR        0x05    // Read Status Register
#define WRSR        0x01    // Write Status Register
#define READ        0x03    // Read Data Bytes
#define FAST_READ   0x0b    // Read Data Bytes at Higher Speed //Not used as as the 328 isn't fast enough
#define PP          0x02    // Page Program
#define SE          0xd8    // Sector Erase (4k)
//#define SE          0x20    // Sector Erase (4k)
#define BE          0x20    // Block Erase (64k)
#define CE          0xc7    // Erase entire chip
#define DP          0xb9    // Deep Power-down
#define RES         0xab    // Release Power-down, return Device ID
#define RDID        0x9F      // Read Manufacture ID, memory type ID, capacity ID
*/

#define WREN        0x06    /* Write Enable */
#define WRDI        0x04    /* Write Disable */ 
#define RDSR        0x05    /* Read Status Register */
#define WRSR        0x01    /* Write Status Register */
#define READ        0x03    /* Read Data Bytes  */
#define FAST_READ   0x0b    /* Read Data Bytes at Higher Speed //Not used as as the 328 isn't fast enough  */
#define PP          0x02    /* Page Program  */
#define SE          0x20    /* Sector Erase (4k)  */
#define BE          0xD8    /* Block Erase (64k)  */
#define CE          0xC7    /* Erase entire chip  */
#define DP          0xB9    /* Deep Power-down  */
#define RES         0xAb    /* Release Power-down, return Device ID */
#define RDID        0x9F      /* Read Manufacture ID, memory type ID, capacity ID */

void S25_waitforit(char sel);

void S25_SFlashInit(void)
{
	S25_CS_INIT(); //폰트
	S25_CS_H();

    //S25_SpiInit();
    //S25_waitforit(0);

    //S25_CS_INIT2();   //데이타
    S25_CS_H2();
    S25_CS_H3();	
        
	S25_SpiInit();
    S25_waitforit(0);
    S25_waitforit(1);
    S25_waitforit(2);    
}

void S25_CS_LO(unsigned int sel)
{
	if(sel==0)  S25_CS_L();
    else if(sel==1) S25_CS_L2();
    else if(sel==2) S25_CS_L3();
}

void S25_CS_HI(unsigned int sel)
{
	if(sel==0)  S25_CS_H();
    else if(sel==1)   S25_CS_H2();
    else if(sel==2)   S25_CS_H3();
}

unsigned int S25_Stat(char sel)
{
	unsigned int s;

	S25_CS_LO(sel);
	S25_SendByte(RDSR);
	s=S25_SendByte(0);
	S25_CS_HI(sel);
	return s;
}



void S25_waitforit(char sel)
{
	unsigned int s = S25_Stat(sel);

	while ((s & 0x01) == 0x01)
	{
		//check if WIP bit is 1
		s = S25_Stat(sel);
	}
}

// Must be done to allow erasing or writing
void S25_write_enable(char sel)
{
	S25_CS_LO(sel);
	S25_SendByte(WREN);
	S25_CS_HI(sel);
	S25_waitforit(sel);
}

void S25_erase_4k(unsigned long loc, char sel)
{
	S25_waitforit(sel);
	S25_write_enable(sel);

	S25_CS_LO(sel);
	S25_SendByte(SE);
	S25_SendByte(loc>>16);
	S25_SendByte(loc>>8);
	S25_SendByte(loc & 0xFF);
	S25_CS_HI(sel);
	S25_waitforit(sel);
}

void S25_erase_64k(unsigned long loc, char sel)
{
	S25_waitforit(sel);
	S25_write_enable(sel);

	S25_CS_LO(sel);
	S25_SendByte(BE);
	S25_SendByte(loc>>16);
	S25_SendByte(loc>>8);
	S25_SendByte(loc & 0xFF);
	S25_CS_HI(sel);
	S25_waitforit(sel);
}



 void S25_erase_all(char sel)
 {
	S25_waitforit(sel);
	S25_write_enable(sel);
	S25_CS_LO(sel);
	S25_SendByte(CE);
	S25_CS_HI(sel);
	S25_waitforit(sel);
}



void S25_read(unsigned long loc, uint8_t* array, unsigned long length, char sel)
{
	S25_CS_LO(sel);
	S25_SendByte(READ);
	S25_SendByte(loc>>16);
	S25_SendByte(loc>>8);
	S25_SendByte(loc & 0xff);

	for (int i=0; i<length;i++)
	{
		array[i]=S25_SendByte(0);  //send the data

	}
	S25_CS_HI(sel);
}


void S25_write(unsigned long loc, uint8_t* array, unsigned long length, char sel)
{
    unsigned long cnt = 0;
    unsigned long writecnt = 0;

    while(1)
    {
        S25_write_enable(sel);
        S25_waitforit(sel);

        S25_CS_LO(sel);
        S25_SendByte(PP);
        S25_SendByte(loc>>16);
        S25_SendByte(loc>>8);
        S25_SendByte(loc & 0xff);
         
        if(length > 256)
        {
            cnt = 256;
            length -= 256;
        }
        else
        {
            cnt = length;
            length = 0;
        }
        
        for (unsigned long i=0; i<cnt; i++)
            S25_SendByte(array[writecnt++]);

        S25_CS_HI(sel);
        S25_waitforit(sel);
        
        loc += 256;

        if(cnt == 0)    break;
    }
}

 



void S25_write_reg(unsigned char w, char sel)
{
	S25_CS_LO(sel);
	S25_SendByte(WRSR);
	S25_SendByte(w);
	S25_CS_HI(sel);
}


void S25_read_info(unsigned char *pBuf, char sel)
{
	S25_CS_LO(sel);;
	S25_SendByte(0x9F);

	unsigned char m=  S25_SendByte(0);
	unsigned char t = S25_SendByte(0);
	unsigned char c = S25_SendByte(0);

	S25_CS_HI(sel);

	pBuf[0] = m;
	pBuf[1] = t;
	pBuf[2] = c;

	S25_waitforit(sel);
}


void S25_res_protect(char sel)
{
	S25_CS_LO(sel);
	S25_SendByte(0xAB);
	S25_CS_HI(sel);
}


/*
void S25_SFlashInit(void)
{
	S25_CS_INIT();
	S25_CS_H();
	
	S25_SpiInit();
}

unsigned int S25_Stat(void)
{
	unsigned int s;
	
	S25_CS_L();
	S25_SendByte(RDSR);
	s=S25_SendByte(0);
	S25_CS_H();
	return s;
}



void S25_waitforit(void)
{
	unsigned int s = S25_Stat();

	while ((s & 0x01) == 0x01)
	{ 
		//check if WIP bit is 1

		s = S25_Stat();
	}
}

// Must be done to allow erasing or writing
void S25_write_enable()
{
	S25_CS_L();
	S25_SendByte(WREN);
	S25_CS_H();
	S25_waitforit();
}

void S25_erase_4k(unsigned long loc)
{
	S25_waitforit(); 
	S25_write_enable();

	S25_CS_L();
	S25_SendByte(SE);
	S25_SendByte(loc>>16);
	S25_SendByte(loc>>8);
	S25_SendByte(loc & 0xFF);
	S25_CS_H();
	S25_waitforit(); 
}

void S25_erase_64k(unsigned long loc)
{
	S25_waitforit(); 
	S25_write_enable();

	S25_CS_L();
	S25_SendByte(SE);
	S25_SendByte(loc>>16);
	S25_SendByte(loc>>8);
	S25_SendByte(loc & 0xFF);
	S25_CS_H();
	S25_waitforit();  
}



 void S25_erase_all()
 {
	S25_waitforit(); 
	S25_write_enable();
	S25_CS_L();
	S25_SendByte(CE);
	S25_CS_H();
	S25_waitforit();
}



void S25_read(unsigned long loc, uint8_t* array, unsigned long length)
{
	S25_CS_L();
	S25_SendByte(READ);           
	S25_SendByte(loc>>16);   
	S25_SendByte(loc>>8);
	S25_SendByte(loc & 0xff);

	for (int i=0; i<length+1;i++)
	{
		array[i]=S25_SendByte(0);  //send the data

	}
	S25_CS_H();
}



void S25_write(unsigned long loc, uint8_t* array, unsigned long length)
{

	if (length>255)
	{
		unsigned long reps=length>>8;
		unsigned long length1;
		unsigned long array_count;
		unsigned long first_length;
		unsigned remainer0=length-(256*reps);
		unsigned long locb=loc;


		for (int i=0; i<(reps+2);i++)
		{
			if (i==0)
			{
				length1=256-(locb & 0xff);
				first_length=length1;
				if (length1==0){i++;}
				array_count=0;
			}

			if (i>0 && i<(reps+1))
			{
				locb= first_length+loc+(256*(i-1));;

				array_count=first_length+(256*(i-1));
				length1=255;
			}
			
			if (i==(reps+1))
			{
				locb+=(256);
				array_count+=256;
				length1=remainer0;
				if (remainer0==0){break;}
			}


			S25_write_enable(); 
			S25_waitforit();
			
			S25_CS_L();
			S25_SendByte(PP);
			S25_SendByte(locb>>16);
			S25_SendByte(locb>>8);
			S25_SendByte(locb & 0xff);

			for (unsigned long i=array_count; i<(length1+array_count+1) ; i++)
			{
				S25_SendByte(array[i]); 
			}

			S25_CS_H();
			S25_waitforit();
		}
	}

	if (length<=255)
	{
		if (((loc & 0xff)!=0) | ((loc & 0xff)<length))
		{
			unsigned char remainer = loc & 0xff;
			unsigned char length1 =256-remainer;
			unsigned char length2 = length-length1;
			unsigned long page1_loc = loc;
			unsigned long page2_loc = loc+length1;

			S25_write_enable(); 
			S25_waitforit();
			S25_CS_L();
			S25_SendByte(PP);
			S25_SendByte(page1_loc>>16);
			S25_SendByte(page1_loc>>8);
			S25_SendByte(page1_loc & 0xff);

			for (int i=0; i<length1;i++)
			{
				S25_SendByte(array[i]); 
			}

			S25_CS_H();
			S25_waitforit();
			S25_write_enable(); 

			S25_waitforit();

			S25_CS_L();
			S25_SendByte(PP);
			S25_SendByte(page2_loc>>16);
			S25_SendByte(page2_loc>>8);
			S25_SendByte(page2_loc & 0xff);

			for (int i=length1; i<length+1;i++)
			{
				S25_SendByte(array[i]); 
			}

			S25_CS_H();
			S25_waitforit();
		}
		else
		{
			S25_write_enable();
			S25_waitforit();
			S25_CS_L();
			S25_SendByte(PP);
			S25_SendByte(loc>>16);
			S25_SendByte(loc>>8);
			S25_SendByte(loc & 0xff);

			for (int i=0; i<length+1;i++)
			{
				S25_SendByte(array[i]); 
			}

			S25_CS_H();
			S25_waitforit();
		}
	}
}




void S25_write_reg(unsigned char w)
{
	S25_CS_L();
	S25_SendByte(WRSR);
	S25_SendByte(w);
	S25_CS_H(); 
}


void S25_read_info(unsigned char *pBuf)
{
	S25_CS_L();
	S25_SendByte(0x9F);
    
	unsigned char m=  S25_SendByte(0);
	unsigned char t = S25_SendByte(0);  
	unsigned char c = S25_SendByte(0);  
    
	S25_CS_H();

	pBuf[0] = m;
	pBuf[1] = t;
	pBuf[2] = c;
	
	S25_waitforit();
}


void S25_res_protect(void)
{
	S25_CS_L();
	S25_SendByte(0xAB);
	S25_CS_H(); 
}
*/


