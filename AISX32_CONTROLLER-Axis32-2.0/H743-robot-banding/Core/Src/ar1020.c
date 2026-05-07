#include <kmain.h>
#include "ar1020.h"



//#define LCD_WIDTH_SIZE       	        480//800
//#define LCD_HEIGHT_SIZE      	        800//480
//#define LCD_WIDTH_SIZE       	        800
//#define LCD_HEIGHT_SIZE      	        480

#define LCD_WIDTH_SIZE       	        768
#define LCD_HEIGHT_SIZE      	        1024
//typedef enum {false, true} bool;




#define CALIBRATE_RESOL         4096
#define CALIBRATE_INSET         512

#define TOUCH_AR1020_CMD_HEADER             0x55

#define GET_POINT_X(x)          ((x)*(LCD_WIDTH_SIZE/4096.0))
#define GET_POINT_Y(y)          ((y)*(LCD_HEIGHT_SIZE/4096.0))

//#define GET_POINT_X(x)          ((x)*LCD_WIDTH_SIZE/4096)
//#define GET_POINT_Y(y)          ((y)*LCD_HEIGHT_SIZE/4096)


#define ENABLE_TOUCH            0x12
#define DISABLE_TOUCH           0x13
#define CALIBRATE_MODE          0x14
#define REG_READ                0x20
#define REG_WRITE               0x21
#define REG_START_ADDR_REQ      0x22
#define REG_WRITE_EEPROM        0x23
#define EEPROM_READ             0x28
#define EEPROM_WRITE            0x29
#define EEPROM_WRITE_TO_REG     0x2B


void Delay_us(unsigned long Time)
{
	volatile unsigned int delay = 0;
	for(; Time != 0; Time--)
	{
		//for(delay=0;delay<6000;delay++);
        for(delay=0;delay<21;delay++);
	};
}


void AR1020_Write(unsigned char command, unsigned char *data, int dataSize)
{
    unsigned char ret;
    AR1020_CS_LOW();
    //Delay(1);
    ret = AR1020_SendByte(TOUCH_AR1020_CMD_HEADER);

    AR1020_CS_LOW();
    ret = AR1020_SendByte(1 + dataSize);

    ret = AR1020_SendByte(command);

    while(dataSize)
    {
        ret = AR1020_SendByte(*data);

        *data++;
        dataSize--;

		Delay_us(300);
    }


    AR1020_CS_HIGH();
}


void AR1020_Read(int dataSize, unsigned char *data)
{
    int i = 0;

	AR1020_CS_LOW();
    //Delay_us(100);
    while(dataSize)
    {

        data[i++] = AR1020_SendByte(0x00);
        dataSize--;
        Delay_us(200);

    }

	AR1020_CS_HIGH();
}


ErrorStatus EnableTouch(void)
{
    unsigned char buffer[4];

    AR1020_Write(ENABLE_TOUCH, buffer, 0);
    while(!(AR1020_GET_INT()));

    AR1020_Read(4, buffer);


    return 0;
}

ErrorStatus DisableTouch(void)
{
    unsigned char buffer[4];

    AR1020_Write(DISABLE_TOUCH, buffer, 0);
    while(!(AR1020_GET_INT()));

    AR1020_Read(4, buffer);


    return 0;
}


ErrorStatus GetVersion(unsigned char *buffer)
{
    //u8 buffer[8];

    AR1020_Write(0x10, buffer, 0);
    while(!(AR1020_GET_INT()));

    AR1020_Read(7, buffer);


    return 0;
}


//unsigned int GetTouchPoint(unsigned int *x, unsigned int *y, unsigned int *pen)
//{
//    u8 buffer[6];
//
//    if(!(AR1020_GET_INT()))
//        return ERROR;
//
//    AR1020_Read(5, buffer);
//
//
//    *x = buffer[1]+(buffer[2]<<7);
//
//    *y = buffer[3]|(buffer[4]<<7);
//    *pen = buffer[0]&0x01;
//
//    return 1;
//}


///////////////////////////////////////SPI

unsigned int GetTouchPoint(unsigned int *x, unsigned int *y)
{
    unsigned char buffer[6];

    if(!(AR1020_GET_INT()))
        return ERROR;

    AR1020_Read(5, buffer);

//    sprintf(str, " %d  %d  %d  %d  %d  %d     ", buffer[0], buffer[1], buffer[2], buffer[3], buffer[4], buffer[5]);
//    HDrawText16(500,100,str,LCD_COLOR_BLACK,LCD_COLOR_WHITE);
//
//    sprintf(str, " %x  %x  %x  %x  %x  %x     ", buffer[0], buffer[1], buffer[2], buffer[3], buffer[4], buffer[5]);
//    HDrawText16(500,120,str,LCD_COLOR_BLACK,LCD_COLOR_WHITE);


    *y = buffer[1]+(buffer[2]<<7);
    *x = buffer[3]|(buffer[4]<<7);

    //*pen = buffer[0]&0x01;

    Delay(10);


    //printf("%02x \n\r",buffer[0]);


   // if(pen==0)    return ERROR;
    //if(buffer[0]==0x4d)    return ERROR;
    if(buffer[0]!=0x81 || buffer[2]> 0x1f || buffer[4]> 0x1f)    return ERROR;

    return SUCCESS;
}


//unsigned int GetDisplayPoint(unsigned int *x, unsigned int *y)
//{
//    u8 pen;
//    unsigned int xx, yy;
//
//    if(GetTouchPoint(x, y, &pen) == 0)
//        return 0;
//
//    xx = GET_POINT_X(*x);
//    if(xx>LCD_WIDTH_SIZE)xx=0;
//
//
//    yy = GET_POINT_Y(*y);
//    if(yy>LCD_HEIGHT_SIZE)yy=0;
//
//    *x = xx;
//    *y = yy;
//    return 1;
//}
//
void TouchClear(void)
{
	unsigned int xx,yy;
	Delay(50);
	GetTouchPoint(&xx, &yy);
	TouchX = 0;
	TouchY = 0;

	extern volatile unsigned int TouchIndex;
	TouchIndex=0;
}

