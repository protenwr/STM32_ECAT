#include "ringbuff.h"
#include "kmain.h"

extern struct RtOpenData RtOD;

unsigned int IsRingEmpty(RINGBUFFER *pRb)
{
	return (pRb->head == pRb->tail);
} 

unsigned int GetDataSize(RINGBUFFER *pRb)
{
	if(pRb->head<pRb->tail)
	{
		return (pRb->head +(RINGBUFFER_SIZE- pRb->tail));
	}
	 
	return (pRb->head - pRb->tail); 
} 

unsigned char GetRingBuffer(RINGBUFFER *pRb)
{
    if(++pRb->tail >= RINGBUFFER_SIZE)
            pRb->tail = 0;
            	
	return pRb->buffer[pRb->tail];
} 


void SetRingBuffer(RINGBUFFER *pRb, unsigned char Data)
{
    if(++pRb->head >= RINGBUFFER_SIZE)
            pRb->head = 0;
            
	pRb->buffer[pRb->head] = Data;
} 

void ClrRingBuffer(RINGBUFFER *pRb)
{
	int i;
	for(i=0;i<RINGBUFFER_SIZE;i++)
	{
		pRb->buffer[pRb->head] = 0;	  	
	}  
}

void ResetRingBuffer(RINGBUFFER *pRb)
{
	pRb->head =0;
	pRb->tail =0;
}




















//int MpuSBufRear=0, MpuSBufFront=0;
//
//void ComDataBufClear(void)
//{
//    MpuSBufFront=MpuSBufRear=0;
//}
//unsigned char ComDataReady(void)
//{
//    return((MpuSBufFront != MpuSBufRear) ? 1 : 0);
//}
//void ComDataWrite(unsigned char dat)
//{
//    unsigned int addrr;
//	char *pmem;
//	addrr = (unsigned int) UART_BUFFER + MpuSBufRear;
//	pmem = (unsigned int*) addrr;
//
//	(*pmem) = dat;
//	MpuSBufRear++;
//}
//unsigned char ComDataInPort(void)
//{
//    MpuSBufFront %= MPUSBUFLEN;
//
//    unsigned int addrr;
//	char *pmem;
//	addrr = (unsigned int) UART_BUFFER + MpuSBufFront;
//	pmem = (unsigned int*) addrr;
//	MpuSBufFront++;
//
//	return(*pmem);
//}






extern uint8_t uart1_rx_dma_buf[DMA_BUF_SIZE];
extern UART_HandleTypeDef huart1;
int NdtrOld1=0;

void ComDataBufClear1(void)
{
	NdtrOld1 = DMA1_Stream0->NDTR;
}
//short ComDataReady1(void)
//{
//    return((NdtrOld1 != DMA1_Stream0->NDTR) ? 1 : 0);
//}
short ComDataReady1(void)
{
    // NDTR은 카운트 다운 방식이므로 (이전 - 현재)를 계산
    // 음수가 나올 경우를 대비해 DMA_BUF_SIZE를 더하고 나머지 연산
    return (short)((NdtrOld1 - DMA1_Stream0->NDTR + DMA_BUF_SIZE) % DMA_BUF_SIZE);
}
void ComDataWrite1(unsigned char dat)
{
//    unsigned int addrr;
//	char *pmem;
//	addrr = (unsigned int) UART_BUFFER + MpuSBufRear;
//	pmem = (unsigned int*) addrr;
//
//	(*pmem) = dat;
//	MpuSBufRear++;

}
unsigned char ComDataRead1(void)
{
//    MpuSBufFront %= MPUSBUFLEN;
//
//    unsigned int addrr;
//	char *pmem;
//	addrr = (unsigned int) UART_BUFFER + MpuSBufFront;
//	pmem = (unsigned int*) addrr;
//	MpuSBufFront++;
//
//	return(*pmem);

	int no = huart1.RxXferSize - NdtrOld1;

	NdtrOld1--;
	if(NdtrOld1 == 0)	NdtrOld1 = DMA_BUF_SIZE;

	return(uart1_rx_dma_buf[no]);
}



extern uint8_t uart3_rx_dma_buf[DMA_BUF_SIZE];
extern UART_HandleTypeDef huart3;
int NdtrOld3=0;

void ComDataBufClear3(void)
{
	NdtrOld3 = DMA1_Stream1->NDTR;
}
short ComDataReady3(void)
{
    //return((NdtrOld3 != DMA1_Stream1->NDTR) ? 1 : 0);

	if(NdtrOld3 > DMA1_Stream1->NDTR)
		return(NdtrOld3 - DMA1_Stream1->NDTR);
	else if(NdtrOld3 < DMA1_Stream1->NDTR)
		return(NdtrOld3 + (DMA_BUF_SIZE - DMA1_Stream1->NDTR));   //
	else
		return(0);
}
void ComDataWrite3(unsigned char dat)
{
//    unsigned int addrr;
//	char *pmem;
//	addrr = (unsigned int) UART_BUFFER + MpuSBufRear;
//	pmem = (unsigned int*) addrr;
//
//	(*pmem) = dat;
//	MpuSBufRear++;

}
unsigned char ComDataRead3(void)
{
//    MpuSBufFront %= MPUSBUFLEN;
//
//    unsigned int addrr;
//	char *pmem;
//	addrr = (unsigned int) UART_BUFFER + MpuSBufFront;
//	pmem = (unsigned int*) addrr;
//	MpuSBufFront++;
//
//	return(*pmem);

	int no = huart3.RxXferSize - NdtrOld3;

	NdtrOld3--;
	if(NdtrOld3 == 0)	NdtrOld3 = DMA_BUF_SIZE;

	return(uart3_rx_dma_buf[no]);
}

int WifiCheck(void)
{
	WifiDataRead();
	char id_error = 0;
	char password_error = 0;

	if(strlen(wifi_ssid) == 0)	id_error = 1;
	for(int i=0; i < strlen(wifi_ssid); i++)
	{
		if(!((wifi_ssid[i] >= '0' && wifi_ssid[i]  <= '9') || (wifi_ssid[i]  >= 'A' && wifi_ssid[i]  <= 'Z') || wifi_ssid[i]  == '-'))
			id_error = 1;
	}

	if(id_error)
	{
		if (Language == 0)
			Message("wifi ssid error", "", "", "", "", "EXIT");
		else
			Message("와이파이 id 에러", "", "", "", "", "EXIT");

		return(0);
	}

	//sprintf(str, "strlen(wifi_ssid) %d  %s", strlen(wifi_ssid), wifi_ssid);
	//HDrawText16(500,90,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);

	if(strlen(wifi_password) == 0)	password_error = 1;
	for(int i=0; i < strlen(wifi_password); i++)
	{
		if(!((wifi_password[i] >= '0' && wifi_password[i]  <= '9') || (wifi_password[i]  >= 'A' && wifi_password[i]  <= 'Z') || wifi_password[i]  == '-'))
			password_error = 1;
	}

	if(password_error)
	{
		if (Language == 0)
			Message("wifi password error", "", "", "", "", "EXIT");
		else
			Message("와이파이 password 에러", "", "", "", "", "EXIT");

		return(0);
	}
	return(1);
}

void WifiReset()
{
	/*
	//sprintf(str, "strlen(wifi_password) %d  %s", strlen(wifi_password), wifi_password);
	//HDrawText16(500,110,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);


//	char wifi_ssid[64] = "";      // AP의 SSID
//	char wifi_password[64] = ""; // AP의 비밀번호
//
//	char ap_ssid[] = "THERIO-AP";      // AP의 SSID
//	char ap_password[] = "123456789"; // AP의 비밀번호
//
//	char st_ssid[] = "nice_ring";   // 접속할 AP의 SSID
//	char st_password[] = "nice9925";// 접속할 AP의 비밀번호
//
//
//	//AP mode conntction
//	strcpy(wifi_ssid, ap_ssid);
//	strcpy(wifi_password, ap_password);

//	sprintf(str, "strlen(wifi_ssid) %d  %s", strlen(wifi_ssid), wifi_ssid);
//	HDrawText16(500,90,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);
//
//	sprintf(str, "strlen(wifi_password) %d  %s", strlen(wifi_password), wifi_password);
//	HDrawText16(500,110,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);
*/

	if(WifiCheck())
	{
		//ESP32리셋
		WIFI_Reset();
	//			sprintf(str_buf, "$$reset\n", 0);
	//			HAL_UART_Transmit( &huart3, str_buf, strlen(str_buf), 100);
		HAL_Delay(1500);

		sprintf(str, "$$ledoff\n", 0);
		HAL_UART_Transmit( &huart3, str, strlen(str), 100);
		HAL_Delay(100);

		//SSID 설정
		sprintf(str, "$$setssid %s\n", wifi_ssid);
		HAL_UART_Transmit( &huart3, str, strlen(str), 100);
		HAL_Delay(100);

		//PASS 설정
		sprintf(str, "$$setpass %s\n", wifi_password);
		HAL_UART_Transmit( &huart3, str, strlen(str), 100);
		HAL_Delay(100);

		HAL_Delay(300);
		sprintf(str, "$$ledon\n", 0);
		HAL_UART_Transmit( &huart3, str, strlen(str), 100);


		//AP 모드 시작
		HAL_Delay(300);
		sprintf(str, "$$runap\n", 0);
		HAL_UART_Transmit( &huart3, str, strlen(str), 100);
	}
}





void WifiDataWrite(void)
{
	char WifiData[64] = {0,};
	memset(WifiData, 0, sizeof(WifiData));

	sprintf(str, "%s", wifi_ssid);
	memcpy(WifiData, str, strlen(str));  // AP의 SSID

	sprintf(str, "%s", wifi_password);
	memcpy(&WifiData[32], str, strlen(str)); // AP의 비밀번호


//	HDrawText16(500,400,str,LCD_COLOR_BLACK,LCD_COLOR_WHITE);
//
//	for(int i=0; i<9; i++)
//	{
//		sprintf(str, "%c", WifiData[32+i]);
//		HDrawText16(100 + (i*8),420,str,LCD_COLOR_BLACK,LCD_COLOR_WHITE);
//	}

	unsigned char *SourcePtr;
	SourcePtr = &WifiData;

	S25_erase_64k((65536 * WIFI_DATA), S25_PARAMETER); //64kb를 지운다
	S25_write((65536 * WIFI_DATA), SourcePtr, 64, S25_PARAMETER);    //시리얼플래쉬에서 저장
}
void WifiDataRead(void)
{
	char WifiData[64] = {0,};

	unsigned char *SourcePtr;
	SourcePtr = &WifiData;

	S25_read((65536 * WIFI_DATA), SourcePtr, 64, S25_PARAMETER);    //시리얼플래쉬에서 읽기

	memcpy(wifi_ssid, &WifiData, 32);  // AP의 SSID
	memcpy(wifi_password, &WifiData[32], 32); // AP의 비밀번호

	//sprintf(str, "%s  %s  %d  %d", wifi_ssid, wifi_password, strlen(wifi_ssid), strlen(wifi_password));
	//HDrawText16(500,600,str,LCD_COLOR_BLACK,LCD_COLOR_WHITE);
}

int rrr=0;
#define FILE_TRANS_SIZE				1460 //	1460 500
void CommRead(void)
{
	//정지상태일때만 데이타를 받는다
	if(AutoState[GROUP_A] != STOP_STATE || AutoState[GROUP_B] != STOP_STATE) return;

	//			ComDataBufClear1();
	//			ComDataBufClear3();

	//sprintf(str, "rrr %d  ", rrr++);
	//		HDrawText16(700, 280,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);


	char sel = 0;
	unsigned char dat = 0;

	short xx = ComDataReady3();
	if(sel)
	{
		sprintf(str, "xx %d  ", xx);
		HDrawText16(700, 300,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);
	}

	if(xx) //데이타가 있을때
	{
		int TimeOut = 0;
		int ComReadByteCnt = 0;
		int ComByteAddDataSize = 0;
		int ByteCnt = 0;
		int ByteDataAdd = 0;
		char ComCommand[31] = {0,};

		union RWDat {
			int DWord;
			char Byte[4];
		}ComDat;

		dat = ComDataRead3();
		//정지상태일때만 데이타를 받는다
		//if(AutoState[GROUP_A] == STOP_STATE && AutoState[GROUP_B] == STOP_STATE)
		//{
			if(dat == '#')
			{
				union RWDat
				{
					int DWord;
					char Byte[4];
				}ComDat;
				//명령을 받는다
				char CommandCnt = 0;
				ComCommand[CommandCnt++] = dat;
				TimeOut = 0;
				while(CommandCnt < 25)
				{
					if(ComDataReady3())
					{
						ComCommand[CommandCnt++] = ComDataRead3();
						TimeOut = 0;
					}
					if(TimeOut++ > 100000000)
					{
						break;
					}
				}
				ComCommand[CommandCnt++] = 0;

				if(TimeOut >= 1000000000)
				{
					Message("timeout error", "", "", "", "", "EXIT");
					return;
				}

				if(!strcmp(ComCommand,"##### ParameterRead #####"))
				{
					ComDat.DWord = sizeof(ParameterOD); //
					ComByteAddDataSize = ComDat.DWord;

					//sprintf(str, "ComByteAddDataSize  %d  ", ComByteAddDataSize); //3680
					//HDrawText16(300 , 50,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);

					sprintf(str, "##### ParameterRead #####");
					str[25] = ComDat.Byte[0];
					str[26] = ComDat.Byte[1];
					str[27] = ComDat.Byte[2];
					str[28] = ComDat.Byte[3];
					HAL_UART_Transmit( &huart3, str, 29, 100000);

					//sprintf(str, "strlen(str) %d  %d %x  %x  %x  %x" , strlen(str), sizeof(ParameterOD), ComDat.Byte[0], ComDat.Byte[1], ComDat.Byte[2], ComDat.Byte[3]);
					//HDrawText16(500,50,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);

					ByteCnt = 0;
					ByteDataAdd = 0;
//					unsigned int addrr;
//					char *pmem;
//					addrr = &ParameterOD;
//					pmem =  addrr;
					char* pmem = (char*)&ParameterOD;

					//데이타전송
					char SendDat[FILE_TRANS_SIZE];
					for (int i = 0; i < ComByteAddDataSize / FILE_TRANS_SIZE; i++)
					{
						for (int k = 0; k < FILE_TRANS_SIZE; k++)
						{
							SendDat[k] = (*pmem++);
							ByteDataAdd += SendDat[k];
							ByteCnt++;
						}
						HAL_UART_Transmit( &huart3, SendDat, FILE_TRANS_SIZE, 100000);
					}
					//나머지 데이타전송
					for (int k = 0; k < (ComByteAddDataSize % FILE_TRANS_SIZE); k++)
					{
						SendDat[k] = (*pmem++);
						ByteDataAdd += SendDat[k];
						ByteCnt++;
					}
					HAL_UART_Transmit( &huart3, SendDat, (ComByteAddDataSize % FILE_TRANS_SIZE), 100000);

					//sprintf(str, "ByteCnt  %d  ByteDataAdd %d  ", ByteCnt, ByteDataAdd);
					//HDrawText16(500,70,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);

					//바이트의 데이타를 합산한것을 전송
					ComDat.DWord = ByteDataAdd;
					//sprintf(str, "ByteDataAdd  %d  ", ByteDataAdd);
					//HDrawText16(300 , 70,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR); //282820
					memcpy(&SendDat, ComDat.Byte, 4);
					HAL_UART_Transmit( &huart3, SendDat, 4, 100000);
				}
				else if(!strcmp(ComCommand,"##### ParameterWrite ####"))
				{
					if(TimeOut < 1000000000)
					{
						if(sel)
						{	//받은명령을 화면에표시
							for(int i=0; i< 25; i++)
							{
								sprintf(str, "%c  ", ComCommand[i]);
								HDrawText16(500 + (i*8), 50,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);
							}
						}
						//데이타의 바이트수를 받는다
						ByteCnt = 0;
						TimeOut = 0;
						while(ByteCnt < 4)
						{
							if(ComDataReady3())
							{
								ComDat.Byte[ByteCnt++] = ComDataRead3();
								TimeOut = 0;
							}
							if(TimeOut++ > 1000000000)		break;
						}
						ComReadByteCnt = ComDat.DWord;

						if(sel)
						{
							sprintf(str, "ComReadByteCnt  %d  ", ComReadByteCnt);
							HDrawText16(500,70,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);
						}
					}

					if(TimeOut < 1000000000)
					{
						uint8_t* msg_ptr = (uint8_t*)MESSAGE_BUFFER1;

						ByteCnt = 0;
						ByteDataAdd = 0;
						TimeOut = 0;
						while(ByteCnt < ComReadByteCnt)
						{
							if(ComDataReady3())
							{
								char read = ComDataRead3();
								(*msg_ptr++) = read;
								ByteDataAdd += read;

								ByteCnt++;
								TimeOut = 0;
							}

							if(TimeOut++ > 1000000000)		break;
						}

						if(TimeOut >= 1000000000)
						{
							Message("timeout error 1", "", "", "", "", "EXIT");
							return;
						}

						//바이트의 데이타를 합산한것을 읽는다
						ByteCnt = 0;
						TimeOut = 0;
						while(ByteCnt < 4)
						{
							if(ComDataReady3())
							{
								ComDat.Byte[ByteCnt++] = ComDataRead3();
								TimeOut = 0;
							}
							if(TimeOut++ > 1000000000)		break;
						}
						if(TimeOut >= 1000000000)
						{
							Message("timeout error 2", "", "", "", "", "EXIT");
							return;
						}
						ComByteAddDataSize = ComDat.DWord;
						if(sel)
						{
							sprintf(str, "ComDat.DWord  %d %d  %d  ", ComDat.DWord, ByteDataAdd, sizeof(ParameterOD));
							HDrawText16(500,90,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);
						}

						//받은 데이타크기와 합산한 데이타 크기가 같을때  현재의 작업파일에 저장
						if(ComByteAddDataSize == ByteDataAdd)
						{
							PositionCompState = 0;

							//char* pmem = (char*)&ParameterOD_Back;
							//memcpy(&ParameterOD, &ParameterOD_Back, sizeof(RtOD));

							memcpy(&ParameterOD, (void*)MESSAGE_BUFFER1, ComReadByteCnt);

							Message("파라메타가 변경 되었습니다", "", "", "", "", "EXIT");
						}
						else Message("데이타를 합산한 수가 다름니다", "다시업로드 하세요", "", "", "", "EXIT");
					}
					else
					{
						if(sel) HDrawText16(400,150,"timeout error",LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);
						Message("timeout error 3", "", "", "", "", "EXIT");
					}
				}







				if(!strcmp(ComCommand,"##### ProgramRead #######"))
				{
					ComDat.DWord = sizeof(RtOD); //58736;
					ComByteAddDataSize = ComDat.DWord;

					sprintf(str, "##### ProgramRead #######");
					str[25] = ComDat.Byte[0];
					str[26] = ComDat.Byte[1];
					str[27] = ComDat.Byte[2];
					str[28] = ComDat.Byte[3];
					HAL_UART_Transmit( &huart3, str, 29, 100000);   //43671  //58740

					//sprintf(str, "strlen(str) %d  %d %x  %x  %x  %x" , strlen(str), sizeof(RtOD), ComDat.Byte[0], ComDat.Byte[1], ComDat.Byte[2], ComDat.Byte[3]);
					//HDrawText16(500,50,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);

					ByteCnt = 0;
					ByteDataAdd = 0;
					char* pmem = (char*)&RtOD;

					//데이타전송
					char SendDat[FILE_TRANS_SIZE];
					for (int i = 0; i < ComByteAddDataSize / FILE_TRANS_SIZE; i++)
					{
						for (int k = 0; k < FILE_TRANS_SIZE; k++)
						{
							SendDat[k] = (*pmem++);
							ByteDataAdd += SendDat[k];
							ByteCnt++;
						}
						HAL_UART_Transmit( &huart3, SendDat, FILE_TRANS_SIZE, 100000);
					}
					//나머지 데이타전송
					for (int k = 0; k < (ComByteAddDataSize % FILE_TRANS_SIZE); k++)
					{
						SendDat[k] = (*pmem++);
						ByteDataAdd += SendDat[k];
						ByteCnt++;
					}
					HAL_UART_Transmit( &huart3, SendDat, (ComByteAddDataSize % FILE_TRANS_SIZE), 100000);

					//sprintf(str, "ByteCnt  %d  ByteDataAdd %d  ", ByteCnt, ByteDataAdd);
					//HDrawText16(500,70,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);

					//바이트의 데이타를 합산한것을 전송
					ComDat.DWord = ByteDataAdd;
					//sprintf(str, "ByteDataAdd  %d  ", ByteDataAdd);
					//HDrawText16(300 , 70,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR); //282820
					memcpy(&SendDat, ComDat.Byte, 4);
					HAL_UART_Transmit( &huart3, SendDat, 4, 100000);
				}
				else if(!strcmp(ComCommand,"##### ProgramWrite ######"))
				{
					//HDrawText24(100,70,"ProgramWrite",LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);

					if(TimeOut < 1000000000)
					{
						if(sel)
						{	//받은명령을 화면에표시
							for(int i=0; i< 25; i++)
							{
								sprintf(str, "%c  ", ComCommand[i]);
								HDrawText16(500 + (i*8), 50,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);
							}
						}
						//데이타의 바이트수를 받는다
						ByteCnt = 0;
						TimeOut = 0;
						while(ByteCnt < 4)
						{
							if(ComDataReady3())
							{
								ComDat.Byte[ByteCnt++] = ComDataRead3();
								TimeOut = 0;
							}
							if(TimeOut++ > 1000000000)		break;
						}
						ComReadByteCnt = ComDat.DWord;

						if(sel)
						{
							sprintf(str, "ComReadByteCnt  %d  ", ComReadByteCnt);
							HDrawText16(500,70,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);
						}
					}


/*
					if(TimeOut < 1000000000)
					{
						//struct RtOpenData RtOD_Back;
						char* pmem = (char*)&RtOD;

						ByteCnt = 0;
						ByteDataAdd = 0;
						TimeOut = 0;
						while(ByteCnt < ComReadByteCnt)
						{
							if(ComDataReady3())
							{
								char read = ComDataRead3();
								(*pmem++) = read;
								ByteDataAdd += read;

								ByteCnt++;
								TimeOut = 0;
							}

							if(TimeOut++ > 1000000000)		break;
						}

						if(TimeOut >= 1000000000)
						{
							Message("timeout error 1", "", "", "", "", "EXIT");
							return;
						}

						//바이트의 데이타를 합산한것을 읽는다
						ByteCnt = 0;
						TimeOut = 0;
						while(ByteCnt < 4)
						{
							if(ComDataReady3())
							{
								ComDat.Byte[ByteCnt++] = ComDataRead3();
								TimeOut = 0;
							}
							if(TimeOut++ > 1000000000)		break;
						}
						if(TimeOut >= 1000000000)
						{
							Message("timeout error 2", "", "", "", "", "EXIT");
							return;
						}
						ComByteAddDataSize = ComDat.DWord;
						if(sel)
						{
							sprintf(str, "ComDat.DWord  %d  ", ComDat.DWord);
							HDrawText16(500,90,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);
						}

						//sprintf(str, "ComDat.DWord  %d  ByteDataAdd %d ", ComDat.DWord, ByteDataAdd);
						//HDrawText16(500,50,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);

						//받은 데이타크기와 합산한 데이타 크기가 같을때  현재의 작업파일에 저장
						if(ComByteAddDataSize == ByteDataAdd)
						{
							PositionCompState = 0;

							memcpy(FileName, RtOD.Head, FILE_NAME_LEN);
							FileNameDisp();
							FrbDataDisp(ProgramRobotSelect, 1);
							InsideDataDisp(ProgramRobotSelect, 1);
							Message("프로그랭이 변경 되었습니다", "", "", "", "", "EXIT");
						}
						else Message("데이타를 합산한 수가 다름니다", "다시업로드 하세요", "", "", "", "EXIT");


					}
					else
					{
						if(sel) HDrawText16(400,150,"timeout error",LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);
						Message("timeout error 3", "", "", "", "", "EXIT");
					}*/


					if(TimeOut < 1000000000)
					{
						uint8_t *msg_ptr = (uint8_t *)MESSAGE_BUFFER1;

						ByteCnt = 0;
						ByteDataAdd = 0;
						TimeOut = 0;
						while(ByteCnt < ComReadByteCnt)
						{
							if(ComDataReady3())
							{
								char read = ComDataRead3();
								(*msg_ptr++) = read;
								ByteDataAdd += read;

								ByteCnt++;
								TimeOut = 0;
							}

							if(TimeOut++ > 1000000000)		break;
						}

						if(TimeOut >= 1000000000)
						{
							Message("timeout error 1", "", "", "", "", "EXIT");
							return;
						}

						//바이트의 데이타를 합산한것을 읽는다
						ByteCnt = 0;
						TimeOut = 0;
						while(ByteCnt < 4)
						{
							if(ComDataReady3())
							{
								ComDat.Byte[ByteCnt++] = ComDataRead3();
								TimeOut = 0;
							}
							if(TimeOut++ > 1000000000)		break;
						}
						if(TimeOut >= 1000000000)
						{
							Message("timeout error 2", "", "", "", "", "EXIT");
							return;
						}
						ComByteAddDataSize = ComDat.DWord;
						if(sel)
						{
							sprintf(str, "ComDat.DWord  %d  %d  ", ComDat.DWord, sizeof(RtOD));
							HDrawText16(500,90,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);
						}

						//받은 데이타크기와 합산한 데이타 크기가 같을때  현재의 작업파일에 저장
						if(ComByteAddDataSize == ByteDataAdd)
						{
							PositionCompState = 0;

							//memcpy(&RtOD, (void*)MESSAGE_BUFFER1, sizeof(struct RtOpenData));
							memcpy(&RtOD, (void*)MESSAGE_BUFFER1, ComReadByteCnt);


							FileNameDisp();
							FrbDataDisp(ProgramRobotSelect, 1);
							InsideDataDisp(ProgramRobotSelect, 1);
							Message("프로그랭이 변경 되었습니다", "", "", "", "", "EXIT");
						}
						else Message("데이타를 합산한 수가 다름니다", "다시업로드 하세요", "", "", "", "EXIT");
					}
					else
					{
						if(sel) HDrawText16(400,150,"timeout error",LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);
						Message("timeout error 3", "", "", "", "", "EXIT");
					}
				}

				if(!strcmp(ComCommand,"##### MeasurementRead ###"))
				{
					ComDat.DWord = sizeof(MeasurementDat); //58736;
					ComByteAddDataSize = ComDat.DWord;

					sprintf(str, "##### MeasurementRead ###");
					str[25] = ComDat.Byte[0];
					str[26] = ComDat.Byte[1];
					str[27] = ComDat.Byte[2];
					str[28] = ComDat.Byte[3];
					HAL_UART_Transmit( &huart3, str, 29, 100000);   //43671  //58740

					//sprintf(str, "strlen(str) %d  %d %x  %x  %x  %x" , strlen(str), sizeof(ParameterOD), ComDat.Byte[0], ComDat.Byte[1], ComDat.Byte[2], ComDat.Byte[3]);
					//HDrawText16(500,50,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);

					ByteCnt = 0;
					ByteDataAdd = 0;
					char* pmem = (char*)&MeasurementDat;

					//데이타전송
					char SendDat[FILE_TRANS_SIZE];
					for (int i = 0; i < ComByteAddDataSize / FILE_TRANS_SIZE; i++)
					{
						for (int k = 0; k < FILE_TRANS_SIZE; k++)
						{
							SendDat[k] = (*pmem++);
							ByteDataAdd += SendDat[k];
							ByteCnt++;
						}
						HAL_UART_Transmit( &huart3, SendDat, FILE_TRANS_SIZE, 100000);
					}
					//나머지 데이타전송
					for (int k = 0; k < (ComByteAddDataSize % FILE_TRANS_SIZE); k++)
					{
						SendDat[k] = (*pmem++);
						ByteDataAdd += SendDat[k];
						ByteCnt++;
					}
					HAL_UART_Transmit( &huart3, SendDat, (ComByteAddDataSize % FILE_TRANS_SIZE), 100000);

					//바이트의 데이타를 합산한것을 전송
					ComDat.DWord = ByteDataAdd;
					//sprintf(str, "ByteDataAdd  %d  ", ByteDataAdd);
					//HDrawText16(300 , 70,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR); //282820
					memcpy(&SendDat, ComDat.Byte, 4);
					HAL_UART_Transmit( &huart3, SendDat, 4, 100000);
				}

				else if(!strcmp(ComCommand,"##### MeasurementWrite ##"))
				{
					if(TimeOut < 1000000000)
					{
						if(sel)
						{	//받은명령을 화면에표시
							for(int i=0; i< 25; i++)
							{
								sprintf(str, "%c  ", ComCommand[i]);
								HDrawText16(500 + (i*8), 50,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);
							}
						}
						//데이타의 바이트수를 받는다
						ByteCnt = 0;
						TimeOut = 0;
						while(ByteCnt < 4)
						{
							if(ComDataReady3())
							{
								ComDat.Byte[ByteCnt++] = ComDataRead3();
								TimeOut = 0;
							}
							if(TimeOut++ > 1000000000)		break;
						}
						ComReadByteCnt = ComDat.DWord;

						if(sel)
						{
							sprintf(str, "ComReadByteCnt  %d  ", ComReadByteCnt);
							HDrawText16(500,70,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);
						}
					}

					if(TimeOut < 1000000000)
					{
						struct MeasurementData MeasurementDatBack[2];

						char* pmem = (char*)&MeasurementDatBack;

						ByteCnt = 0;
						ByteDataAdd = 0;
						TimeOut = 0;
						while(ByteCnt < ComReadByteCnt)
						{
							if(ComDataReady3())
							{
								char read = ComDataRead3();
								(*pmem++) = read;
								ByteDataAdd += read;

								ByteCnt++;
								TimeOut = 0;
							}

							if(TimeOut++ > 1000000000)		break;
						}

						if(TimeOut >= 1000000000)
						{
							Message("timeout error 1", "", "", "", "", "EXIT");
							return;
						}

						//바이트의 데이타를 합산한것을 읽는다
						ByteCnt = 0;
						TimeOut = 0;
						while(ByteCnt < 4)
						{
							if(ComDataReady3())
							{
								ComDat.Byte[ByteCnt++] = ComDataRead3();
								TimeOut = 0;
							}
							if(TimeOut++ > 1000000000)		break;
						}
						if(TimeOut >= 1000000000)
						{
							Message("timeout error 2", "", "", "", "", "EXIT");
							return;
						}
						ComByteAddDataSize = ComDat.DWord;
						if(sel)
						{
							sprintf(str, "ComDat.DWord  %d  ", ComDat.DWord);
							HDrawText16(500,90,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);
						}

						//받은 데이타크기와 합산한 데이타 크기가 같을때  현재의 작업파일에 저장
						if(ComByteAddDataSize == ByteDataAdd)
						{
							PositionCompState = 0;
							memcpy(&MeasurementDat, &MeasurementDatBack, sizeof(MeasurementDat));

							Message("측정값이 변경 되었습니다", "", "", "", "", "EXIT");
						}
						else Message("데이타를 합산한 수가 다름니다", "다시업로드 하세요", "", "", "", "EXIT");
					}
					else
					{
						if(sel) HDrawText16(400,150,"timeout error",LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);
						Message("timeout error 3", "", "", "", "", "EXIT");
					}
				}

			}
		//}
	}

	if(sel)
	{
		sprintf(str, "  %d   %d  %c  ", DMA1_Stream0->NDTR, DMA1_Stream1->NDTR, dat); // 10926 - 5625
		HDrawText16(500,260,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);

		//sprintf(str, "  %d   %d    ", NdtrOld1, NdtrOld3); // 10926 - 5625
		//HDrawText16(500,280,str,LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);
	}

}

