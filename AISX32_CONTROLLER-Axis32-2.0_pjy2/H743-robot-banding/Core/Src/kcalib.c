

#include "drv_lcd.h"

/*
#include "main.h"
#include "stm32f429i_discovery_lcd.h"
#include "system.h"
#include "spi.h"
#include "ar1020.h"
#include "encoder.h"
#include "serial.h"
#include "adc.h"
#include "rtc.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>	


#include "kcalib.h"
//#include "KDataSend.h"
#include "kkey.h"
#include "kmain.h"
#include "kmanual.h"
#include "Kparameter.h"
#include "kdatasetup.h"
#include "kservo.h"
#include "kprogram.h"
#include "kinvert.h"
#include "kfile.h"
#include "kRun.h"

#include "s25lf.h"
*/

//0x200150b0
//0x2001585e 
//#define LCD_HEIGHT 768
//#define LCD_WIDTH 1024
//0x20015030  +  0x80

unsigned short TSC_Value_X,TSC_Value_Y;
extern unsigned short TouchX,TouchY; //터치판넬 위치 저장
extern float TOUCH_CLB[6]; //터치켈리브레이션 데이타버퍼


//double TOUCH_CLB[0] = -0.203811, TOUCH_CLB[1] = -0.001328, TOUCH_CLB[2] = 825.413940, TOUCH_CLB[3] = -0.000720, TOUCH_CLB[4] = 0.125345, TOUCH_CLB[5] = -21.958294;

extern int BelTimer;




void TP_GetMedianAdXY(void)	//10번을 읽어서 5번째값을 저장
{
	unsigned int xx,yy;
	char buffer[60];
	unsigned short madx[10];
	unsigned short mady[10];

	int i;

    TouchClear();

	for (i=0; i<10; i++)
	{
		while(1)
		{
           
			if(GetTouchPoint(&xx, &yy))
			{
                sprintf(buffer, "CNT = %4d", i);
                HDrawText24(30 ,450,buffer,0,LCD_COLOR_WHITE);
        
				madx[i]=xx;
				mady[i]=yy;
				break;
			}
            Delay(100);
		}
	}
	//TSC_Value_X = madx[5];
	//TSC_Value_Y = mady[5];
    
    
    TSC_Value_X = 0;
	TSC_Value_Y = 0;
    	//1번에서 9번까지 합산하여 8로 나눈다
    for (i=1; i<9; i++)
    {
        TSC_Value_X += madx[i];
        TSC_Value_Y += mady[i];
    }
    TSC_Value_X /= 8;
    TSC_Value_Y /= 8;
    

	for (i=0; i<10; i++)
	{
		sprintf(buffer, "x=%4d; y=%4d   ", madx[i], mady[i]);
		HDrawText16(600 ,70+(i*20),buffer,0,LCD_COLOR_WHITE);
	}
	
}

/*
void TP_GetMedianAdXY(void)
{
	unsigned int xx,yy;

    TouchClear();

    while(1)
    {
        if(GetTouchPoint(&xx, &yy))
        {
            TSC_Value_X=xx;
            TSC_Value_Y=yy;
            break;
        }
        Delay(100);
    }
}
*/
void Tget_xy(void)
{
	//TouchX = (unsigned short)(TOUCH_CLB[0] * TSC_Value_X + TOUCH_CLB[1] * TSC_Value_Y + TOUCH_CLB[2]);
	//TouchY = (unsigned short)(TOUCH_CLB[3] * TSC_Value_X + TOUCH_CLB[4] * TSC_Value_Y + TOUCH_CLB[5]);
    
    
    
      TouchX = (int)((float)(TSC_Value_X - TOUCH_CLB[0]) / TOUCH_CLB[2]);
      TouchY = (int)((float)(TSC_Value_Y - TOUCH_CLB[1]) / TOUCH_CLB[3]);
}

int tsi,tsc;

void TS_Calibration(void)
{
  	int i;
  	unsigned int coordinate_X[5];
  	unsigned int coordinate_Y[5];

  	unsigned short Xd[5]={(LCD_WIDTH / 2),  1 * (LCD_WIDTH / 5),  4 * (LCD_WIDTH / 5),  4 * (LCD_WIDTH / 5),  1 * (LCD_WIDTH / 5)};
  	unsigned short Yd[5]={(LCD_HEIGHT / 2), 1 * (LCD_HEIGHT / 5), 1 * (LCD_HEIGHT / 5), 4 * (LCD_HEIGHT / 5), 4 * (LCD_HEIGHT / 5)};

    double d = 0.0, dx1 = 0.0, dx2 = 0.0, dx3 = 0.0, dy1 = 0.0, dy2 = 0.0, dy3 = 0.0;
  	uint32_t X2[5];
  	uint32_t Y2[5];
  	uint32_t XxY[5];
  	uint32_t XxXd[5];
  	uint32_t YxXd[5];
  	uint32_t XxYd[5];
  	uint32_t YxYd[5];
  	uint32_t alfa = 0, beta = 0, chi = 0, Kx = 0, Ky = 0, Lx = 0, Ly = 0;
  	uint16_t epsilon = 0, fi = 0, Mx = 0, My = 0;
  	char buffer[60];
    
    
    //for(i=0;i<5;i++)        Ellipse(Xd[i], Yd[i],15,15,  LCD_COLOR_BLUE);

  	TouchClear();

  	for(i=0;i<5;i++)
  	{
  		tsi=i;
  		tsc=1;
  		Ellipse(Xd[i], Yd[i] , 6,6, LCD_COLOR_RED);     //터치위치 그리기(Xd[i], Yd[i]);
  		Ellipse(Xd[i], Yd[i] , 5,5, LCD_COLOR_RED);     //터치위치 그리기(Xd[i], Yd[i]);
  		Ellipse(Xd[i], Yd[i] , 4,4, LCD_COLOR_RED);     //터치위치 그리기(Xd[i], Yd[i]);
  		Ellipse(Xd[i], Yd[i] , 3,3, LCD_COLOR_RED);     //터치위치 그리기(Xd[i], Yd[i]);
  		Ellipse(Xd[i], Yd[i] , 2,2, LCD_COLOR_RED);     //터치위치 그리기(Xd[i], Yd[i]);

        //void Ellipse(long xcent, long ycent, long rx, long ry, unsigned int color){;
        
  		Delay(900);	//0.9 sec
  		TP_GetMedianAdXY();		//터치좌표를 읽는다

  		Ellipse(Xd[i], Yd[i],8,8, LCD_COLOR_BLUE);
  		Delay(300);	//0.3 sec
  		Ellipse(Xd[i], Yd[i],10,10,  LCD_COLOR_BLUE);

  		//Delay(900);	//0.9 sec

  		coordinate_X[i] = TSC_Value_X;
  		coordinate_Y[i] = TSC_Value_Y;

  		sprintf(buffer, "x=%4d; y=%4d", TSC_Value_X, TSC_Value_Y);
  		HDrawText24(10 ,150+(i*30),buffer,0,LCD_COLOR_WHITE);
        
        Delay(2000);	//2 sec

  		TouchClear();
  	}

  	tsc=4;

  	for(i=0;i<5;i++)
  	{
  		X2[i] = coordinate_X[i]*coordinate_X[i];
  		Y2[i] = coordinate_Y[i]*coordinate_Y[i];
  		XxY[i] = coordinate_X[i]*coordinate_Y[i];
  		XxXd[i] = coordinate_X[i] * Xd[i];
  		YxXd[i] = coordinate_Y[i] * Xd[i];
  		XxYd[i] = coordinate_X[i] * Yd[i];
  		YxYd[i] = coordinate_Y[i] * Yd[i];
  	}

  	alfa = X2[0] + X2[1] + X2[2] + X2[3] + X2[4];
  	beta = Y2[0] + Y2[1] + Y2[2] + Y2[3] + Y2[4];
  	chi = XxY[0] + XxY[1] + XxY[2] + XxY[3] + XxY[4];
  	epsilon = coordinate_X[0] + coordinate_X[1] + coordinate_X[2] + coordinate_X[3] + coordinate_X[4];
  	fi = coordinate_Y[0] + coordinate_Y[1] + coordinate_Y[2] + coordinate_Y[3] + coordinate_Y[4];
  	Kx = XxXd[0] + XxXd[1] + XxXd[2] + XxXd[3] + XxXd[4];
  	Ky = XxYd[0] + XxYd[1] + XxYd[2] + XxYd[3] + XxYd[4];
  	Lx = YxXd[0] + YxXd[1] + YxXd[2] + YxXd[3] + YxXd[4];
  	Ly = YxYd[0] + YxYd[1] + YxYd[2] + YxYd[3] + YxYd[4];
  	Mx = Xd[0] + Xd[1] + Xd[2] + Xd[3] + Xd[4];
  	My = Yd[0] + Yd[1] + Yd[2] + Yd[3] + Yd[4];

  	d = 5 * ( ((double)alfa * beta) - ((double)chi * chi) ) + 2 * ((double)chi * epsilon * fi) - ((double)alfa * fi * fi ) - ( (double)beta * epsilon * epsilon );
  	dx1 = 5 * ( ((double)Kx * beta) - ((double)Lx * chi) ) + ((double)fi * ( ((double)Lx * epsilon) - ((double)Kx * fi) )) + ((double)Mx * ( ((double)chi * fi) - ((double)beta * epsilon) ));
  	dx2 = 5 * ( ((double)Lx * alfa) - ((double)Kx * chi) ) + ((double)epsilon * ( ((double)Kx * fi) - ((double)Lx * epsilon) )) + ((double)Mx * ( ((double)chi * epsilon) - ((double)alfa * fi) ));
  	dx3 = ((double)Kx * ( ((double)chi * fi) - ((double)beta * epsilon) )) + ((double)Lx * ( ((double)chi * epsilon) - ((double)alfa * fi) )) + ((double)Mx * ( ((double)alfa * beta) - ((double)chi * chi) ));
  	dy1 = 5 * ( ((double)Ky * beta) - ((double)Ly * chi) ) + ((double)fi * ( ((double)Ly * epsilon) - ((double)Ky * fi) )) + ((double)My * ( ((double)chi * fi) - ((double)beta * epsilon) ));
  	dy2 = 5 * ( ((double)Ly * alfa) - ((double)Ky * chi) ) + ((double)epsilon * ( ((double)Ky * fi) - ((double)Ly * epsilon) )) + ((double)My * ( ((double)chi * epsilon) - ((double)alfa * fi) ));
  	dy3 = ((double)Ky * ( ((double)chi * fi) - ((double)beta * epsilon) )) + ((double)Ly * ( ((double)chi * epsilon) - ((double)alfa * fi) )) + ((double)My * ( ((double)alfa * beta) - ((double)chi * chi) ));

  	TOUCH_CLB[0] = dx1 / d;
  	TOUCH_CLB[1] = dx2 / d;
  	TOUCH_CLB[2] = dx3 / d;
  	TOUCH_CLB[3] = dy1 / d;
  	TOUCH_CLB[4] = dy2 / d;
  	TOUCH_CLB[5] = dy3 / d;

  	sprintf(buffer, "A=%6lf B=%6lf C=%6lf",TOUCH_CLB[0],TOUCH_CLB[1],TOUCH_CLB[2]);
  	HDrawText24(100 ,10,buffer,0,LCD_COLOR_WHITE);

  	sprintf(buffer, "D=%6lf E=%6lf F=%6lf",TOUCH_CLB[3],TOUCH_CLB[4],TOUCH_CLB[5]);
  	HDrawText24(100 ,40,buffer,0,LCD_COLOR_WHITE);
}





#if 0

void Calibration(void)
{
	char buffer[60];
	//unsigned int xx,yy;
/*
	TOUCH_CLB[0] = 0.0;
	TOUCH_CLB[1] = 0.0;
	TOUCH_CLB[2] = 0.0;
	TOUCH_CLB[3] = 0.0;
	TOUCH_CLB[4] = 0.0;
	TOUCH_CLB[5] = 0.0;
*/
/*
	//Disp_Full_Color(LCD_COLOR_WHITE);
    BSP_LCD_Clear(LCD_COLOR_WHITE);

	TS_Calibration();
	DrawText24(200,100, "Calibration Done.",0,LCD_COLOR_WHITE);

    Delay(2000);
  */  

//	for(int i=0; i<10; i++)	 DrawLine(0, i * (768/10), 1023, i * (768/10),LCD_COLOR_RED);
//
//	for(int i=0; i<10; i++)	 DrawLine(i * (1024 / 10), 0, i * (1024 / 10), 767,LCD_COLOR_RED);
//
//	while(1)	{Delay(100);	}
    
    DrawLine(0,(768/2)-10,0,(768/2)+10,LCD_COLOR_RED);  
    DrawLine(0,(768/2),15,(768/2),LCD_COLOR_RED);  
    TP_GetMedianAdXY();		//터치좌표를 읽는다
    int xx1 = TSC_Value_X;
    DrawLine(0,(768/2)-10,0,(768/2)+10,LCD_COLOR_BLACK);  
    DrawLine(0,(768/2),15,(768/2),LCD_COLOR_BLACK);  
    sprintf(buffer, "x1=%4d", xx1);
	HDrawText24(250 ,300,buffer,0,LCD_COLOR_WHITE);
    
    Delay(1000);
     
    DrawLine(1023,(768/2)-10,1023,(768/2)+10,LCD_COLOR_RED);  
    DrawLine(1023-15,(768/2),1023,(768/2),LCD_COLOR_RED);  
    TP_GetMedianAdXY();		//터치좌표를 읽는다
    int xx2 = TSC_Value_X;
    DrawLine(1023,(768/2)-10,1023,(768/2)+10,LCD_COLOR_BLACK);  
    DrawLine(1023-15,(768/2),1023,(768/2),LCD_COLOR_BLACK);  
    sprintf(buffer, "x2=%4d", xx2);
	HDrawText24(250 ,330,buffer,0,LCD_COLOR_WHITE);
    
    Delay(1000);
    
    DrawLine(1024/2,0,1024/2,10,LCD_COLOR_RED);  
    DrawLine((1024/2)-10,0,(1024/2)+10,0,LCD_COLOR_RED);  
    TP_GetMedianAdXY();		//터치좌표를 읽는다
    int yy1 = TSC_Value_Y;
    DrawLine(1024/2,0,1024/2,10,LCD_COLOR_BLACK);  
    DrawLine((1024/2)-10,0,(1024/2)+10,0,LCD_COLOR_BLACK);  
    sprintf(buffer, "y1=%4d", yy1);
	HDrawText24(250 ,360,buffer,0,LCD_COLOR_WHITE);
    
    Delay(1000);
     
    DrawLine(1024/2,767-15,1024/2,767,LCD_COLOR_RED);  
    DrawLine((1024/2)-10,767,(1024/2)+10,767,LCD_COLOR_RED);  
    TP_GetMedianAdXY();		//터치좌표를 읽는다
    int yy2 = TSC_Value_Y;
    DrawLine(1024/2,767-15,1024/2,767,LCD_COLOR_RED);  
    DrawLine((1024/2)-10,767,(1024/2)+10,767,LCD_COLOR_RED);  
    sprintf(buffer, "y2=%4d", yy2);
	HDrawText24(250 ,390,buffer,0,LCD_COLOR_WHITE);
    
    
    
    
    
    
    float xx3 = (float)(xx2 - xx1) / 1024;
    float yy3 = (float)(yy2 - yy1) / 768;
    
    sprintf(buffer, "x=%7.3f y=%7.3f  ", xx3, yy3);
	HDrawText24(250 ,450,buffer,0,LCD_COLOR_WHITE);
    
    
    TOUCH_CLB[0] = xx1;
    TOUCH_CLB[1] = yy1;
    TOUCH_CLB[2] = xx3;
    TOUCH_CLB[3] = yy3;
    

    /*
    while(1)
    {
         Delay(100);
        if(TouchPosition())
        {
            sprintf(buffer, "x=%4d; y=%4d  ",TouchX, TouchY);
            DrawText24(250 ,480,buffer,0,LCD_COLOR_WHITE);
        }
    }
   */
   
        
        
    /*
	while(1)
	{
        Delay(100);
        if(GetSw1()) break;
        
		if(GetTouchPoint(&xx, &yy))
		{
			TSC_Value_X=xx;
			TSC_Value_Y=yy;

			Tget_xy();
            
            DrawLine(TouchX-15,TouchY,TouchX+15,TouchY,LCD_COLOR_BLACK);  
            DrawLine(TouchX,TouchY-15,TouchX,TouchY+15,LCD_COLOR_BLACK);  

			//sprintf(buffer, "x=%4d; y=%4d  ", TouchX, TouchY);
			//DrawText24(250 ,300,buffer,0,LCD_COLOR_WHITE);

			//DrawText24(250 ,350,"ABS POSITION",0,LCD_COLOR_WHITE);
			//sprintf(buffer, "x=%4d; y=%4d  ", TSC_Value_X, TSC_Value_Y);
			//DrawText24(250 ,380,buffer,0,LCD_COLOR_WHITE);
            
            //Delay(100);
		}
	}
*/
}



char TouchPosition(void)
{
	unsigned int xx,yy;

    if(GetTouchPoint(&xx, &yy))
    {
        TSC_Value_X=xx;
        TSC_Value_Y=yy;

        Tget_xy();
        Bel();
        return(1);
    }
	return(0);
}


#else if


extern volatile unsigned int TouchIndex;
extern unsigned char TouchBuf[100];
void Calibration(void)
{
	union RWDat{
		short Word;
		char Byte[2];
	}Dat;
	int xy[2][2];
	char cnt = 0;
	char str[20];

	EllipseFill(100, 100, 10, 10, LCD_COLOR_RED);
	EllipseFill(923, 667, 10, 10, LCD_COLOR_RED);

	while(1)
	{
		TimeDisplay();

		if(TouchIndex == 10 && TouchBuf[0] == 0x55 && TouchBuf[1] == 0x54)
		{
			Dat.Byte[0] = TouchBuf[3];
			Dat.Byte[1] = TouchBuf[4];
			xy[cnt][0] = Dat.Word;

			Dat.Byte[0] = TouchBuf[5];
			Dat.Byte[1] = TouchBuf[6];
			xy[cnt][1] = Dat.Word;

			if(cnt == 0)		EllipseFill(100, 100, 10, 10, LCD_COLOR_BLACK);
			else if(cnt == 1)	EllipseFill(923, 667, 10, 10, LCD_COLOR_BLACK);

			Delay(1000);
			TouchIndex = 0;
			cnt++;
		}
		if(cnt == 2)
		{
			int xx3 = (xy[1][0] - xy[0][0]) / 1024;
			int yy3 = (xy[3][1] - xy[2][1]) / 768;

			TOUCH_CLB[0] = (float)(xy[1][0] - xy[0][0]) / 824; //scale
			TOUCH_CLB[1] = (float)(xy[1][1] - xy[0][1]) / 567; //scale

			TOUCH_CLB[2] = 100.0 - (xy[0][0] / TOUCH_CLB[0]);
			TOUCH_CLB[3] = 100.0 - (xy[0][1] / TOUCH_CLB[1]);

			break;
		}
	}
}


char TouchPosition(void)
{
    if(TouchIndex == 10 && TouchBuf[0] == 0x55 && TouchBuf[1] == 0x54)
    {
    	union RWDat{
			short Word;
			char Byte[2];
		}Dat;

//		Dat.Byte[0] = TouchBuf[3];
//		Dat.Byte[1] = TouchBuf[4];
//		TouchX = Dat.Word / TOUCH_CLB[0]; //scale
//
//		Dat.Byte[0] = TouchBuf[5];
//		Dat.Byte[1] = TouchBuf[6];
//		TouchY = Dat.Word / TOUCH_CLB[1]; //scale

		Dat.Byte[0] = TouchBuf[3];
		Dat.Byte[1] = TouchBuf[4];
		TouchX = (short)((float)Dat.Word / (4096.0 / 1024));

		Dat.Byte[0] = TouchBuf[5];
		Dat.Byte[1] = TouchBuf[6];
		TouchY = (short)((float)Dat.Word / (4096.0 / 768));


//		char str[22];
//		sprintf(str, "x=%d y=%d   ", TouchX, TouchY);
//		HDrawText24(250 ,450,str,0,LCD_COLOR_WHITE);

		TouchIndex=0;
		Bel();
		return(1);
    }
    else	return(0);
}

#endif







void Bel(void)
{
    //int i;
    //for(i=0; i<100; i++)        DebugPutByte(0xff);
    BelTimer = 30;
}








