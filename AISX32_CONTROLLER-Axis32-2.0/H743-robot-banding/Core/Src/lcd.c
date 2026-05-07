  
  
  
 
#include <kmain.h>


#include "font.h"
#include "dhan12.h"
#include "dhan16.h"
#include "dhan24.h"
 

 

char DispBufCnt = 0;

#define nStride            LCD_WIDTH
//#include "font.h"
#define ROUND(a)           ((int)(a+0.5))




//void DelayReadLcd(unsigned long Time)
//{
//	volatile unsigned int delay = 0;
//	for (; Time != 0; Time--)
//	{
//		for (delay = 0;delay < 1;delay++);
//	};
//}



void lcd70_get_area(unsigned int x, unsigned int y, unsigned int x1, unsigned int y1)
{
	unsigned int addrr = 0;
	unsigned int *pmem;
	int i, j;

	if (DispBufCnt == 0)
	{
		addrr = MESSAGE_BUFFER;
		DispBufCnt = 1;
	}

	else if (DispBufCnt == 1)
	{
		addrr = MESSAGE_BUFFER1;
		DispBufCnt = 2;
	}
	pmem = (unsigned int *)addrr;

	for (j = y;j <= y1;j++) {
		for (i = x;i <= x1;i++) {
			*pmem++ = BSP_LCD_ReadPixel(i, j);
			//DelayReadLcd(2);
		}
	}
}

void lcd70_put_area(unsigned int x, unsigned int y, unsigned int x1, unsigned int y1)
{
	unsigned int addrr = 0;
	unsigned int *pmem;
	int i, j;

	if (DispBufCnt == 1)
	{
		addrr = MESSAGE_BUFFER;
		DispBufCnt = 0;
	}
	else if (DispBufCnt == 2)
	{
		addrr = MESSAGE_BUFFER1;
		DispBufCnt = 1;
	}
	pmem = (unsigned int *)addrr;

	for (j = y;j <= y1;j++) {
		for (i = x;i <= x1;i++) {
			BSP_LCD_DrawPixel(i, j, *pmem++);
		}
	}
}

void LogoDraw(int x, int y)
{  
//	unsigned int addrr;
//	unsigned int *pmem;
//	int i,j;
//
//	addrr = LOGO_PHOTO;
//	pmem = (unsigned int *)addrr;
//
//	for(j=y;j<(y+87);j++)
//	{
//		for(i=x;i<(x+250);i++)
//		{
//			BSP_LCD_DrawPixel(i,j, *pmem++);
//		}
//	}
}

void BMPDraw(int x, int y)
{
//	unsigned int addrr;
//	unsigned int *pmem;
//	int i, j;
//
//	addrr = GRAPHIC_PHOTO;
//	pmem = (unsigned int *)addrr;
//
//	for (j = y;j < (y + 285);j++)
//	{
//		for (i = x;i < (x + 550);i++)
//		{
//			BSP_LCD_DrawPixel(i, j, *pmem++);
//		}
//	}
}


void DrawNotRect(int x, int y, int x1, int y1) {
	int i, j;
	int aaa;

	for (j = y; j <= y + y1; j++) {
		for (i = x; i <= x + x1; i++) {

			aaa = BSP_LCD_ReadPixel(i, j);
			//DelayReadLcd(2);
			BSP_LCD_DrawPixel(i, j, ~aaa);
		}
	}
}



void DrawLine(int x1, int y1, int x2, int y2, unsigned int  ccolor) {
	int i;
	int  x_delta, y_delta;
	int  distance;
	int  x_step, y_step;
	int  x = 0, y = 0;
	int  sx, sy;
	int xx1, xx2, yy1, yy2;

	unsigned int color = RGBCONV(ccolor);

	if (x1 != x2 && y1 != y2) { //Bresenham ?????;               //?? ?????;
		x_delta = x2 - x1;
		y_delta = y2 - y1;
		sx = x1;
		sy = y1;

		if (x_delta > 0)  x_step = 1;
		else           x_step = -1;
		if (y_delta > 0)  y_step = 1;
		else           y_step = -1;

		x_delta = abs(x_delta);
		y_delta = abs(y_delta);
		if (x_delta > y_delta)		distance = x_delta;
		else                                 distance = y_delta;

		for (i = 0; i < distance + 1; i++) { //100

			BSP_LCD_DrawPixel(sx, sy, color);

			x += x_delta;         //0 += 100      //0 += 100
			y += y_delta;         //0 += 1        //0 += 2
			if (x >= distance) {      //100 > 100     //100 > 100
				x -= distance;      //100 -= 100    //100 -= 100
				sx += x_step;       //100 += 1      //100 += 1
			}
			if (y >= distance) {      //0 > 100       //0 > 100
				y -= distance;      //0 -= 100      //0 -= 100
				sy += y_step;       //97 += 1       //97 += 1
			}
		}
	}
	else {
		if (x1 > x2) { xx1 = x2;	xx2 = x1; }
		else { xx2 = x2;	xx1 = x1; }

		if (y1 > y2) { yy1 = y2;	yy2 = y1; }
		else { yy2 = y2;	yy1 = y1; }

		if (yy1 == yy2) {  //???? ?????;
			for (i = xx1;i <= xx2;i++) {
				BSP_LCD_DrawPixel(i, yy1, color);
			}
		}
		else if (xx1 == xx2) {  //???? ?????;
			for (i = yy1;i <= yy2;i++) {
				BSP_LCD_DrawPixel(xx1, y + i, color);
			}
		}
	}
}

/* x,y 좌표에 직사사각형 그리기 */ 
void DrawRect(int x, int y, int x1, int y1, unsigned int  ccolor) {
	int i, k;
	unsigned int color = RGBCONV(ccolor);

	k = 0;
	for (i = x;i <= x + x1;i++) {
		BSP_LCD_DrawPixel(x + k, y, color);
		BSP_LCD_DrawPixel(x + k, y + y1, color);

		k++;
	}

	k = 0;
	for (i = y;i <= y + y1;i++) {     //???? ?????;
		BSP_LCD_DrawPixel(x, y + k, color);
		BSP_LCD_DrawPixel(x + x1, y + k, color);

		k++;
	}
}


void DrawFillRect(int x, int y, int x1, int y1, unsigned int ccolor) {
	int i, j;
	unsigned int color = RGBCONV(ccolor);

	for (j = y;j <= y + y1;j++) {
		for (i = x;i <= x + x1;i++) {
			BSP_LCD_DrawPixel(i, j, color);
		}
	}
}


void ellipseplotpoints(int xcent, int ycent, int x, int y, unsigned int color) {
	long  xp, yp;

	xp = xcent + x;
	yp = ycent + y;
	BSP_LCD_DrawPixel(xp, yp, color);

	xp = xcent - x;
	BSP_LCD_DrawPixel(xp, yp, color);

	xp = xcent + x;
	yp = ycent - y;
	BSP_LCD_DrawPixel(xp, yp, color);

	xp = xcent - x;
	BSP_LCD_DrawPixel(xp, yp, color);
}

/* 원그리기 */
void Ellipse(int xcent, int ycent, int rx, int ry, unsigned int ccolor) {
	int rx2 = rx * rx;
	int ry2 = ry * ry;
	int tworx2 = 2 * rx2;
	int twory2 = 2 * ry2;
	int p;
	int x = 0;
	int y = ry;
	int px = 0;
	int py = tworx2 * y;

	unsigned int color = RGBCONV(ccolor);

	ellipseplotpoints(xcent, ycent, x, y, color);
	p = ROUND(ry2 - (rx2*ry) + (0.25*rx2));
	while (px < py) {
		x++;
		px += twory2;
		if (p < 0) p += ry2 + px;
		else {
			y--;
			py -= tworx2;
			p += ry2 + px - py;
		}
		ellipseplotpoints(xcent, ycent, x, y, color);
	}
	p = ROUND(ry2*(x + 0.5)*(x + 0.5) + rx2 * (y - 1)*(y - 1) - rx2 * ry2);
	while (y > 0) {
		y--;
		py -= tworx2;
		if (p > 0) p += rx2 - py;
		else {
			x++;
			px += twory2;
			p += rx2 - py + px;
		}
		ellipseplotpoints(xcent, ycent, x, y, color);
	}
}


void ellipseplotpointsFill(int xcent, int ycent, int x, int y, unsigned int color){ 
  	long  xp,yp,xxp;

    xp=xcent+x;
  	yp=ycent+y;
    xxp=xcent-x;
    
    DrawLine(xxp,yp,xp,yp,color);
    
    yp=ycent-y;
    DrawLine(xxp,yp,xp,yp,color);
}

/* 원그리기 */
void EllipseFill(int xcent, int ycent, int rx, int ry, unsigned int color){ 
	int rx2=rx*rx;
  	int ry2=ry*ry;
  	int tworx2 = 2*rx2;
  	int twory2 = 2*ry2;
  	int p;
  	int x=0;
  	int y=ry;
  	int px=0;
  	int py= tworx2 * y;
    
    //unsigned int color = RGBCONV(ccolor);

  	ellipseplotpoints(xcent,ycent,x,y,color);
  	p = ROUND(ry2 - (rx2*ry)+(0.25*rx2));
  	while(px<py){ 
  		x++;
    	px += twory2;
    	if (p<0) p+=ry2+px;
    	else{ 
    		y--;
      		py -= tworx2;
      		p += ry2 + px - py;
    	}
    	ellipseplotpointsFill(xcent,ycent,x,y,color);
  	}
  	p= ROUND(ry2*(x+0.5)*(x+0.5)+rx2*(y-1)*(y-1)-rx2*ry2);
  	while(y>0){ 
  		y--;
    	py -= tworx2;
    	if (p>0) p += rx2-py;
    	else{ 
    		x++;
      		px += twory2;
      		p += rx2 - py + px;
    	}
    	ellipseplotpointsFill(xcent,ycent,x,y,color);
  	}
}

/*
void HDrawText12(int Col, int Row, char *ptr, unsigned int ffg, unsigned int bbg) {
	int RowM = Row;
	volatile unsigned char ch, ch1;
	unsigned char  VidTableVal;
	char     y, Byte;

	unsigned int addrr1 = HFONT12_BUFFER;
	unsigned int *pmem1;

	unsigned int fg = RGBCONV(ffg);
	unsigned int bg = RGBCONV(bbg);

	while (*ptr != 0) {
		ch = *ptr++;

		if (ch > 100 + 32) {
			ch1 = *ptr++;
			ch1 -= 0xA1;
			pmem1 = (unsigned int *)addrr1 + (((unsigned int)94 * (ch - 0xB0)) * 24) + ((unsigned int)ch1 * 24);

			for (y = 0; y < 12; y++) {

				VidTableVal = *pmem1++;
				for (Byte = 0; Byte < 8; Byte++) {
					if (VidTableVal & 0x80)     BSP_LCD_DrawPixel(Col + Byte, RowM, fg);
					else                                BSP_LCD_DrawPixel(Col + Byte, RowM, bg);
					VidTableVal <<= 1;    //???? ?????;
					//DelayReadLcd(2);
				}

				VidTableVal = *pmem1++;
				for (Byte = 0; Byte < 4; Byte++) {
					if (VidTableVal & 0x80)     BSP_LCD_DrawPixel(Col + Byte + 8, RowM, fg);
					else                                BSP_LCD_DrawPixel(Col + Byte + 8, RowM, bg);
					VidTableVal <<= 1;    //???? ?????;
					//DelayReadLcd(2);
				}
				RowM++;
			}
			Col += 12;
			RowM = Row;
		}

		else {
			if ((ch < ' ') || (ch - ' ' > MAX_FONT - 1)) ch = '.';
			for (y = 0; y < 16; y++)
			{
				VidTableVal = FontTable8_16[ch - ' '][y];
				for (Byte = 0; Byte < 8; Byte++)
				{
					if (VidTableVal & 0x80)     BSP_LCD_DrawPixel(Col + Byte, RowM, fg);
					else                                BSP_LCD_DrawPixel(Col + Byte, RowM, bg);

					VidTableVal <<= 1;
				}
				RowM++;
			}
			Col += 8;
			RowM = Row;
		}
	}
}


void HDrawText16(int Col, int Row, char *ptr, unsigned int ffg, unsigned int bbg) {
	int RowM = Row;
	unsigned char ch, ch1;
	unsigned char  VidTableVal;
	char     y, Byte;

	unsigned int addrr1 = HFONT16_BUFFER;
	unsigned int *pmem1;

	unsigned int fg = RGBCONV(ffg);
	unsigned int bg = RGBCONV(bbg);

	while (*ptr != 0) {
		ch = *ptr++;

		if (ch > 100 + 32) {
			ch1 = *ptr++;
			ch1 -= 0xA1;

			pmem1 = (unsigned int *)addrr1 + (((unsigned int)94 * (ch - 0xB0)) * 32) + ((unsigned int)ch1 * 32);

			for (y = 0; y < 16; y++) {
				VidTableVal = *pmem1++;
				for (Byte = 0; Byte < 8; Byte++) {
					if (VidTableVal & 0x80)     BSP_LCD_DrawPixel(Col + Byte, RowM, fg);
					else                                BSP_LCD_DrawPixel(Col + Byte, RowM, bg);
					VidTableVal <<= 1;    //???? ?????;
				}

				VidTableVal = *pmem1++;
				for (Byte = 0; Byte < 8; Byte++) {
					if (VidTableVal & 0x80)     BSP_LCD_DrawPixel(Col + Byte + 8, RowM, fg);
					else                                BSP_LCD_DrawPixel(Col + Byte + 8, RowM, bg);
					VidTableVal <<= 1;    //???? ?????;
				}
				RowM++;
			}
			Col += 16;
			RowM = Row;
		}
		else {
			if ((ch < ' ') || (ch - ' ' > MAX_FONT - 1)) ch = '.';
			for (y = 0; y < 16; y++)
			{
				VidTableVal = FontTable8_16[ch - ' '][y];
				for (Byte = 0; Byte < 8; Byte++)
				{
					if (VidTableVal & 0x80)     BSP_LCD_DrawPixel(Col + Byte, RowM, fg);
					else                                BSP_LCD_DrawPixel(Col + Byte, RowM, bg);

					VidTableVal <<= 1;
				}
				RowM++;
			}
			Col += 8;
			RowM = Row;
		}
	}
}





void HDrawText24(int Col, int Row, char *ptr, unsigned int ffg, unsigned int bbg) {
	int RowM = Row;
	unsigned char ch, ch1;
	unsigned short  VidTableVal;
	char     y, Byte;

	unsigned int addrr1 = HFONT24_BUFFER;
	unsigned int *pmem1;

	unsigned int fg = RGBCONV(ffg);
	unsigned int bg = RGBCONV(bbg);

	while (*ptr != 0) {
		ch = *ptr++;

		if (ch > 100 + 32) {
			ch1 = *ptr++;
			ch1 -= 0xA1;

			pmem1 = (unsigned int *)addrr1 + (((unsigned int)94 * (ch - 0xB0)) * 72) + ((unsigned int)ch1 * 72);

			for (y = 0; y < 24; y++) {
				VidTableVal = *pmem1++;
				for (Byte = 0; Byte < 8; Byte++) {
					if (VidTableVal & 0x80)     BSP_LCD_DrawPixel(Col + Byte, RowM, fg);
					else                                BSP_LCD_DrawPixel(Col + Byte, RowM, bg);
					VidTableVal <<= 1;    //???? ?????;
				}
				VidTableVal = *pmem1++;
				for (Byte = 0; Byte < 8; Byte++) {
					if (VidTableVal & 0x80)     BSP_LCD_DrawPixel(Col + Byte + 8, RowM, fg);
					else                                BSP_LCD_DrawPixel(Col + Byte + 8, RowM, bg);
					VidTableVal <<= 1;    //???? ?????;
				}
				VidTableVal = *pmem1++;
				for (Byte = 0; Byte < 8; Byte++) {
					if (VidTableVal & 0x80)     BSP_LCD_DrawPixel(Col + Byte + 16, RowM, fg);
					else                                BSP_LCD_DrawPixel(Col + Byte + 16, RowM, bg);
					VidTableVal <<= 1;    //???? ?????;
				}
				RowM++;
			}
			Col += 24;
			RowM = Row;
		}
		else {
			if ((ch < ' ') || (ch - ' ' > MAX_FONT - 1)) ch = '.';
			for (y = 0; y < 24; y++)
			{
				VidTableVal = FontTable16_24[ch - ' '][y];
				for (Byte = 0; Byte < 16; Byte++)
				{
					if (VidTableVal & 0x8000)     BSP_LCD_DrawPixel(Col + Byte, RowM, fg);
					else                                BSP_LCD_DrawPixel(Col + Byte, RowM, bg);

					VidTableVal <<= 1;
				}
				RowM++;
			}
			Col += 16;
			RowM = Row;
		}
	}
}
*/


void HDrawText12(int Col, int Row , char *ptr, unsigned int ffg, unsigned int bbg){
	int RowM=Row;
	volatile unsigned char ch,ch1;
	unsigned char  VidTableVal;
	char     y,Byte;
	unsigned int fg = RGBCONV(ffg);
	unsigned int bg = RGBCONV(bbg);
	int start=0,i=0;

	while (*ptr != 0){
		ch = *ptr++;

		if(ch > 100+32){
			ch1 = *ptr++;

			start =   (int)(94*(ch - 0xB0)) + (int)(ch1-0xA1);
			i=0;
			for(y = 0; y < 12; y++){

				VidTableVal = HFontTable12_12[start][i++];
				for(Byte = 0; Byte < 8; Byte++){
					if (VidTableVal & 0x80)     BSP_LCD_DrawPixel(Col+Byte,RowM,fg);
					else                                BSP_LCD_DrawPixel(Col+Byte,RowM,bg);
					VidTableVal <<= 1;    //???? ?????;
					//DelayReadLcd(2);
				}

				VidTableVal = HFontTable12_12[start][i++];
				for(Byte = 0; Byte < 4; Byte++){
					if (VidTableVal & 0x80)     BSP_LCD_DrawPixel(Col+Byte+8,RowM,fg);
					else                                BSP_LCD_DrawPixel(Col+Byte+8,RowM,bg);
					VidTableVal <<= 1;    //???? ?????;
					//DelayReadLcd(2);
				}
				RowM++;
			}
			Col += 12;
			RowM = Row;
		}

		else{
			if ((ch < ' ') || (ch - ' ' > MAX_FONT-1)) ch = '.';
			for (y = 0; y < 16; y++)
			{
				VidTableVal = FontTable8_16[ch - ' '][y];
				for (Byte = 0; Byte < 8; Byte++)
				{
					if (VidTableVal & 0x80)     BSP_LCD_DrawPixel(Col+Byte,RowM,fg);
					else                                BSP_LCD_DrawPixel(Col+Byte,RowM,bg);

					VidTableVal <<= 1;
				}
				RowM++;
			}
			Col += 8;
			RowM = Row;
		}
	}
}

void HDrawText16(int Col, int Row , char *ptr, unsigned int ffg, unsigned int bbg){
	int RowM=Row;
	unsigned char ch,ch1;
	unsigned char  VidTableVal;
	char     y,Byte;
	unsigned int fg = RGBCONV(ffg);
	unsigned int bg = RGBCONV(bbg);
	int start,i;

	while (*ptr != 0){
		ch = *ptr++;

		if(ch > 100+32){
			ch1 = *ptr++;

			start =   (int)(94*(ch - 0xB0)) + (int)(ch1-0xA1);

			//printf("%d  %02x  %02x\n\r",start,ch,ch1);

			i=0;
			for(y = 0; y < 16; y++){
			   VidTableVal = HFontTable16_16[start][i++];
				for(Byte = 0; Byte < 8; Byte++){
					if (VidTableVal & 0x80)     BSP_LCD_DrawPixel(Col+Byte,RowM,fg);
					else                                BSP_LCD_DrawPixel(Col+Byte,RowM,bg);
					VidTableVal <<= 1;
				}

				VidTableVal = HFontTable16_16[start][i++];
				for(Byte = 0; Byte < 8; Byte++){
					if (VidTableVal & 0x80)     BSP_LCD_DrawPixel(Col+Byte+8,RowM,fg);
					else                                BSP_LCD_DrawPixel(Col+Byte+8,RowM,bg);
					VidTableVal <<= 1;
				}
				RowM++;
			}
			Col += 16;
			RowM = Row;
		}
		else{
			if ((ch < ' ') || (ch - ' ' > MAX_FONT-1)) ch = '.';
			for (y = 0; y < 16; y++)
			{
				VidTableVal = FontTable8_16[ch - ' '][y];
				for (Byte = 0; Byte < 8; Byte++)
				{
					if (VidTableVal & 0x80)     BSP_LCD_DrawPixel(Col+Byte,RowM,fg);
					else                                BSP_LCD_DrawPixel(Col+Byte,RowM,bg);

					VidTableVal <<= 1;
				}
				RowM++;
			}
			Col += 8;
			RowM = Row;
		}
	}
}

void HDrawText24(int Col, int Row , char *ptr, unsigned int ffg, unsigned int bbg){
	int RowM=Row;
	unsigned char ch,ch1;
	unsigned short  VidTableVal;
	char     y,Byte;
	unsigned int fg = RGBCONV(ffg);
	unsigned int bg = RGBCONV(bbg);
	int start,i;

	while (*ptr != 0){
		ch = *ptr++;

		if(ch > 100+32){
			ch1 = *ptr++;

			start =   (int)(94*(ch - 0xB0)) + (int)(ch1-0xA1);
			i=0;
			 for(y = 0; y < 24; y++){
				VidTableVal = HFontTable24_24[start][i++];
				for(Byte = 0; Byte < 8; Byte++){
					if (VidTableVal & 0x80)     BSP_LCD_DrawPixel(Col+Byte,RowM,fg);
					else                                BSP_LCD_DrawPixel(Col+Byte,RowM,bg);
					VidTableVal <<= 1;    //???? ?????;
				}
				VidTableVal = HFontTable24_24[start][i++];
				for(Byte = 0; Byte < 8; Byte++){
					if (VidTableVal & 0x80)     BSP_LCD_DrawPixel(Col+Byte+8,RowM,fg);
					else                                BSP_LCD_DrawPixel(Col+Byte+8,RowM,bg);
					VidTableVal <<= 1;    //???? ?????;
				}
				VidTableVal = HFontTable24_24[start][i++];
				for(Byte = 0; Byte < 8; Byte++){
					if (VidTableVal & 0x80)     BSP_LCD_DrawPixel(Col+Byte+16,RowM,fg);
					else                                BSP_LCD_DrawPixel(Col+Byte+16,RowM,bg);
					VidTableVal <<= 1;    //???? ?????;
				}
				RowM++;
			}
			Col += 24;
			RowM = Row;
		}
		else{
			if((ch < ' ') || (ch - ' ' > MAX_FONT-1)) ch = '.';
			for(y = 0; y < 24; y++)
			{
				  VidTableVal=FontTable16_24[ch - ' '][y];
				  for(Byte = 0; Byte < 16; Byte++)
				  {
						if (VidTableVal & 0x8000)     BSP_LCD_DrawPixel(Col+Byte,RowM,fg);
						else                                BSP_LCD_DrawPixel(Col+Byte,RowM,bg);

						VidTableVal <<= 1;
				  }
				  RowM++;
			}
			Col += 16;
			RowM = Row;
		}
	}
}
 



/*
#define _ID_MASK1                          (BIT9|BIT10)
#define _ID_MASK2                          (BIT8|BIT11)
#define _ID_MASK3                          (BIT3|BIT4|BIT5|BIT7)


#define HC138A_OFF()      cbi(GPIOE, BIT4)
#define HC138A_ON()      sbi(GPIOE, BIT4)

#define HC138B_OFF()      cbi(GPIOE, BIT5)
#define HC138B_ON()      sbi(GPIOE, BIT5)

#define HC138C_OFF()         cbi(GPIOE, BIT6)
#define HC138C_ON()         sbi(GPIOE, BIT6)

#define HC138G_OFF()      cbi(GPIOD, BIT12)
#define HC138G_ON()      sbi(GPIOD, BIT12)

#define HC273CLR_OFF()      cbi(GPIOI, BIT3)
#define HC273CLR_ON()      sbi(GPIOI, BIT3)

#define HC245RD_OFF()      cbi(GPIOA, BIT3)
#define HC245RD_ON()          sbi(GPIOA, BIT3)

#define INPUT_CS0_OFF()      cbi(GPIOD, BIT5)
#define INPUT_CS0_ON()      sbi(GPIOD, BIT5)

#define INPUT_CS1_OFF()      cbi(GPIOD, BIT7)
#define INPUT_CS1_ON()      sbi(GPIOD, BIT7)


void ID_INIT(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = { 0 };

	// GPIO Ports Clock Enable
	__HAL_RCC_GPIOE_CLK_ENABLE();
	__HAL_RCC_GPIOC_CLK_ENABLE();
	__HAL_RCC_GPIOI_CLK_ENABLE();
	__HAL_RCC_GPIOF_CLK_ENABLE();
	__HAL_RCC_GPIOH_CLK_ENABLE();
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOG_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();
	__HAL_RCC_GPIOD_CLK_ENABLE();



	//Configure GPIO pin : PE2
	GPIO_InitStruct.Pin = GPIO_PIN_2;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);


	GPIO_InitStruct.Pin = GPIO_PIN_3;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

	//Configure GPIO pins : PE4 PE5 PE6
	GPIO_InitStruct.Pin = GPIO_PIN_5 | GPIO_PIN_7 | GPIO_PIN_12;
	HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

	GPIO_InitStruct.Pin = GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6;
	HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

	GPIO_InitStruct.Pin = GPIO_PIN_3;
	HAL_GPIO_Init(GPIOI, &GPIO_InitStruct);

	INPUT_CS0_ON();
	INPUT_CS1_ON();

	HC138G_OFF();
	HC273CLR_ON();
	HC245RD_ON();
}


void IDOut(void) {

	unsigned short Data, i;

	GPIO_InitTypeDef GPIO_InitStructure;

	GPIO_InitStructure.Pull = GPIO_NOPULL;
	GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_VERY_HIGH;

	GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStructure.Pin = _ID_MASK1;
	HAL_GPIO_Init(GPIOG, &GPIO_InitStructure);

	GPIO_InitStructure.Pin = _ID_MASK2;
	HAL_GPIO_Init(GPIOI, &GPIO_InitStructure);

	GPIO_InitStructure.Pin = _ID_MASK3;
	HAL_GPIO_Init(GPIOH, &GPIO_InitStructure);

	for (i = 0; i < 4; i++)
	{
		if (i == 0) { HC138A_OFF();    HC138B_OFF();    HC138C_ON(); }
		else if (i == 1) { HC138A_ON();     HC138B_OFF();    HC138C_ON(); }
		else if (i == 2) { HC138A_OFF();    HC138B_ON();     HC138C_ON(); }
		else if (i == 3) { HC138A_ON();     HC138B_ON();     HC138C_ON(); }

		HC138G_OFF();


		if (i == 0)            Data = OutPutBuf1;
		else if (i == 1)     Data = OutPutBuf2;
		else if (i == 2)     Data = OutPutBuf1 >> 8;
		else if (i == 3)     Data = OutPutBuf2 >> 8;

		cbi(GPIOG, (BIT9 | BIT10));
		if (Data & BIT0)     sbi(GPIOG, BIT9);
		if (Data & BIT1)     sbi(GPIOG, BIT10);

		cbi(GPIOI, (BIT8 | BIT11));
		if (Data & BIT2)     sbi(GPIOI, BIT8);
		if (Data & BIT3)     sbi(GPIOI, BIT11);

		cbi(GPIOH, (BIT3 | BIT4 | BIT5 | BIT7));
		if (Data & BIT4)     sbi(GPIOH, BIT3);
		if (Data & BIT5)     sbi(GPIOH, BIT4);
		if (Data & BIT6)     sbi(GPIOH, BIT5);
		if (Data & BIT7)     sbi(GPIOH, BIT7);

		HC138G_ON();
	}
}


void IDInp(void) {

	unsigned short in_data, i;

	GPIO_InitTypeDef GPIO_InitStructure;

	GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
	//GPIO_InitStructure.Pull    = GPIO_NOPULL;
	//GPIO_InitStructure.Speed   = GPIO_SPEED_FAST;
	GPIO_InitStructure.Pin = _ID_MASK1;
	HAL_GPIO_Init(GPIOG, &GPIO_InitStructure);

	GPIO_InitStructure.Pin = _ID_MASK2;
	HAL_GPIO_Init(GPIOI, &GPIO_InitStructure);

	GPIO_InitStructure.Pin = _ID_MASK3;
	HAL_GPIO_Init(GPIOH, &GPIO_InitStructure);

	HC245RD_OFF();

	for (i = 0; i < 6; i++)
	{                                                                                                                               //지연시키기위해서 한번더함
		if (i == 0) { HC138A_OFF();    HC138B_OFF();    HC138C_OFF();    HC138G_OFF();  HC138G_OFF(); }
		else if (i == 1) { HC138A_ON();     HC138B_OFF();    HC138C_OFF();    HC138G_OFF();  HC138G_OFF(); }
		else if (i == 2) { HC138A_OFF();    HC138B_ON();     HC138C_OFF();    HC138G_OFF();  HC138G_OFF(); }
		else if (i == 3) { HC138A_ON();     HC138B_ON();     HC138C_OFF();    HC138G_OFF();  HC138G_OFF(); }
		else if (i == 4) { INPUT_CS1_OFF();      INPUT_CS1_OFF(); }
		else if (i == 5) { INPUT_CS0_OFF();      INPUT_CS0_OFF(); }


		for (volatile int k = 0; k < 2; k++); //지연

		in_data = 0;

		if (GPIOG->IDR & BIT9)   in_data |= BIT0;
		if (GPIOG->IDR & BIT10)  in_data |= BIT1;

		if (GPIOI->IDR & BIT8)  in_data |= BIT2;
		if (GPIOI->IDR & BIT11)  in_data |= BIT3;

		if (GPIOH->IDR & BIT3)   in_data |= BIT4;
		if (GPIOH->IDR & BIT4)   in_data |= BIT5;
		if (GPIOH->IDR & BIT5)   in_data |= BIT6;
		if (GPIOH->IDR & BIT7)   in_data |= BIT7;

		if (i == 0)            InBuf1 = in_data;
		else if (i == 1)     InBuf1 |= in_data << 8;
		else if (i == 2)     InBuf2 = in_data;
		else if (i == 3)     InBuf2 |= in_data << 8;
		else if (i == 4) { InBuf3 = in_data;            INPUT_CS1_ON(); }
		else if (i == 5) { InBuf3 |= in_data << 8;      INPUT_CS0_ON(); }


		HC138G_ON();
	}
	HC245RD_ON();
        
        InBuf1Mem=InBuf1;
    InBuf2Mem=InBuf2;
    InBuf3Mem=InBuf3;
}
*/


 
int OutPutRead(int sel)
{
    unsigned short bit=1;
    if(sel < 16)
    {
        if(OutPutBuf1 & bit << sel)     return(ON);
        else                            return(OFF);
    }
    else if(sel < 32)
    {
        if(OutPutBuf2 & bit << sel-16)  return(ON);
        else                            return(OFF);
    }  
    return(-1);
}
void OutPut(int sel, int state)
{
    unsigned short bit=1;
    if(sel < 16)
    {
        if(state)   OutPutBuf1 |= bit << sel;
        else        OutPutBuf1 &= ~(bit << sel);
    }
    else if(sel < 32)
    {
        if(state)   OutPutBuf2 |= bit << sel-16;
        else        OutPutBuf2 &= ~(bit << sel-16);
    }  
}

int InPut(int sel)
{
    if(sel < 8)
    {
        unsigned short bit=0x0001;
        if(InBuf1 & (bit << sel))   return(ON);  
        else                        return(OFF);  
    }
    else if(sel < 16)
    {
        unsigned short bit=0x0100;
        if(InBuf1 & (bit << sel-8))   return(ON);  
        else                          return(OFF);  
    }  
    else if(sel < 24)
    {
        unsigned short bit=0x0001;
        if(InBuf2 & (bit << sel-16))   return(ON);  
        else                        return(OFF);  
    }  
    else if(sel < 32)
    {
        unsigned short bit=0x0100;
        if(InBuf2 & (bit << sel-24))   return(ON);  
        else                          return(OFF);  
    }  

    else if(sel < 40)
	{
		unsigned short bit=0x0001;
		if(InBuf3 & (bit << sel-32))   return(ON);
		else                        return(OFF);
	}
	else if(sel < 48)
	{
		unsigned short bit=0x0100;
		if(InBuf3 & (bit << sel-40))   return(ON);
		else                          return(OFF);
	}


	else if(sel < 56)
	{
		unsigned short bit=0x0001;
		if(InBuf4 & (bit << sel-48))   return(ON);
		else                        return(OFF);
	}
	else if(sel < 64)
	{
		unsigned short bit=0x0100;
		if(InBuf4 & (bit << sel-56))   return(ON);
		else                          return(OFF);
	}
	else if(sel < 72)
	{
		unsigned short bit=0x0001;
		if(InBuf5 & (bit << sel-64))   return(ON);
		else                        return(OFF);
	}
	else if(sel < 80)
	{
		unsigned short bit=0x0100;
		if(InBuf5 & (bit << sel-72))   return(ON);
		else                          return(OFF);
	}

    /*
    else if(sel < 40)
    {
        unsigned short bit=0x8000;
        if(InBuf3 & (bit >> sel-32))   return(ON);  
        else                        return(OFF);  
    }  
    else if(sel < 48)
    {
        unsigned short bit=0x0080;
        if(InBuf3 & (bit >> sel-40))   return(ON);  
        else                          return(OFF);  
    }
    */


    return(-1);  
}












// 7e0
int ColorConv(int dat)
{
	//#define	MAIN_SCREEN_COLOR		0x59ce
	int colorb = (dat & 0x1f) << 3;
	int colorg = (dat & 0x7e0) << 5;
	int colorr = (dat & 0xf800) << 8;

	return((int)(colorb | colorg | colorr));
}


void ColorDisp(void)
{
	int i, j, cnt = 0;

	for (i = 0; i < 220; i++)
	{
		for (j = 0; j < 300; j++)
		{
			DrawFillRect(j * 3, i * 3, 3, 3, cnt++);
		}
	}
}

void ColorSetup(void)
{


}




void KeyDesign(int xx, int yy, int xw, int yw, char *ptr, char *ptr1, unsigned int textcolor, unsigned int outlinecolor, unsigned int bkcolor, unsigned char select, unsigned char font)
{
	DrawLine(xx, yy, xx + xw, yy, outlinecolor); //위쪽가로
	DrawLine(xx + 1, yy + 1, xx + xw - 1, yy + 1, outlinecolor); //위쪽가로
	DrawLine(xx, yy, xx, yy + yw, outlinecolor); //왼쪽세로
	DrawLine(xx + 1, yy + 1, xx + 1, yy + yw - 1, outlinecolor); //왼쪽세로
	DrawLine(xx + xw, yy, xx + xw, yy + yw, LCD_COLOR_BLACK); //오른쪽세로
	DrawLine(xx, yy + yw, xx + xw, yy + yw, LCD_COLOR_BLACK); //아래쪽가로


	KBSP_LCD_FillRect(xx + 2, yy + 2, xw - 3, yw - 3, bkcolor,1);
 

	int buf;
	if (Language == 0)      buf = 6;
	else	                buf = 6 - 2;


	if (strlen(ptr1) == 0) {
		if (font == 12)	        HDrawText12(xx + (xw / 2) - ((strlen(ptr) * 6) / 2), yy + (yw / 2) - buf - 1, ptr, textcolor, bkcolor);
		else if (font == 16)	HDrawText16(xx + (xw / 2) - ((strlen(ptr) * 8) / 2), yy + (yw / 2) - 8, ptr, textcolor, bkcolor);
		else if (font == 24) 	HDrawText24(xx + (xw / 2) - ((strlen(ptr) * 16) / 2), yy + (yw / 2) - 12, ptr, textcolor, bkcolor);
	}
	else {
		if (font == 12) {
			HDrawText12(xx + (xw / 2) - ((strlen(ptr) * 6) / 2), yy + (yw / 2) - 12, ptr, textcolor, bkcolor);
			HDrawText12(xx + (xw / 2) - ((strlen(ptr1) * 6) / 2), yy + (yw / 2) + 4, ptr1, textcolor, bkcolor);
		}
		else if (font == 16) {
			HDrawText16(xx + (xw / 2) - ((strlen(ptr) * 8) / 2), yy + (yw / 2) - 16, ptr, textcolor, bkcolor);
			HDrawText16(xx + (xw / 2) - ((strlen(ptr1) * 8) / 2), yy + (yw / 2) + 4, ptr1, textcolor, bkcolor);
		}
		else if (font == 24) {
			HDrawText24(xx + (xw / 2) - ((strlen(ptr) * 16) / 2), yy + (yw / 2) - 24, ptr, textcolor, bkcolor);
			HDrawText24(xx + (xw / 2) - ((strlen(ptr1) * 16) / 2), yy + (yw / 2) + 4, ptr1, textcolor, bkcolor);
		}
	}
}









char Message(char *ptr, char *ptr1, char *ptr2, char *Botton1, char *Botton2, char *Botton3) {     //영문 최대 36자;

	char i = 0;

	//int x = 250, y = 200, xw = 500, yw = 150;
	int x = 150, y = 200, xw = 700, yw = 150;
	int b1x = x + 5, b2x = x + 197, b3x = x + 395;
	int by = y + 105, bxw = 100, byw = 40;
	int MassBkColor = LCD_COLOR_RED;

	TouchClear();

	//Delay(20);
	lcd70_get_area(x, y, x + xw, y + yw);

	//Delay(20);
	KeyDesign(x, y, xw, yw, "", "", MassBkColor, MassBkColor, MassBkColor, 1, 16);
	//Delay(20);

	HDrawText24(x + 20, y + (yw / 2) - 60, ptr, LCD_COLOR_BLACK, MassBkColor);
	HDrawText24(x + 20, y + (yw / 2) - 32, ptr1, LCD_COLOR_BLACK, MassBkColor);
	HDrawText24(x + 20, y + (yw / 2) - 4, ptr2, LCD_COLOR_BLACK, MassBkColor);


	Delay(10);
	if (strlen(Botton1) != 0)    KeyDesign(b1x, by, bxw, byw, Botton1, "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, MAIN_SCREEN_COLOR, 0, 16);
	if (strlen(Botton2) != 0)    KeyDesign(b2x, by, bxw, byw, Botton2, "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, MAIN_SCREEN_COLOR, 0, 16);
	if (strlen(Botton3) != 0)    KeyDesign(b3x, by, bxw, byw, Botton3, "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, MAIN_SCREEN_COLOR, 0, 16);

	///////////////////////////
	//sprintf(str, "%8d %8d",DispBuf,DispBufCnt);        DrawText16(100,30, str,LCD_COLOR_BLACK,LCD_COLOR_WHITE);

	MassageIntDelayCount = 1000;
	while (1) {
		TimeDisplay();

		/*
		if(ModeState == AUTO || ModeState == MANUAL)
		{
			//TimeDisplay();
			NowPositionDisp();
			ServoSelectSwitch(0);
			ScaleUpDown(0);
		}*/


		//sprintf(str, "MassageIntDelayCount = %5d", MassageIntDelayCount);                                 HDrawText16(20,50, str,LCD_COLOR_BLACK,LCD_COLOR_RED);


//		if (strcmp(ptr, "E-STOP") == 0 || strcmp(ptr, "비상정지") == 0)
//		{
//			if(InPut(IESTOP_SW))	break;
//		}


		//fg = Message("Should I change to", "automatic mode?", "", "NO",	"", "YES");

		if (strcmp(ptr, "Shall we start banding?") == 0 || strcmp(ptr, "밴딩을 시작할까요?") == 0
				 || strcmp(ptr, "Should I change to") == 0  || strcmp(ptr, "자동상태로 변경 할까요?") == 0)
		{
			Delay(500);
			if(InPut(ISTOP_SW)) //아니요
			{
				i = 1;
				break;
			}
			if(InPut(IROBOT_AB_AUTO_SW) || InPut(IROBOTA_AUTO_SW) || InPut(IROBOTB_AUTO_SW)
					 || InPut(IROBOT_AB_STEPRUN_SW) || InPut(IROBOTA_STEPRUN_SW) || InPut(IROBOTB_STEPRUN_SW)) //예
			{
				i = 3;
				break;
			}
		}



		if (TouchPosition() == 1) {
			if (TouchY > by && TouchY < by + byw && TouchX > b1x && TouchX < b1x + bxw) {
				if (strlen(Botton1) != 0) {
					i = 1;  break;
				}
			}
			else if (TouchY > by && TouchY <  by + byw && TouchX > b2x && TouchX < b2x + bxw) {
				if (strlen(Botton2) != 0) {
					i = 2;  break;
				}
			}
			else if (TouchY > by && TouchY <  by + byw && TouchX > b3x && TouchX < b3x + bxw) {
				if (strlen(Botton3) != 0) {
					i = 3;  break;
				}
			}
			TouchClear();
		}
		if (/*(strcmp(ptr, "E-STOP") != 0 && strcmp(ptr, "비상정지") != 0) && */strlen(Botton1) == 0 && strlen(Botton2) == 0 && strlen(Botton3) == 0 && MassageIntDelayCount == 0)	break;
	}

	lcd70_put_area(x, y, x + xw, y + yw);

	Delay(200);
	TouchClear();

	return(i);
}




















void RtScreenHead(char *ptr)
{
	KeyDesign(2, 0, 1019, 40, ptr, "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, MAIN_HEAD_COLOR, 0, 24);
	HDrawText16(850, 22, "VER ROBOT-20250627", LCD_COLOR_BLACK, MAIN_HEAD_COLOR);

	sprintf(str, "WIFI");
	HDrawText16(650, 22, str, LCD_COLOR_GREEN, MAIN_HEAD_COLOR);
	sprintf(str, "%s", wifi_ssid);
	HDrawText16(650 + 40, 22, str, LCD_COLOR_BLACK, MAIN_HEAD_COLOR);
	HDrawText16(10, 22, "www.nicemach.com  TEL:+82-53-588-9928", LCD_COLOR_BLACK, MAIN_HEAD_COLOR);
    
    FileNameDisp();
}

void NumberKeyDesign(unsigned char no, char sel, int xp, int yp)
{
	int x, y;
	int keyxdist = 55, xw = 53, yw = 43;


	x = xp;  y = yp;

	if (no == 0xff || (no == 0 && sel == 0))	KeyDesign(x, y, xw, yw, "1", "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, (234 << 16 | 150 << 8 | 46), 0, 16);
	else if (no == 0)						            KeyDesign(x, y, xw, yw, "1", "", LCD_COLOR_WHITE, LCD_COLOR_WHITE, SELECT_COLOR, 0, 16);
	x += keyxdist;
	if (no == 0xff || (no == 1 && sel == 0))	KeyDesign(x, y, xw, yw, "2", "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, (234 << 16 | 150 << 8 | 46), 0, 16);
	else if (no == 1)						        KeyDesign(x, y, xw, yw, "2", "", LCD_COLOR_WHITE, LCD_COLOR_WHITE, SELECT_COLOR, 0, 16);
	x += keyxdist;
	if (no == 0xff || (no == 2 && sel == 0))	KeyDesign(x, y, xw, yw, "3", "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, (234 << 16 | 150 << 8 | 46), 0, 16);
	else if (no == 2)						        KeyDesign(x, y, xw, yw, "3", "", LCD_COLOR_WHITE, LCD_COLOR_WHITE, SELECT_COLOR, 0, 16);
	x += keyxdist;
	if (no == 0xff || (no == 3 && sel == 0))	KeyDesign(x, y, xw, yw, "4", "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, (234 << 16 | 150 << 8 | 46), 0, 16);
	else if (no == 3)						        KeyDesign(x, y, xw, yw, "4", "", LCD_COLOR_WHITE, LCD_COLOR_WHITE, SELECT_COLOR, 0, 16);
	x = xp;;  y += 45;

	if (no == 0xff || (no == 4 && sel == 0))	KeyDesign(x, y, xw, yw, "5", "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, (234 << 16 | 150 << 8 | 46), 0, 16);
	else if (no == 4)						        KeyDesign(x, y, xw, yw, "5", "", LCD_COLOR_WHITE, LCD_COLOR_WHITE, SELECT_COLOR, 0, 16);
	x += keyxdist;
	if (no == 0xff || (no == 5 && sel == 0))	KeyDesign(x, y, xw, yw, "6", "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, (234 << 16 | 150 << 8 | 46), 0, 16);
	else if (no == 5)						        KeyDesign(x, y, xw, yw, "6", "", LCD_COLOR_WHITE, LCD_COLOR_WHITE, SELECT_COLOR, 0, 16);
	x += keyxdist;
	if (no == 0xff || (no == 6 && sel == 0))	KeyDesign(x, y, xw, yw, "7", "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, (234 << 16 | 150 << 8 | 46), 0, 16);
	else if (no == 6)						        KeyDesign(x, y, xw, yw, "7", "", LCD_COLOR_WHITE, LCD_COLOR_WHITE, SELECT_COLOR, 0, 16);
	x += keyxdist;
	if (no == 0xff || (no == 7 && sel == 0))	KeyDesign(x, y, xw, yw, "8", "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, (234 << 16 | 150 << 8 | 46), 0, 16);
	else if (no == 7)						        KeyDesign(x, y, xw, yw, "8", "", LCD_COLOR_WHITE, LCD_COLOR_WHITE, SELECT_COLOR, 0, 16);
	x = xp;  y += 45;

	if (no == 0xff || (no == 8 && sel == 0))	KeyDesign(x, y, xw, yw, "9", "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, (234 << 16 | 150 << 8 | 46), 0, 16);
	else if (no == 8)						        KeyDesign(x, y, xw, yw, "9", "", LCD_COLOR_WHITE, LCD_COLOR_WHITE, SELECT_COLOR, 0, 16);

	x += keyxdist;
	if (no == 0xff || (no == 9 && sel == 0))	KeyDesign(x, y, xw, yw, "0", "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, (234 << 16 | 150 << 8 | 46), 0, 16);
	else if (no == 9)						        KeyDesign(x, y, xw, yw, "0", "", LCD_COLOR_WHITE, LCD_COLOR_WHITE, SELECT_COLOR, 0, 16);
	x += keyxdist;
	if (no == 0xff || (no == 10 && sel == 0))	KeyDesign(x, y, xw, yw, ".", "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, (234 << 16 | 150 << 8 | 46), 0, 16);
	else if (no == 10)						        KeyDesign(x, y, xw, yw, ".", "", LCD_COLOR_WHITE, LCD_COLOR_WHITE, SELECT_COLOR, 0, 16);
	x += keyxdist;


	if (no == 0xff || (no == 11 && sel == 0))	KeyDesign(x, y, xw, yw, "-", "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, (234 << 16 | 150 << 8 | 46), 0, 16);
	else if (no == 11)                             KeyDesign(x, y, xw, yw, "-", "", LCD_COLOR_WHITE, LCD_COLOR_WHITE, SELECT_COLOR, 0, 16);


	x = xp;  y += 45;

	if (Language == 0)  	MassPtr0 = "CLEAR";
	else                    MassPtr0 = "비움";
	if (no == 0xff || (no == 12 && sel == 0))	KeyDesign(x, y, xw, yw, MassPtr0, "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, (234 << 16 | 150 << 8 | 46), 0, 16);
	else if (no == 12)                             KeyDesign(x, y, xw, yw, MassPtr0, "", LCD_COLOR_WHITE, LCD_COLOR_WHITE, SELECT_COLOR, 0, 16);
	x += keyxdist;

	if (Language == 0)   MassPtr0 = "BACK";
	else                 MassPtr0 = "뒤로";
	if (no == 0xff || (no == 13 && sel == 0))	KeyDesign(x, y, xw, yw, MassPtr0, "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, (234 << 16 | 150 << 8 | 46), 0, 16);
	else if (no == 13)                             KeyDesign(x, y, xw, yw, MassPtr0, "", LCD_COLOR_WHITE, LCD_COLOR_WHITE, SELECT_COLOR, 0, 16);
	x += keyxdist;

	if (Language == 0)    	MassPtr0 = "ADD";
	else                    MassPtr0 = "가산";
	if (no == 0xff || (no == 14 && sel == 0))	KeyDesign(x, y, xw, yw, MassPtr0, "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, (234 << 16 | 150 << 8 | 46), 0, 16);
	else if (no == 14)                    KeyDesign(x, y, xw, yw, MassPtr0, "", LCD_COLOR_WHITE, LCD_COLOR_WHITE, SELECT_COLOR, 0, 16);
	x += keyxdist;
	if (Language == 0)    	MassPtr0 = "SUB";
	else                    MassPtr0 = "감산";
	if (no == 0xff || (no == 15 && sel == 0))	KeyDesign(x, y, xw, yw, MassPtr0, "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, (234 << 16 | 150 << 8 | 46), 0, 16);
	else if (no == 15)                    KeyDesign(x, y, xw, yw, MassPtr0, "", LCD_COLOR_WHITE, LCD_COLOR_WHITE, SELECT_COLOR, 0, 16);

    
    x = xp;  y += 45;
    
    MassPtr0 = "FRB";
	if (no == 0xff || (no == 16 && sel == 0))	KeyDesign(x, y, xw, yw, MassPtr0, "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, (234 << 16 | 150 << 8 | 46), 0, 16);
	else if (no == 16)                             KeyDesign(x, y, xw, yw, MassPtr0, "", LCD_COLOR_WHITE, LCD_COLOR_WHITE, SELECT_COLOR, 0, 16);
	x += keyxdist;

	MassPtr0 = "ABS";
	MassPtr1 = "ON";
	if (no == 0xff || (no == 17 && sel == 0))	KeyDesign(x, y, xw, yw, MassPtr0, MassPtr1, LCD_COLOR_BLACK, LCD_COLOR_WHITE, (234 << 16 | 150 << 8 | 46), 0, 16);
	else if (no == 17)                             KeyDesign(x, y, xw, yw, MassPtr0, MassPtr1, LCD_COLOR_WHITE, LCD_COLOR_WHITE, SELECT_COLOR, 0, 16);
	x += keyxdist;

	MassPtr0 = "REL";
	MassPtr1 = "OFF";
	if (no == 0xff || (no == 18 && sel == 0))	KeyDesign(x, y, xw, yw, MassPtr0, MassPtr1, LCD_COLOR_BLACK, LCD_COLOR_WHITE, (234 << 16 | 150 << 8 | 46), 0, 16);
	else if (no == 18)                    KeyDesign(x, y, xw, yw, MassPtr0, MassPtr1, LCD_COLOR_WHITE, LCD_COLOR_WHITE, SELECT_COLOR, 0, 16);
	x += keyxdist;
	MassPtr0 = "";
	MassPtr1 = "";
	if (no == 0xff || (no == 19 && sel == 0))	KeyDesign(x, y, xw, yw, MassPtr0, MassPtr1, LCD_COLOR_BLACK, LCD_COLOR_WHITE, (234 << 16 | 150 << 8 | 46), 0, 16);
	else if (no == 19)                    KeyDesign(x, y, xw, yw, MassPtr0, MassPtr1, LCD_COLOR_WHITE, LCD_COLOR_WHITE, SELECT_COLOR, 0, 16);
    
 
	x = xp;  y += 45;
	if (Language == 0)    	MassPtr0 = "CANCEL";
	else                                  	                MassPtr0 = "취소";
	if (no == 0xff || ((no == 20 || no == 21) && sel == 0))	KeyDesign(x, y, xw * 2 + 2, yw, MassPtr0, "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, (234 << 16 | 150 << 8 | 46), 0, 16);
	else if (no == 20 || no == 21)                            	KeyDesign(x, y, xw * 2 + 2, yw, MassPtr0, "", LCD_COLOR_WHITE, LCD_COLOR_WHITE, SELECT_COLOR, 0, 16);

	x += xw * 2 + 4;
	if (Language == 0)    	MassPtr0 = "ENTER";
	else                                  	                MassPtr0 = "확인";
	if (no == 0xff || ((no == 22 || no == 23) && sel == 0))	KeyDesign(x, y, xw * 2 + 2, yw, MassPtr0, "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, (234 << 16 | 150 << 8 | 46), 0, 16);
	else if (no == 22 || no == 23)                           	KeyDesign(x, y, xw * 2 + 2, yw, MassPtr0, "", LCD_COLOR_WHITE, LCD_COLOR_WHITE, SELECT_COLOR, 0, 16);

}


char NumberKeyArea(int xp, int yp)
{
	int i, j, x, y;

	if (TouchY > yp && TouchY < yp + 265 && TouchX > xp && TouchX < xp + 215)
	{
		y = yp + 45;
		for (i = 0; i < 6; i++) {
			if (TouchY < y) break;
			else	y += 45;
		}
		x = xp + 55;
		for (j = 0; j < 4; j++) {
			if (TouchX < x) break;
			else	x += 55;
		}

		NumberKeyDesign((i * 4) + j, 1, xp, yp);
		Delay(100);
		NumberKeyDesign((i * 4) + j, 0, xp, yp);

		if (i == 0) {
			if (j == 0)		    return('1');
			else if (j == 1)	return('2');
			else if (j == 2)	return('3');
			else if (j == 3)	return('4');
		}
		else if (i == 1) {
			if (j == 0)		    return('5');
			else if (j == 1)	return('6');
			else if (j == 2)	return('7');
			else if (j == 3)	return('8');
		}
		else if (i == 2) {
			if (j == 0)		    return('9');
			else if (j == 1)	return('0');
			else if (j == 2)	return('.');
			else if (j == 3)	return('-');
		}
        else if (i == 3) {
			if (j == 0)		    return(RT_CLR);
			else if (j == 1)	return(RT_BKSP);
			else if (j == 2)	return(RT_ADD);
			else if (j == 3)	return(RT_SUB);
		}
		else if (i == 4) {
			if (j == 0)		    return(RT_FRB);
			else if (j == 1)	return(RT_ABS);
			else if (j == 2)	return(RT_REL);
			else if (j == 3)	return(RT_SPACE);
		}
		else if (i == 5) {
			if (j == 0 || j == 1)		return(RT_CANCEL);
			else if (j == 2 || j == 3)	return(RT_ENTER);
		}
	}
	return(0);
}
 
double NumberDatain(double dat, char cnt, int x, int y, char *ptr, char *ptr1, char state)
{
	int i, j, k = 0;
	char buf, sss[11], pass[11], manusfg = 0;
	double ReturnDat;
	int EditBkColor = (160 << 16 | 227 << 8 | 177);

	lcd70_get_area(x, y, x + 228, y + 345);
	KeyDesign(x, y, 228, 345, "", "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, LCD_COLOR_GRAY, 0, 0);

	if (strcmp(ptr, "파라메타 비밀번호") == 0 || strcmp(ptr, "프로그램 비밀번호") == 0 || strcmp(ptr, "PARAMETER PASSWORD") == 0 || strcmp(ptr, "PROGRAM PASSWORD") == 0) k = 1;

	HDrawText16((x + 112) - (((strlen(ptr)) * 8) / 2), y + 10, ptr, LCD_COLOR_BLACK, LCD_COLOR_GRAY);    //한글;

	if (strcmp(ptr1, "") != 0) {
		if (Language == 0)	   HDrawText16(x + 5, y + 20, "NOW POSITION", 232, 82);
		else                                                    HDrawText12(x + 5, y + 20, "현재위치", 232, 82);
		HDrawText16((x + 112) - ((strlen(ptr1) * 8) / 2), y + 20, ptr1, 232, 82);
	}

	KeyDesign(x + 30, y + 35, 170, 30, "", "", LCD_COLOR_WHITE, LCD_COLOR_WHITE, EditBkColor, 0, 0);
	NumberKeyDesign(0xff, 0, x + 5, y + 70);
	i = 0;
	for (j = 0; j < 11; j++) { sss[j] = 0; 	pass[j] = 0; }
	TouchClear();

	while (1) {
		TimeDisplay();

		if (TouchPosition() == 1) {

			HDrawText24(x + 40 + (i * 16), y + 39, " ", LCD_COLOR_RED, EditBkColor);
			buf = NumberKeyArea(x + 5, y + 70);

			if (buf) {
				if ((buf >= '0' && buf <= '9') || buf == '.' || (i == 0 && buf == '-')) {
					if (buf == '-')	manusfg = 1;

					if (manusfg == 0 && cnt > i) { // && ( (cnt-3)>i ) ){
						sss[i] = buf;
						pass[i] = '*';
						i++;
						sss[i] = 0;
						pass[i] = 0;
						if (k == 0)	HDrawText24(x + 40, y + 39, sss, LCD_COLOR_RED, EditBkColor);
						else        HDrawText24(x + 40, y + 39, pass, LCD_COLOR_RED, EditBkColor);
					}
					else if (manusfg == 1 && cnt + 1 > i) { // && ( (cnt+1-3)>i ) ){
						sss[i] = buf;
						pass[i] = '*';
						i++;
						sss[i] = 0;
						pass[i] = 0;
						if (k == 0)    HDrawText24(x + 40, y + 39, sss, LCD_COLOR_RED, EditBkColor);
						else        HDrawText24(x + 40, y + 39, pass, LCD_COLOR_RED, EditBkColor);
					}
				}
				else if (buf == RT_BKSP && i > 0) {//뒤로
					if (sss[i] == '-')	manusfg = 0;
					i--;
					sss[i] = 0;
					pass[i] = 0;

					if (k == 0)	   HDrawText24(x + 40, y + 39, sss, LCD_COLOR_RED, EditBkColor);
					else        HDrawText24(x + 40, y + 39, pass, LCD_COLOR_RED, EditBkColor);
					HDrawText24(x + 40 + (i * 16), y + 39, " ", LCD_COLOR_RED, EditBkColor);
				}
				else if (buf == RT_CLR) {//비움
					lcd70_put_area(x, y, x + 228, y + 345);
					ReturnDat = (NON_DATA);
					break;
				}
                
                else if (buf == RT_FRB && state == 0) {//FRB
					lcd70_put_area(x, y, x + 228, y + 345);
					ReturnDat = (FRB_DATA);
					break;
				}
                else if (buf == RT_ABS && state == 0) {//
					lcd70_put_area(x, y, x + 228, y + 345);
					ReturnDat = (1);
					break;
				}
                else if (buf == RT_REL && state == 0) {
					lcd70_put_area(x, y, x + 228, y + 345);
					ReturnDat = (0);
					break;
				}
                else if (buf == RT_SPACE) {
 
				}
                
                
				else if (buf == RT_CANCEL) {
					lcd70_put_area(x, y, x + 228, y + 345);
					ReturnDat = (dat);
					break;
				}
				else if (buf == RT_ENTER) {
					lcd70_put_area(x, y, x + 228, y + 345);

					ReturnDat = (atof(sss));
					break;
				}
				else if (buf == RT_ADD || buf == RT_SUB) {

					lcd70_put_area(x, y, x + 228, y + 345);

					if (dat == NON_DATA) dat = 0;

					if (buf == RT_ADD)	ReturnDat = (dat + atof(sss));
					else 			ReturnDat = (dat - atof(sss));
					break;
				}
			}
			Delay(100);
			TouchClear();
		}
	}
	TouchClear();
	return(ReturnDat);
}




void RtFileKeyPanelDesign(unsigned char no,char sel)
{
    int xp=10,yp=470;
    int x=xp,y=yp;
    int keyxdist=68,keyydist=55,xw=66,yw=53;
    char fntbuf;

    if(Language==0)	fntbuf=16;
    else            fntbuf=12;


    if(Language==0){	MassPtr0="ALL";       MassPtr1="COPY";       }
    else          { MassPtr0="전체";   MassPtr1="복사";    }
    if(no==0xff || (no==0 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,FILE_COLOR,Language,fntbuf);
    else if(no==0)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);

 	x+=keyxdist;
 	if(Language==0)	    MassPtr0="COPY";
	else                MassPtr0="복사";
 	if(no==0xff || (no==1 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,"",LCD_COLOR_BLACK,LCD_COLOR_WHITE,FILE_COLOR,Language,fntbuf);
 	else if(no==1)						KeyDesign(x, y, xw, yw, MassPtr0,"",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);

    x+=keyxdist;
 	if(Language==0){	MassPtr0="ALL";       MassPtr1="DELETE";       }
	else          { MassPtr0="전체";      MassPtr1="삭제";    }
 	if(no==0xff || (no==2 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,FILE_COLOR,Language,fntbuf);
 	else if(no==2)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);

    x+=keyxdist;
 	if(Language==0){	MassPtr0="DELETE";    MassPtr1="";    }
	else          { MassPtr0="삭제";      MassPtr1=""; }
 	if(no==0xff || (no==3 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,FILE_COLOR,Language,fntbuf);
 	else if(no==3)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
 	x+=keyxdist;
 	if(Language==0)	MassPtr0="<";
	else            MassPtr0="<";
 	if(no==0xff || (no==4 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,"",LCD_COLOR_BLACK,LCD_COLOR_WHITE,FILE_COLOR,Language,fntbuf);
 	else if(no==4)						KeyDesign(x, y, xw, yw, MassPtr0,"",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
 	x+=keyxdist;
 	if(Language==0)	MassPtr0=">";
	else            MassPtr0=">";

 	if(no==0xff || (no==5 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,"",LCD_COLOR_BLACK,LCD_COLOR_WHITE,FILE_COLOR,Language,fntbuf);
 	else if(no==5)						KeyDesign(x, y, xw, yw, MassPtr0,"",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
 	x+=keyxdist;
 	if(Language==0){	MassPtr0="PAGE";    MassPtr1="DOWN";    }
	else          { MassPtr0="페이지";     MassPtr1="하"; }

    if(no==0xff || (no==6 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,FILE_COLOR,Language,fntbuf);
 	else if(no==6)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);

 	x+=keyxdist;
 	if(Language==0){	MassPtr0="PAGE";    MassPtr1="UP";    }
	else          { MassPtr0="페이지";     MassPtr1="상"; }
 	if(no==0xff || (no==7 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,FILE_COLOR,Language,fntbuf);
 	else if(no==7)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);

    x+=keyxdist;                                           
 	//if(Language==0){	MassPtr0="FILE";    MassPtr1="CHANGE";    }
	//else                             {  MassPtr0="파일명";  MassPtr1="바꾸기"; }
    MassPtr0="";  MassPtr1="";
 	if(no==0xff || (no==8 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,FILE_COLOR,Language,fntbuf);
 	else if(no==8)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
 	x+=keyxdist;

    if(Language==0){	MassPtr0="FONT";    MassPtr1="";    }
    else                                                    {   MassPtr0="폰트";  MassPtr1=""; }
    if(no==0xff || (no==9 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,FILE_COLOR,Language,fntbuf);
    else if(no==9)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);

 	x+=keyxdist;       
 	if(Language==0)	    MassPtr0="EXIT";
	else                                                    MassPtr0="나가기";   	
 	if(no==0xff || (no==10 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,FILE_COLOR,Language,fntbuf);
 	else if(no==10)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);

 ////////////////////////////////////////////////////////////////////
 	x=xp;  y+=keyydist;
 	if(no==0xff || (no==11 && sel==0))	KeyDesign(x, y, xw, yw, "1","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,NUMBER_COLOR,Language,fntbuf);
 	else if(no==11)                     KeyDesign(x, y, xw, yw, "1","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
 	x+=keyxdist;
 	if(no==0xff || (no==12 && sel==0))	KeyDesign(x, y, xw, yw, "2","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,NUMBER_COLOR,Language,fntbuf);
 	else if(no==12)                     KeyDesign(x, y, xw, yw, "2","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
 	x+=keyxdist;
 	if(no==0xff || (no==13 && sel==0))	KeyDesign(x, y, xw, yw, "3","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,NUMBER_COLOR,Language,fntbuf);
 	else if(no==13)                     KeyDesign(x, y, xw, yw, "3","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
 	x+=keyxdist;
 	if(no==0xff || (no==14 && sel==0))	KeyDesign(x, y, xw, yw, "4","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,NUMBER_COLOR,0,16);
 	else if(no==14)                     KeyDesign(x, y, xw, yw, "4","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==15 && sel==0))	KeyDesign(x, y, xw, yw, "A","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,0,16);
 	else if(no==15)                     KeyDesign(x, y, xw, yw, "A","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==16 && sel==0))	KeyDesign(x, y, xw, yw, "B","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,0,16);
 	else if(no==16)                     KeyDesign(x, y, xw, yw, "B","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==17 && sel==0))	KeyDesign(x, y, xw, yw, "C","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,0,16);
 	else if(no==17)                     KeyDesign(x, y, xw, yw, "C","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==18 && sel==0))	KeyDesign(x, y, xw, yw, "D","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,0,16);
 	else if(no==18)                     KeyDesign(x, y, xw, yw, "D","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==19 && sel==0))	KeyDesign(x, y, xw, yw, "E","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,0,16);
 	else if(no==19)                     KeyDesign(x, y, xw, yw, "E","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==20 && sel==0))	KeyDesign(x, y, xw, yw, "F","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,0,16);
 	else if(no==20)                     KeyDesign(x, y, xw, yw, "F","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==21 && sel==0))	KeyDesign(x, y, xw, yw, "G","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,0,16);
 	else if(no==21)                     KeyDesign(x, y, xw, yw, "G","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x=xp;   y+=keyydist;
 	if(no==0xff || (no==22 && sel==0))	KeyDesign(x, y, xw, yw, "5","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,NUMBER_COLOR,0,16);
 	else if(no==22)                     KeyDesign(x, y, xw, yw, "5","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==23 && sel==0))	KeyDesign(x, y, xw, yw, "6","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,NUMBER_COLOR,0,16);
 	else if(no==23)                     KeyDesign(x, y, xw, yw, "6","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==24 && sel==0))	KeyDesign(x, y, xw, yw, "7","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,NUMBER_COLOR,0,16);
 	else if(no==24)                     KeyDesign(x, y, xw, yw, "7","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==25 && sel==0))	KeyDesign(x, y, xw, yw, "8","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,NUMBER_COLOR,0,16);
 	else if(no==25)                     KeyDesign(x, y, xw, yw, "8","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==26 && sel==0))	KeyDesign(x, y, xw, yw, "H","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,0,16);
 	else if(no==26)                     KeyDesign(x, y, xw, yw, "H","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==27 && sel==0))	KeyDesign(x, y, xw, yw, "I","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,0,16);
 	else if(no==27)                     KeyDesign(x, y, xw, yw, "I","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==28 && sel==0))	KeyDesign(x, y, xw, yw, "J","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,0,16);
 	else if(no==28)                     KeyDesign(x, y, xw, yw, "J","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==29 && sel==0))	KeyDesign(x, y, xw, yw, "K","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,0,16);
 	else if(no==29)                     KeyDesign(x, y, xw, yw, "K","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==30 && sel==0))	KeyDesign(x, y, xw, yw, "L","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,0,16);
 	else if(no==30)                     KeyDesign(x, y, xw, yw, "L","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==31 && sel==0))	KeyDesign(x, y, xw, yw, "M","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,0,16);
 	else if(no==31)                     KeyDesign(x, y, xw, yw, "M","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==32 && sel==0))	KeyDesign(x, y, xw, yw, "N","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,0,16);
 	else if(no==32)                     KeyDesign(x, y, xw, yw, "N","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x=xp;   y+=keyydist;
 	if(no==0xff || (no==33 && sel==0))	KeyDesign(x, y, xw, yw, "9","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,NUMBER_COLOR,0,16);
 	else if(no==33)                     KeyDesign(x, y, xw, yw, "9","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==34 && sel==0))	KeyDesign(x, y, xw, yw, "0","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,NUMBER_COLOR,0,16);
 	else if(no==34)                     KeyDesign(x, y, xw, yw, "0","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==35 && sel==0))	KeyDesign(x, y, xw, yw, ".","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,ADD_COLOR,0,16);
 	else if(no==35)                     KeyDesign(x, y, xw, yw, ".","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==36 && sel==0))	KeyDesign(x, y, xw, yw, "-","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,ADD_COLOR,0,16);
 	else if(no==36)                     KeyDesign(x, y, xw, yw, "-","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==37 && sel==0))	KeyDesign(x, y, xw, yw, "O","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,Language,fntbuf);
 	else if(no==37)                     KeyDesign(x, y, xw, yw, "O","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
 	x+=keyxdist;
 	if(no==0xff || (no==38 && sel==0))	KeyDesign(x, y, xw, yw, "P","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,Language,fntbuf);
 	else if(no==38)                     KeyDesign(x, y, xw, yw, "P","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
 	x+=keyxdist;
 	if(no==0xff || (no==39 && sel==0))	KeyDesign(x, y, xw, yw, "Q","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,Language,fntbuf);
 	else if(no==39)                     KeyDesign(x, y, xw, yw, "Q","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
 	x+=keyxdist;
 	if(no==0xff || (no==40 && sel==0))	KeyDesign(x, y, xw, yw, "R","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,Language,fntbuf);
 	else if(no==40)                     KeyDesign(x, y, xw, yw, "R","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
 	x+=keyxdist;
 	if(no==0xff || (no==41 && sel==0))	KeyDesign(x, y, xw, yw, "S","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,Language,fntbuf);
 	else if(no==41)                     KeyDesign(x, y, xw, yw, "S","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
 	x+=keyxdist;
 	if(no==0xff || (no==42 && sel==0))	KeyDesign(x, y, xw, yw, "T","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,0,16);
 	else if(no==42)                     KeyDesign(x, y, xw, yw, "T","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==43 && sel==0))	KeyDesign(x, y, xw, yw, "U","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,0,16);
 	else if(no==43)                     KeyDesign(x, y, xw, yw, "U","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);



 	x=xp;   y+=keyydist;
 	if(Language==0)	    MassPtr0="SPACE";
	else                MassPtr0="스페이스";
 	if(no==0xff || (no==44 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,"",LCD_COLOR_BLACK,LCD_COLOR_WHITE,ENTER_COLOR,Language,fntbuf);
 	else if(no==44)                     KeyDesign(x, y, xw, yw, MassPtr0,"",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
 	x+=keyxdist;
 	if(Language==0)	    MassPtr0="B/S";
	else                MassPtr0="뒤로";
 	if(no==0xff || (no==45 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,"",LCD_COLOR_BLACK,LCD_COLOR_WHITE,ENTER_COLOR,Language,fntbuf);
 	else if(no==45)                     KeyDesign(x, y, xw, yw, MassPtr0,"",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
 	x+=keyxdist;
 	if(Language==0)	    MassPtr0="CANCEL";
	else                MassPtr0="취소";
 	if(no==0xff || (no==46 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,"",LCD_COLOR_BLACK,LCD_COLOR_WHITE,ENTER_COLOR,Language,fntbuf);
 	else if(no==46)                     KeyDesign(x, y, xw, yw, MassPtr0,"",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
 	x+=keyxdist;
 	if(Language==0)	    MassPtr0="ENTER";
	else                MassPtr0="확인";
 	if(no==0xff || (no==47 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,"",LCD_COLOR_BLACK,LCD_COLOR_WHITE,ENTER_COLOR,Language,fntbuf);
 	else if(no==47)                     KeyDesign(x, y, xw, yw, MassPtr0,"",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);

    x+=keyxdist;
    if(Language==0){	MassPtr0="PARAME";    MassPtr1="RomToUsb"; }
    else          {     MassPtr0="PARAME";    MassPtr1="RomToUsb"; }
    if(no==0xff || (no==48 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,ENTER_COLOR,Language,fntbuf);
    else if(no==48)                     KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);

 	x+=keyxdist;
    if(Language==0){	MassPtr0="PARAME";    MassPtr1="ToRom"; }
    else          {     MassPtr0="PARAME";    MassPtr1="ToRom"; }
    if(no==0xff || (no==49 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,ENTER_COLOR,Language,fntbuf);
    else if(no==49)                     KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);

 	x+=keyxdist;
 	if(no==0xff || (no==50 && sel==0))	KeyDesign(x, y, xw, yw, "V","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,0,16);
 	else if(no==50)                     KeyDesign(x, y, xw, yw, "V","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==51 && sel==0))	KeyDesign(x, y, xw, yw, "W","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,0,16);
 	else if(no==51)                     KeyDesign(x, y, xw, yw, "W","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==52 && sel==0))	KeyDesign(x, y, xw, yw, "X","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,0,16);
 	else if(no==52)                     KeyDesign(x, y, xw, yw, "X","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==53 && sel==0))	KeyDesign(x, y, xw, yw, "Y","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,0,16);
 	else if(no==53)                     KeyDesign(x, y, xw, yw, "Y","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
 	x+=keyxdist;
 	if(no==0xff || (no==54 && sel==0))	KeyDesign(x, y, xw, yw, "Z","",LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,0,16);
 	else if(no==54)                     KeyDesign(x, y, xw, yw, "Z","",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,0,16);
}

 
 

char RtFileKeyArea(void)
{
	int xps = 10, yps = 470;
    int keyxdist=68,keyydist=55;
	int x = xps, y = yps;
	int i, j;

	if (TouchY > yps && TouchY < yps+(5*keyydist) && TouchX > xps && TouchX < xps+(11*keyxdist)) {
		y = yps + keyydist;
		for (i = 0; i < 5; i++) {
			if (TouchY < y) break;
			else	y += keyydist;
		}
		x = xps + keyxdist;
		for (j = 0; j < 11; j++) {
			if (TouchX < x) break;
			else	x += keyxdist;
		}
		RtFileKeyPanelDesign((i * 11) + j, 1);
		Delay(50);
		RtFileKeyPanelDesign((i * 11) + j, 0);


		if (i == 0) {
			if (j == 0)		    return(RT_ALL_COPY);
			else if (j == 1)	return(RT_COPY);
			else if (j == 2)	return(RT_ALL_DELETE);
			else if (j == 3)	return(RT_DELETE);
			else if (j == 3)   return(RT_DELETE);
   			else if (j == 4)   return(RT_LEFT); 
			else if (j == 6)	return(RT_PGDOWN);
			else if (j == 7)	return(RT_PGUP);
			else if (j == 8)	return(RT_RENAME);
			else if (j == 9)   return(RT_FONT);
			else if (j == 10)	return(RT_FILE);
		}
		else if (i == 1) {
			if (j == 0)		return('1');
			else if (j == 1)	return('2');
			else if (j == 2)	return('3');
			else if (j == 3)	return('4');
			else if (j == 4)	return('A');
			else if (j == 5)	return('B');
			else if (j == 6)	return('C');
			else if (j == 7)	return('D');
			else if (j == 8)	return('E');
			else if (j == 9)	return('F');
			else if (j == 10)	return('G');
		}
		else if (i == 2) {
			if (j == 0)		return('5');
			else if (j == 1)	return('6');
			else if (j == 2)	return('7');
			else if (j == 3)	return('8');
			else if (j == 4)	return('H');
			else if (j == 5)	return('I');
			else if (j == 6)	return('J');
			else if (j == 7)	return('K');
			else if (j == 8)	return('L');
			else if (j == 9)	return('M');
			else if (j == 10)	return('N');
		}
		else if (i == 3) {
			if (j == 0)		return('9');
			else if (j == 1)	return('0');
			else if (j == 2)	return('.');
			else if (j == 3)	return('-');
			else if (j == 4)	return('O');
			else if (j == 5)	return('P');
			else if (j == 6)	return('Q');
			else if (j == 7)	return('R');
			else if (j == 8)	return('S');
			else if (j == 9)	return('T');
			else if (j == 10)	return('U');
		}
		else if (i == 4) {
			if (j == 0)		return(' ');
			else if (j == 1)	return(RT_BKSP);
			else if (j == 2)	return(RT_CANCEL);
			else if (j == 3)	return(RT_ENTER);
			else if (j == 4)	return(RT_ROM_TO_USB);
			else if (j == 5)	return(RT_USB_TO_ROM);
			else if (j == 6)	return('V');
			else if (j == 7)	return('W');
			else if (j == 8)	return('X');
			else if (j == 9)	return('Y');
			else if (j == 10)	return('Z');
		}
	}
	return(0);
}


void RobotOpPanelDesign(unsigned char no,char sel)
{

}

int RobotOpAreaPanelArea(void)
{
	return(-1);
}


void RtFilePanelDesign(unsigned char no,char sel)
{
    int xp=779,yp=430;
    int x=xp,y=yp;
    int keyxdist=80,xw=78,yw=43;
    char fntbuf;
    int clolr=0;


    if(Language==0)	fntbuf=16;
    else            fntbuf=12;


    if(AutoState[GROUP_A] == AUTO_STATE || AutoState[GROUP_A] == STEP_STATE || AutoState[GROUP_A] == MPG_STATE || AutoState[GROUP_B] == AUTO_STATE || AutoState[GROUP_B] == STEP_STATE || AutoState[GROUP_B] == MPG_STATE)
	{
		if(Language==0){	MassPtr0="ROBOT";   MassPtr1="FINGER";    }
		else          {	 MassPtr0="로보트";   MassPtr1="핑거"; }
		if(no==0xff || (no==0 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,Language,fntbuf);
		else if(no==0)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
	}
	else
	{
		if(Language==0){	MassPtr0="NEW";   MassPtr1="";    }
		else          { MassPtr0="새로열기";   MassPtr1=""; }
		if(no==0xff || (no==0 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,FILE_COLOR,Language,fntbuf);
		else if(no==0)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
	}

 	x+=keyxdist;
 	if(AutoState[GROUP_A] == AUTO_STATE || AutoState[GROUP_A] == STEP_STATE || AutoState[GROUP_A] == MPG_STATE || AutoState[GROUP_B] == AUTO_STATE || AutoState[GROUP_B] == STEP_STATE || AutoState[GROUP_B] == MPG_STATE)
	{
 		if(Language==0){	MassPtr0="AR ROBOT";   MassPtr1="FINGER";    }
 		else          {	 MassPtr0="보조로보트";   MassPtr1="핑거"; }
 		if(no==0xff || (no==1 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,Language,fntbuf);
 		else if(no==1)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
	}
	else
	{
		if(Language==0){	MassPtr0="OPEN";   MassPtr1="";    }
		else          { MassPtr0="열기";   MassPtr1=""; }
		if(no==0xff || (no==1 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,FILE_COLOR,Language,fntbuf);
		else if(no==1)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
	}


    x+=keyxdist;
    if(Language==0){	MassPtr0="SAVE";   MassPtr1="";    }
	else          { MassPtr0="저장";   MassPtr1=""; }
 	if(no==0xff || (no==2 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,FILE_COLOR,Language,fntbuf);
 	else if(no==2)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);




 	x=xp;  y+=45;
 	if(AutoState[GROUP_A] == AUTO_STATE || AutoState[GROUP_A] == STEP_STATE || AutoState[GROUP_A] == MPG_STATE || AutoState[GROUP_B] == AUTO_STATE || AutoState[GROUP_B] == STEP_STATE || AutoState[GROUP_B] == MPG_STATE)
 	{
 		if(Language==0){	MassPtr0="CHUCK";   MassPtr1="ON/OFF";    }
 		else          {	 MassPtr0="척";   MassPtr1="ON/OFF"; }
 		if(no==0xff || (no==3 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,Language,fntbuf);
 		else if(no==3)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
 	}
 	else
 	{
 		if(Language==0){	MassPtr0="FILE";   MassPtr1="";    }
 		else          { MassPtr0="파일";   MassPtr1=""; }
 		if(no==0xff || (no==3 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,FILE_COLOR,Language,fntbuf);
 		else if(no==3)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
 	}


 	x+=keyxdist;
    if(Language==0){	MassPtr0="PARAMETER";   MassPtr1="";    }
	else          { MassPtr0="파라메타";   MassPtr1=""; }
 	if(no==0xff || (no==4 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,NUMBER_COLOR,Language,fntbuf);
 	else if(no==4)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);

    x+=keyxdist;
 	if(Language==0){	MassPtr0="SETUP";   MassPtr1="";    }
	else          { MassPtr0="설정";   MassPtr1=""; }
 	if(no==0xff || (no==5 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,"",LCD_COLOR_BLACK,LCD_COLOR_WHITE,NUMBER_COLOR,Language,fntbuf);
 	else if(no==5)						KeyDesign(x, y, xw, yw, MassPtr0,"",LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
 
 	x=xp;  y+=45;
    if(Language==0){	MassPtr0="MANUAL";   MassPtr1="";    }
	else          { MassPtr0="수동";   MassPtr1=""; }
    if(no==0xff || (no==6 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,NUMBER_COLOR,Language,fntbuf);
 	else if(no==6)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);

    x+=keyxdist;
    if(Language==0){	MassPtr0="FRB";   MassPtr1="PROGRAM";    }
	else          { MassPtr0="FRB";   MassPtr1="프로그램"; }
 	if(no==0xff || (no==7 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,NUMBER_COLOR,Language,fntbuf);
 	else if(no==7)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);

    x+=keyxdist;
    if(AutoRunState==0)
    {
        if(Language==0){	MassPtr0="ONE";   MassPtr1="RUN";    }
        else          {     MassPtr0="한번동작";   MassPtr1=""; }
    }
    else {
        if(Language==0){	MassPtr0="CONTIN";   MassPtr1="RUN";    }
        else          {     MassPtr0="연속동작";   MassPtr1=""; }
    }
    clolr = NUMBER_COLOR;
    if(AutoRunState)  clolr = LCD_COLOR_GREEN;
 	if(no==0xff || (no==8 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,clolr,Language,fntbuf);
 	else if(no==8)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);

 	x=xp;  y+=45;
    
 
    if(Language==0){	MassPtr0="ROBOTA";   MassPtr1="AUTO";    }
	else          { MassPtr0="ROBOTA";   MassPtr1="자동"; }
    clolr = APB_COLOR;
    if((no==9 && sel) || (AutoState[GROUP_A] == AUTO_STATE))       clolr = SELECT_COLOR;
    if(no==0xff || no==9)                       KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,clolr,Language,fntbuf);
    
    x+=keyxdist;
    if(Language==0){	MassPtr0="ROBOTB";   MassPtr1="AUTO";    }
	else          { MassPtr0="ROBOTB";   MassPtr1="자동"; }
	//if(no==0xff || (no==10 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,Language,fntbuf);
	//else if(no==10)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
    clolr = APB_COLOR;
    if((no==10 && sel) || (AutoState[GROUP_B] == AUTO_STATE))       clolr = SELECT_COLOR;
    if(no==0xff || no==10)                      KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,clolr,Language,fntbuf);
    
    x+=keyxdist;
    if(Language==0){	MassPtr0="ROBOTAB";   MassPtr1="AUTO";    }
	else          {     MassPtr0="ROBOTAB";   MassPtr1="자동"; }
	//if(no==0xff || (no==11 && sel==0))	KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,APB_COLOR,Language,fntbuf);
	//else if(no==11)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_BLACK,SELECT_COLOR,Language,fntbuf);
    clolr = APB_COLOR;
    if((no==11 && sel) || (AutoState[GROUP_A] == AUTO_STATE && AutoState[GROUP_B] == AUTO_STATE))       clolr = SELECT_COLOR;
    if(no==0xff || no==11)                      KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,clolr,Language,fntbuf);

	x=xp;  y+=45;
    if(Language==0){	MassPtr0="ROBOTA";   MassPtr1="STEP";    }
	else          {     MassPtr0="ROBOTA";   MassPtr1="스텝"; }
    clolr = APB_COLOR;
	if((no==12 && sel) || (AutoState[GROUP_A] == STEP_STATE))       clolr = SELECT_COLOR;
	if(no==0xff || no==12)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,clolr,Language,fntbuf);

	x+=keyxdist;
	if(Language==0){	MassPtr0="ROBOTB";   MassPtr1="STEP";    }
	else          {     MassPtr0="ROBOTB";   MassPtr1="스텝"; }
    clolr = APB_COLOR;
    if((no==13 && sel) || (AutoState[GROUP_B] == STEP_STATE))       clolr = SELECT_COLOR;
	if(no==0xff || no==13)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,clolr,Language,fntbuf);

	x+=keyxdist;
	if(Language==0){	MassPtr0="ROBOTAB";   MassPtr1="STEP";    }
	else          {     MassPtr0="ROBOTAB";   MassPtr1="스텝"; }
	clolr = APB_COLOR;
    if((no==14 && sel) || (AutoState[GROUP_A] == STEP_STATE && AutoState[GROUP_B] == STEP_STATE))       clolr = SELECT_COLOR;
	if(no==0xff || no==14)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,clolr,Language,fntbuf);


	x=xp;  y+=45;
	if(Language==0){	MassPtr0="ROBOTA";   MassPtr1="MPG";    }
	else          {     MassPtr0="ROBOTA";   MassPtr1="MPG"; }
	clolr = APB_COLOR;
    if((no==15 && sel) || (AutoState[GROUP_A] == MPG_STATE))       clolr = SELECT_COLOR;
	if(no==0xff || no==15)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,clolr,Language,fntbuf);

	x+=keyxdist;
	if(Language==0){	MassPtr0="ROBOTB";   MassPtr1="MPG";    }
	else          {     MassPtr0="ROBOTB";   MassPtr1="MPG"; }
	clolr = APB_COLOR;
    if((no==16 && sel) || (AutoState[GROUP_B] == MPG_STATE))       clolr = SELECT_COLOR;
	if(no==0xff || no==16)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,clolr,Language,fntbuf);

	x+=keyxdist;
	if(Language==0){	MassPtr0="ROBOTAB";   MassPtr1="MPG";    }
	else          {     MassPtr0="ROBOTAB";   MassPtr1="MPG"; }
	clolr = APB_COLOR;
    if((no==17 && sel) || (AutoState[GROUP_A] == MPG_STATE && AutoState[GROUP_B] == MPG_STATE))       clolr = SELECT_COLOR;
	if(no==0xff || no==17)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,clolr,Language,fntbuf);


	x=xp;  y+=45;
//	if(Language==0){	MassPtr0="ROBOTA";   MassPtr1="STOP";    }
//	else          {     MassPtr0="ROBOTA";   MassPtr1="정지"; }
	if(Language==0){	MassPtr0="";   MassPtr1="";    }
	else          {     MassPtr0="";   MassPtr1=""; }
	clolr = APB_COLOR;
    if((no==18 && sel) || (AutoState[GROUP_A] == STOP_STATE))       clolr = SELECT_COLOR;
	if(no==0xff || no==18)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,clolr,Language,fntbuf);

	x+=keyxdist;
	//if(Language==0){	MassPtr0="ROBOTB";   MassPtr1="STOP";    }
	//else          {     MassPtr0="ROBOTB";   MassPtr1="정지"; }
	if(Language==0){	MassPtr0="";   MassPtr1="";    }
	else          {     MassPtr0="";   MassPtr1=""; }
	clolr = APB_COLOR;
    if((no==19 && sel) || (AutoState[GROUP_B] == STOP_STATE))       clolr = SELECT_COLOR;
	if(no==0xff || no==19)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,clolr,Language,fntbuf);

	x+=keyxdist;
	if(Language==0){	MassPtr0="ROBOTAB";   MassPtr1="STOP";    }
	else          {     MassPtr0="ROBOTAB";   MassPtr1="정지"; }
	clolr = APB_COLOR;
    if((no==20 && sel) || (AutoState[GROUP_A] == STOP_STATE && AutoState[GROUP_B] == STOP_STATE))       clolr = SELECT_COLOR;
	if(no==0xff || no==20)						KeyDesign(x, y, xw, yw, MassPtr0,MassPtr1,LCD_COLOR_BLACK,LCD_COLOR_WHITE,clolr,Language,fntbuf);

	//Delay(10);
}

char FilePanelArea(void)
{
	int xps = 779, yps = 430;
	int xpe = 1017, ype = 743;
	int x = xps, y = yps;
	int i, j;

	if (TouchY > yps && TouchY < ype && TouchX > xps && TouchX < xpe)
	{
		y = yps + 45;
		for (i = 0; i < 7; i++) {
			if (TouchY < y) break;
			else	y += 45;
		}
		x = xps + 80;
		for (j = 0; j < 3; j++) {
			if (TouchX < x) break;
			else	x += 80;
		}
        int sel = (i * 3) + j;
		RtFilePanelDesign(sel, 1);
		Delay(50);
		RtFilePanelDesign(sel, 0);

        sel += 1; 
        /*
        if(sel == 10) //
        {
            AutoState[ROBOTA] = AUTO_STATE;
        }
        else if(sel == 11) //
        {
            AutoState[ROBOTB] = AUTO_STATE;
        }
        else if(sel == 12) //
        {
            AutoState[ROBOTA] = AUTO_STATE;
            AutoState[ROBOTB] = AUTO_STATE;
        }
        else if(sel == 13) //
        {
            AutoState[ROBOTA] = STEP_STATE;
        }
        else if(sel == 14) //
        {
            AutoState[ROBOTB] = STEP_STATE;
        }
        else if(sel == 15) //
        {
            AutoState[ROBOTA] = STEP_STATE;
            AutoState[ROBOTB] = STEP_STATE;
        }
        else if(sel == 16) //
        {
            AutoState[ROBOTA] = MPG_STATE;
        }
        else if(sel == 17) //
        {
            AutoState[ROBOTB] = MPG_STATE;
        }
        else if(sel == 18) //
        {
            AutoState[ROBOTA] = MPG_STATE;
            AutoState[ROBOTB] = MPG_STATE;
        }*/
        
		return(sel);
	}
	return(0);
}





int HorizontalScaleArea(int x, int y, int xw, int yw, short MaxDat, short SetupDat, int Color)
{
	int PixelPosition = 0;
	int TouchPosition = 0;

	//SetupDat가  -1 보다 크면 그래프바에 설정한다
	if ((TouchX >= x + 5 && TouchX <= x + xw - 5 && TouchY >= y && TouchY <= y + yw) || SetupDat > -1)
	{
		float scale = (float)MaxDat / (xw - 10);  //양끝의 5픽셀은 사용하지 안는다

		if (SetupDat > -1)
		{
			PixelPosition = (int)(SetupDat / scale);
			TouchPosition = SetupDat;
		}
		else
		{
			PixelPosition = (TouchX - (x + 5));
			TouchPosition = (int)((TouchX - (x + 5)) * scale);
		}

		//sprintf(str, "%d    %d     ", TouchX, TouchPosition);
		//HDrawText16(200,60,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);

		KeyDesign(x, y, xw, yw, "", "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, Color, 0, 16);

        if(TouchPosition >= MaxDat) TouchPosition = MaxDat-1;
		sprintf(str, "%d", TouchPosition);
		int len = strlen(str) * 8;
		HDrawText16((x + (xw / 2)) - (len / 2), y + (yw / 2) - 8, str, LCD_COLOR_BLACK, Color);

		DrawNotRect((x + 4) + PixelPosition, y + 5, 2, yw - 10);

		return(TouchPosition);
	}
	return(-1);
}

int VerticalScaleArea(int x, int y, int xw, int yw, short MaxDat, short SetupDat, int Color)
{
	int PixelPosition = 0;
	int TouchPosition = 0;
	//SetupDat가  -1 보다 크면 그래프바에 설정한다
	if ((TouchX >= x && TouchX <= x + xw && TouchY >= y + 5 && TouchY <= y + yw - 5) || SetupDat > -1)
	{
		float scale = (float)MaxDat / (yw - 10);  //양끝의 5픽셀은 사용하지 안는다

		if (SetupDat > -1)
		{
			PixelPosition = (int)(SetupDat / scale);
			TouchPosition = SetupDat;
		}
		else
		{
			PixelPosition = (TouchY - (y + 5));
			TouchPosition = (int)((TouchY - (y + 5)) * scale);
		}

		KeyDesign(x, y, xw, yw, "", "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, Color, 0, 16);

        if(TouchPosition >= MaxDat) TouchPosition = MaxDat-1;
		sprintf(str, "%d", TouchPosition);
		int len = strlen(str) * 8;
		HDrawText16((x + (xw / 2)) - (len / 2), y + (yw / 2), str, LCD_COLOR_BLACK, Color);
		DrawNotRect((x + 5), (y + 4) + PixelPosition, xw - 10, 3);

		return(TouchPosition);
	}
	return(-1);
}

int ManualSpeedScrollBar(int dat)
{
	HDrawText16(7 + 4, 440, "SPEED", LCD_COLOR_BLACK, MAIN_SCREEN_COLOR);
    
    int line = VerticalScaleArea(7, 460, 50, 286, 100, dat, (184 << 16 | 188 << 8 | 14));
    if(line != -1) ManualSpeed = line;
    //if(line != -1) ManualSpeed = line / 3;

    if(line == 0)
    {
    	VerticalScaleArea(7, 460, 50, 286, 100, 1, (184 << 16 | 188 << 8 | 14));
    	line = 1;
    }
    return(line);
}
int ManualRotateScrollBar(int dat)
{
	HDrawText16(62, 440, "ROTATE", LCD_COLOR_BLACK, MAIN_SCREEN_COLOR);
	int line = VerticalScaleArea(62, 460, 50, 286, 360, dat, (184 << 16 | 188 << 8 | 14));
    if(line != -1) ManualRotate = line;
    return(line);
}

//int ManualSetupSpeedScrollBar(int dat)
//{
//	HDrawText16(680, 65, "MPG SPEED", LCD_COLOR_BLACK, APB_COLOR);
//	int line = VerticalScaleArea(680, 90, 50, 286, 100, dat, (184 << 16 | 188 << 8 | 14));
//    if(line != -1) SetupSpeed = line;
//    return(line);
//}

int ToolNumberSelect(void)
{
    int fg = 0;
	for (int i = 0; i < 8; i++)
	{
		if (TouchX >= 132 && TouchX <= 132 + 40 && TouchY >= 460 + (i * 35) && TouchY <= 460 + (i * 35) + 40)
        {
			ManualToolNumber = i + 1;
            fg = 1;
        }
	}

	for (int i = 0; i < 8; i++)
	{
		int Color = 0;
		sprintf(str, "T%d", i+1);
		if (i + 1 == ManualToolNumber) 	Color = LCD_COLOR_RED;
		else                        Color = ADD_COLOR;
		KeyDesign(132, 460 + (i * 35), 40, 40, str, "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, Color, Language, 16);
	}
    return(fg);
}


/*
int MiddlePositionEdit(char sel)
{
    int fg = 0;
	if (TouchX >= 120 && TouchX <= 120 + 70 && TouchY >= 700 && TouchY <= 730)
    {
        KeyDesign(120, 700, 70, 35, str, "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, LCD_COLOR_RED, Language, 16);
        double fbuf = NumberDatain(ManualMiddlePosition, 15, 400, 300,"","");
        if(fbuf != NON_DATA)
            ManualMiddlePosition = fbuf;
        fg = 1;
	}
    
    if(sel == 0 || fg)
    {
        if(Language==0)  HDrawText16(120,675,"Mid Posi",LCD_COLOR_BLACK,APB_COLOR);  
        else             HDrawText16(120,675,"중간위치",LCD_COLOR_BLACK,APB_COLOR);     
        sprintf(str, "%0.2lf", ManualMiddlePosition); 
        KeyDesign(120, 700, 70, 35, str, "", LCD_COLOR_BLACK, LCD_COLOR_WHITE, FILE_COLOR, Language, 16);
    }
    return(fg);
}
*/

 
 

