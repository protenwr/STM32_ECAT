//#############################################################################
// Simple Ring Buffer Code
// 
// [ringbuff.h]
// 						by nexp76@naver.com
//#############################################################################

#ifndef RING_BUFFER_INCLUDED
#define RING_BUFFER_INCLUDED 

//#include "system.h"
//typedef unsigned int BOOL;

enum { RINGBUFFER_SIZE = 4096};
//enum { RINGBUFFER_SIZE = 8192};

typedef struct _RINGBUFFER
{
	unsigned char buffer[RINGBUFFER_SIZE];
	unsigned int head, tail;
}RINGBUFFER; 


extern RINGBUFFER m_RxBuffer;
extern RINGBUFFER gUartBuffer;

unsigned int IsRingEmpty(RINGBUFFER *pRb);
unsigned char GetRingBuffer(RINGBUFFER *pRb);
void SetRingBuffer(RINGBUFFER *pRb, unsigned char Data);
void ClrRingBuffer(RINGBUFFER *pRb);
unsigned int GetDataSize(RINGBUFFER *pRb);
void ResetRingBuffer(RINGBUFFER *pRb);


extern int NdtrOld1;
extern int NdtrOld3;

void ComDataBufClear1(void);
short ComDataReady1(void);
//void ComDataWrite1(unsigned char dat);
unsigned char ComDataRead1(void);

void ComDataBufClear3(void);
short ComDataReady3(void);
//void ComDataWrite1(unsigned char dat);
unsigned char ComDataRead3(void);



int WifiCheck(void);
void WifiReset();

void WifiDataWrite(void);
void WifiDataRead(void);

extern void CommRead(void);

#endif
