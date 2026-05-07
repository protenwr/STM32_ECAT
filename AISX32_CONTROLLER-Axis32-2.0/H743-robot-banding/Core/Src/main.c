//버젼변경
//

//
//1. 랜케이블을 분리한다
//2. 전원을 넣는다
//3. 파라메타에 들어가서 파라메타를 초가화후 저장한다
//4. 전원을 차단한다
//5. 랜케이블을 연결
//6. 전원을 넣는다
//7. 파라메타 -> 서보파라메타 -> 원점설정에 들어가서 원점을 설정한다

/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2023 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

//#include "lwip.h"
#include "usb_host.h"

#include "kmain.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
// Removed ec_sample.h include to prevent dependency error when files are deleted
//#include "ec_sample.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

ADC_HandleTypeDef hadc1;
ADC_HandleTypeDef hadc3;

DMA2D_HandleTypeDef hdma2d;

I2C_HandleTypeDef hi2c1;

LTDC_HandleTypeDef hltdc;

RTC_HandleTypeDef hrtc;

SPI_HandleTypeDef hspi5;
SPI_HandleTypeDef hspi6;

TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;
TIM_HandleTypeDef htim6;
TIM_HandleTypeDef htim7;
TIM_HandleTypeDef htim13;
TIM_HandleTypeDef htim14;

UART_HandleTypeDef huart1;
UART_HandleTypeDef huart2;
UART_HandleTypeDef huart3;

SRAM_HandleTypeDef hsram1;
SRAM_HandleTypeDef hsram2;
SRAM_HandleTypeDef hsram3;
SDRAM_HandleTypeDef hsdram1;
SDRAM_HandleTypeDef hsdram2;

/* NOTE: heth is defined here (not in ethernetif.c which was removed).
   SOEM nicdrv.c uses 'extern ETH_HandleTypeDef heth' to drive EtherCAT.
   DO NOT remove this definition. */
extern ETH_HandleTypeDef heth; // ethernetif.c에 정의됨

#if defined ( __GNUC__ ) /* GNU Compiler */
extern ETH_DMADescTypeDef DMARxDscrTab[ETH_RX_DESC_CNT]; // ethernetif.c에 정의됨
extern ETH_DMADescTypeDef DMATxDscrTab[ETH_TX_DESC_CNT]; // ethernetif.c에 정의됨
#endif

void MX_ETH_Init(void)
{
  uint8_t MACAddr[6] ;
  heth.Instance = ETH;
  MACAddr[0] = 0x00;
  MACAddr[1] = 0x08;
  MACAddr[2] = 0xdc;
  MACAddr[3] = 0x00;
  MACAddr[4] = 0x00;
  MACAddr[5] = 0x01;
  heth.Init.MACAddr = &MACAddr[0];
  heth.Init.MediaInterface = HAL_ETH_RMII_MODE;
  heth.Init.TxDesc = DMATxDscrTab;
  heth.Init.RxDesc = DMARxDscrTab;
  heth.Init.RxBuffLen = 1524;

  if (HAL_ETH_Init(&heth) != HAL_OK)
  {
    Error_Handler();
  }
}

void HAL_ETH_MspInit(ETH_HandleTypeDef* ethHandle)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(ethHandle->Instance==ETH)
  {
    /* Enable Peripheral clock */
    __HAL_RCC_ETH1MAC_CLK_ENABLE();
    __HAL_RCC_ETH1TX_CLK_ENABLE();
    __HAL_RCC_ETH1RX_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    
    /**ETH GPIO Configuration
    PA1     ------> ETH_REF_CLK
    PA2     ------> ETH_MDIO
    PA7     ------> ETH_CRS_DV
    PB11     ------> ETH_TX_EN
    PB12     ------> ETH_TXD0
    PB13     ------> ETH_TXD1
    PC1     ------> ETH_MDC
    PC4     ------> ETH_RXD0
    PC5     ------> ETH_RXD1
    */
    GPIO_InitStruct.Pin = GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_7;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF11_ETH;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_11|GPIO_PIN_12|GPIO_PIN_13;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF11_ETH;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_1|GPIO_PIN_4|GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF11_ETH;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
    
    /* Auto-negotiation PHY startup (LAN8742 basic sequence via MDIO) */
    HAL_ETH_WritePHYRegister(&heth, 0, 0, 0x8000); /* Soft reset PHY */
    HAL_Delay(50);
    HAL_ETH_WritePHYRegister(&heth, 0, 0, 0x1200); /* Enable Auto-negotiation */
  }
}


/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void PeriphCommonClock_Config(void);
static void MPU_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC3_Init(void);
static void MX_DMA2D_Init(void);
static void MX_I2C1_Init(void);
static void MX_LTDC_Init(void);
static void MX_SPI5_Init(void);
static void MX_SPI6_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_USART3_UART_Init(void);
static void MX_ADC1_Init(void);
static void MX_RTC_Init(void);
static void MX_TIM2_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM6_Init(void);
static void MX_TIM7_Init(void);
static void MX_TIM13_Init(void);
static void MX_TIM14_Init(void);
void MX_USB_HOST_Process(void);
/* USER CODE BEGIN PFP */
/* __weak stubs to prevent link errors if Ether folder files are deleted */
__weak void ec_sample_init(void) {}
__weak void ec_sample_timer_isr(void) {}
__weak void ec_sample_status_check(void) {}
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

#include "drv_w5300.h"

//Switch Driver
/*
 #define SW1_PORT         GPIOA
 #define SW1_BIT            GPIO_PIN_8
 #define GetSw1()            !HAL_GPIO_ReadPin(SW1_PORT, SW1_BIT)
 */

#define hUART           huart1  //huart1  //prinf출력을 uart1
//#define hUART           huart2  //huart1  //prinf출력을 uart1에서 uart2로 변경

//extern struct netif gnetif; /* Removed: LwIP not used. EtherCAT (SOEM) owns the Ethernet MAC exclusively. */
/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
int _write(int32_t file, uint8_t *ptr, int32_t len) {
	/* Implement your write code here, this is used by puts and printf for example */
	for (int16_t i = 0; i < len; ++i) {
		if (*ptr == '\n') {
			uint8_t cr = '\r';
			HAL_UART_Transmit(&hUART, &cr, 1, 1000);
		}
		HAL_UART_Transmit(&hUART, ptr++, 1, 1000);
	}
	return len;
}

/* Removed: LwIP IP printing helpers - LwIP stack deleted, EtherCAT uses Raw Ethernet exclusively.
print_ip(char *msg, ip_addr_t *ip) { ... }
print_ip_settings(ip_addr_t *ip, ip_addr_t *mask, ip_addr_t *gw) { ... }
*/

#define _USE_TOUCH_                             1
#define _USE_TFTLCD_                            1
#define _USE_SDCARD_                            0
#define _USE_ETHERNET_                          0
#define _USE_ENCODER_                           1
#define _USE_RTC_                               1
#define _USE_SFLASH_                            1
#define _USE_USB_H_                             1
#define _USE_ADC_                               1
#define _USE_W5300_                             1
#define _USE_DIO_	                            1
#define _FILE_READ_WRITE_TEST                   0
#define _SERVO_TEST				                0

#define _USE_UART_	                            1

#define _USE_LASER_SENSOR	1

#include "config.h"
#include "adc.h"

#if _USE_TFTLCD_
#include "drv_lcd.h"
#endif

volatile uint32_t gTimeTick = 0;
volatile uint32_t gTimeTick1 = 0;
volatile uint32_t gTimeTick_tuoch = 0;
volatile uint32_t gTimeTick_tuoch_scan = 0;
volatile uint32_t gTimeTick_led = 0;
volatile uint32_t gTimeTick_adc = 0;
volatile uint32_t gTimeTick_rtc = 0;
volatile uint32_t gTimeTick_ethercat = 0;
volatile uint32_t gTimeTick_LaserSensor = 0;



int dc_interpolation_start = 0;
int error_val = 0;
int SetDCtime = 0;
int ref_time_cal = 0;

char EthercatStart = 0;
int EtherCatTime1;
int EtherCatTime2;

volatile uint32_t gTimeTick_wifi = 0;

#if _USE_UART_

#include "ringbuff.h"
RINGBUFFER gUartBuffer1;
RINGBUFFER gUartBuffer3;

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart);

#define UART_INT_START1() HAL_UART_Receive_IT( &huart1, gUartBuf1, 1);
#define UART_INT_START2() HAL_UART_Receive_IT( &huart2, gUartBuf2, 1);
#define UART_INT_START3() HAL_UART_Receive_IT( &huart3, gUartBuf3, 1);

volatile unsigned int gindex1 = 0, gindex2 = 0, gindex3 = 0, TouchIndex = 0;
unsigned char gUartBuf1[1];
unsigned char gUartBuf2[1];
unsigned char gUartBuf3[1];
unsigned char rxbuf1[100];
unsigned char rxbuf2[100];
unsigned char rxbuf3[100];
unsigned char TouchBuf[100];

#if _USE_UART_DMA
//#define DMA_BUF_SIZE 4096
uint8_t uart1_rx_dma_buf[DMA_BUF_SIZE];

DMA_HandleTypeDef hdma_usart1_rx;

#define get_uart1_dma_total_size()  DMA1_Stream0->NDTR
#define get_uart1_dma_data_length() huart1.RxXferSize

//int GrapCnt=0;

void uart1_rx_dma_handler() {
	static uint32_t old_pos = 0;
	uint32_t pos;

	uint8_t rx_buf[DMA_BUF_SIZE];
	uint32_t rx_size;

	uint8_t ch;
	int i;

	rx_size = 0;
	//dma 버퍼 사이즈				//들어온 데이타가  (4096에서 데이타가 들어올때마다 감소한다)
	pos = get_uart1_dma_data_length() - get_uart1_dma_total_size();

	if (pos != old_pos) //데이타가 있을때
			{
		if (pos > old_pos) //들어온 데이타가 dma 버퍼 사이즈보다 작을때  (4096에서 데이타가 들어올때마다 감소한다)
				{
			memcpy(rx_buf, &uart1_rx_dma_buf[old_pos], pos - old_pos); //들어온갯수많큼 복사한다

			rx_size = pos - old_pos;
		} else //들어온 데이타가 dma 버퍼 사이즈와 같을때
		{
			memcpy(rx_buf, &uart1_rx_dma_buf[old_pos],
					get_uart1_dma_data_length() - old_pos);

			rx_size = get_uart1_dma_data_length() - old_pos;

			if (pos > 0) {
				memcpy(&rx_buf[get_uart1_dma_data_length() - old_pos],
						&uart1_rx_dma_buf[0], pos);
				rx_size += pos;
			}
		}

		old_pos = pos;

		if (rx_size) {
			for (i = 0; i < rx_size; i++)
				SetRingBuffer(&gUartBuffer1, rx_buf[i]);

//			unsigned int addrr;
//			char *pmem;
//			addrr = (unsigned int) UART_BUFFER + (GrapCnt * 1);
//			pmem = (unsigned int*) addrr;
//
//			for(i = 0;i<rx_size;i++)
//			{
//				(*pmem++) = rx_buf[i];
//				GrapCnt ++;
//			}
		}
	}
}


DMA_HandleTypeDef hdma_usart3_rx;
uint8_t uart3_rx_dma_buf[DMA_BUF_SIZE];

#define get_uart3_dma_total_size()  DMA1_Stream1->NDTR
#define get_uart3_dma_data_length() huart3.RxXferSize

void uart3_rx_dma_handler() {
	static uint32_t old_pos = 0;
	uint32_t pos;

	uint8_t rx_buf[DMA_BUF_SIZE];
	uint32_t rx_size;

	uint8_t ch;
	int i;

	rx_size = 0;

	pos = get_uart3_dma_data_length() - get_uart3_dma_total_size();

	if (pos != old_pos) {
		if (pos > old_pos) {
			memcpy(rx_buf, &uart3_rx_dma_buf[old_pos], pos - old_pos);

			rx_size = pos - old_pos;
		} else {
			memcpy(rx_buf, &uart3_rx_dma_buf[old_pos],
					get_uart3_dma_data_length() - old_pos);

			rx_size = get_uart3_dma_data_length() - old_pos;

			if (pos > 0) {
				memcpy(&rx_buf[get_uart3_dma_data_length() - old_pos],
						&uart3_rx_dma_buf[0], pos);
				rx_size += pos;
			}
		}

		old_pos = pos;

		if (rx_size) {
			for (i = 0; i < rx_size; i++) {
				SetRingBuffer(&gUartBuffer3, rx_buf[i]);

				//ComDataWrite(rx_buf[i]);
			}
		}
	}
}

static void MX_DMA_Init(void) {

	// DMA controller clock enable
	__HAL_RCC_DMA1_CLK_ENABLE();

	// DMA interrupt init
	// DMA1_Stream0_IRQn interrupt configuration
	HAL_NVIC_SetPriority(DMA1_Stream0_IRQn, 0, 0);
	HAL_NVIC_EnableIRQ(DMA1_Stream0_IRQn);
	// DMA1_Stream1_IRQn interrupt configuration
	HAL_NVIC_SetPriority(DMA1_Stream1_IRQn, 0, 0);
	HAL_NVIC_EnableIRQ(DMA1_Stream1_IRQn);
}

#endif

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
#if _USE_UART_DMA
	if (huart->Instance == huart2.Instance) //터치패널
			{
		if (gUartBuf2[0] == 0x55)
			TouchIndex = 0;

		TouchBuf[TouchIndex] = gUartBuf2[0];
		TouchIndex++;
		UART_INT_START2();
	}

#else
	if(huart->Instance == huart1.Instance)
	{
		//HAL_UART_Transmit_IT(&huart1, gUartBuf, 1);
		SetRingBuffer(&gUartBuffer1, gUartBuf1[0]);
		//tx_flag
		UART_INT_START1();
	}

	else if(huart->Instance == huart3.Instance) //ESP32와 통신
	{
//		//rxbuf3[0] = gUartBuf3[0];
//		if(gUartBuf3[0] == 0x55)
//			TouchIndex=0;
//		TouchBuf[TouchIndex] = gUartBuf3[0];
//		TouchIndex++;//
//		 UART_INT_START3();

		 //HAL_UART_Transmit_IT(&huart3, gUartBuf3, 1);
		SetRingBuffer(&gUartBuffer3, gUartBuf3[0]);
		//rxbuf3[0] = gUartBuf3[0];
		 UART_INT_START3();
	}
#endif
}
#endif

void HAL_SYSTICK_Callback(void) {
	gTimeTick++;
	gTimeTick1++;
	gTimeTick_tuoch++;
	gTimeTick_tuoch_scan++;
	gTimeTick_led++;
	gTimeTick_adc++;
	gTimeTick_rtc++;
	gTimeTick_ethercat++;
	gTimeTick_LaserSensor++;
	//Led1Toggle();

	gTimeTick_wifi++;
}

void SoftReset(void) {
#define AIRCR_VECTKEY_MASK    (0x05FA0000)
	SCB->AIRCR = AIRCR_VECTKEY_MASK | 0x04;
}

#if _USE_RTC_
uint8_t aShowTime[50] = { 0 };
uint8_t aShowDate[50] = { 0 };
unsigned char gUartBuf[1];

RTC_DateTypeDef sdatestructureget;
RTC_TimeTypeDef stimestructureget;
void RTC_CalendarShow(uint8_t *showtime, uint8_t *showdate) {
	/* Get the RTC current Time */
	HAL_RTC_GetTime(&hrtc, &stimestructureget, FORMAT_BIN);
	/* Get the RTC current Date */
	HAL_RTC_GetDate(&hrtc, &sdatestructureget, FORMAT_BIN);
	/* Display time Format : hh:mm:ss */
	sprintf((char*) showtime, "%02d:%02d:%02d", stimestructureget.Hours,
			stimestructureget.Minutes, stimestructureget.Seconds);
	/* Display date Format : mm-dd-yy */
	sprintf((char*) showdate, "%02d-%02d-%02d", sdatestructureget.Month,
			sdatestructureget.Date, 2000 + sdatestructureget.Year);
}
#endif

//float Convert_Temperature(uint32_t raw_adc) {
//    uint16_t *ts_cal1 = (uint16_t*)0x1FF1E820; // 30°C
//    uint16_t *ts_cal2 = (uint16_t*)0x1FF1E840; // 110°C
//    float temperature = ((float)(raw_adc - *ts_cal1)) * (110.0f - 30.0f) / (*ts_cal2 - *ts_cal1) + 30.0f;
//    return temperature;
//}

void TimeDisplay(void) {
	RTC_CalendarShow(aShowTime, aShowDate);
	HDrawText16(10, 5, aShowDate, LCD_COLOR_BLACK, MAIN_HEAD_COLOR);
	HDrawText16(100, 5, aShowTime, LCD_COLOR_BLACK, MAIN_HEAD_COLOR);

//    unsigned int adc_value = GetAdcValue(ADCx_CHANNEL);
//	//sprintf(str, "ADC = %d, %dmV, %ld  ",  adc_value, (unsigned int)((3.3*1000*adc_value)/(65535*2)), Get_IN_Temperture());
//    float raw = Get_IN_Temperture();
//    sprintf(str, "TMP %.2f   ",  raw/10);

//    uint32_t raw = Get_IN_Temperture();
//    float temp = Convert_Temperature(raw);
//	sprintf(str, "TMP %.2f °C  ",  temp);

	//CycleTime /= 1000;
	CycleTimeMin = CycleTime / 60;
	CycleTimeSec = CycleTime % 60;
	sprintf(str, "Cycle Time %3d:%2d", CycleTimeMin, CycleTimeSec );
	HDrawText16(220, 5, str, LCD_COLOR_BLACK, MAIN_HEAD_COLOR);

	//CycleTime = CycleEndTime - CycleStartTime;  //113993  195791 - 81798
}

char TimeConvert(char dat, char sel) {
	char buf;

	buf = dat;

	if (sel == 1)
		buf++;
	else if (sel == 2)
		buf--;

	if (buf >= 50) {
		return (0x50 + (buf % 50));
	} else if (buf >= 40) {
		return (0x40 + (buf % 40));
	} else if (buf >= 30) {
		return (0x30 + (buf % 30));
	} else if (buf >= 20) {
		return (0x20 + (buf % 20));
	} else if (buf >= 10) {
		return (0x10 + (buf % 10));
	} else {
		return (buf);
	}

}
void TimeSetup(void) {
	char buf;
	int BkColor = (160 << 16 | 227 << 8 | 177);
	int RectColor = (234 << 16 | 150 << 8 | 46);

	RTC_DateTypeDef sdatestructure = { 0 };
	RTC_TimeTypeDef stimestructure = { 0 };
	//RTC_TamperTypeDef stamperstructure;

	//BSP_LCD_Clear(LCD_COLOR_GREEN);
	//Delay(100);
	//HDrawText16(310 ,116,"TIME SETUP",LCD_COLOR_BLACK,LCD_COLOR_GREEN);
	HDrawText16(283, 160, "Year  Month Date WeekDay Hour  Min   Sec", 0,
			BkColor);

	Delay(10);
	KeyDesign(220, 200, 55, 90, "ENTER", "", LCD_COLOR_BLACK, LCD_COLOR_WHITE,
			RectColor, 0, 16);

	KeyDesign(283, 200, 40, 40, "UP", "", LCD_COLOR_BLACK, LCD_COLOR_WHITE,
			RectColor, 0, 16);
	KeyDesign(283 + (1 * 48), 200, 40, 40, "UP", "", LCD_COLOR_BLACK,
			LCD_COLOR_WHITE, RectColor, 0, 16);
	KeyDesign(283 + (2 * 48), 200, 40, 40, "UP", "", LCD_COLOR_BLACK,
			LCD_COLOR_WHITE, RectColor, 0, 16);
	KeyDesign(283 + (3 * 48), 200, 40, 40, "UP", "", LCD_COLOR_BLACK,
			LCD_COLOR_WHITE, RectColor, 0, 16);
	KeyDesign(283 + (4 * 48), 200, 40, 40, "UP", "", LCD_COLOR_BLACK,
			LCD_COLOR_WHITE, RectColor, 0, 16);
	KeyDesign(283 + (5 * 48), 200, 40, 40, "UP", "", LCD_COLOR_BLACK,
			LCD_COLOR_WHITE, RectColor, 0, 16);
	KeyDesign(283 + (6 * 48), 200, 40, 40, "UP", "", LCD_COLOR_BLACK,
			LCD_COLOR_WHITE, RectColor, 0, 16);

	KeyDesign(283, 250, 40, 40, "DOWN", "", LCD_COLOR_BLACK, LCD_COLOR_WHITE,
			RectColor, 0, 16);
	KeyDesign(283 + (1 * 48), 250, 40, 40, "DOWN", "", LCD_COLOR_BLACK,
			LCD_COLOR_WHITE, RectColor, 0, 16);
	KeyDesign(283 + (2 * 48), 250, 40, 40, "DOWN", "", LCD_COLOR_BLACK,
			LCD_COLOR_WHITE, RectColor, 0, 16);
	KeyDesign(283 + (3 * 48), 250, 40, 40, "DOWN", "", LCD_COLOR_BLACK,
			LCD_COLOR_WHITE, RectColor, 0, 16);
	KeyDesign(283 + (4 * 48), 250, 40, 40, "DOWN", "", LCD_COLOR_BLACK,
			LCD_COLOR_WHITE, RectColor, 0, 16);
	KeyDesign(283 + (5 * 48), 250, 40, 40, "DOWN", "", LCD_COLOR_BLACK,
			LCD_COLOR_WHITE, RectColor, 0, 16);
	KeyDesign(283 + (6 * 48), 250, 40, 40, "DOWN", "", LCD_COLOR_BLACK,
			LCD_COLOR_WHITE, RectColor, 0, 16);

	TouchClear();
	while (1) {

		HAL_RTC_GetTime(&hrtc, &stimestructure, FORMAT_BIN);
		HAL_RTC_GetDate(&hrtc, &sdatestructure, FORMAT_BIN);

		sprintf(str, "T:%02d:%02d:%02d:%02d:%02d:%02d:%02d",
				2000 + sdatestructure.Year, sdatestructure.Month,
				sdatestructure.Date, sdatestructure.WeekDay,
				stimestructure.Hours, stimestructure.Minutes,
				stimestructure.Seconds);
		HDrawText24(220, 100, str, LCD_COLOR_BLACK,
				(160 << 16 | 227 << 8 | 177));

		if (TouchPosition() == 1) {
			if (TouchX > 220 && TouchX < 220 + 55 && TouchY > 200
					&& TouchY < 200 + 90)
				buf = '1';

			else if (TouchX > 283 && TouchX < 283 + 48 && TouchY > 200
					&& TouchY < 200 + 40)
				buf = 'A';
			else if (TouchX > 283 + (1 * 48) && TouchX < 283 + 48 + (1 * 48)
					&& TouchY > 200 && TouchY < 200 + 40)
				buf = 'B';
			else if (TouchX > 283 + (2 * 48) && TouchX < 283 + 48 + (2 * 48)
					&& TouchY > 200 && TouchY < 200 + 40)
				buf = 'C';
			else if (TouchX > 283 + (3 * 48) && TouchX < 283 + 48 + (3 * 48)
					&& TouchY > 200 && TouchY < 200 + 40)
				buf = 'D';
			else if (TouchX > 283 + (4 * 48) && TouchX < 283 + 48 + (4 * 48)
					&& TouchY > 200 && TouchY < 200 + 40)
				buf = 'E';
			else if (TouchX > 283 + (5 * 48) && TouchX < 283 + 48 + (5 * 48)
					&& TouchY > 200 && TouchY < 200 + 40)
				buf = 'F';
			else if (TouchX > 283 + (6 * 48) && TouchX < 283 + 48 + (6 * 48)
					&& TouchY > 200 && TouchY < 200 + 40)
				buf = 'G';

			else if (TouchX > 283 && TouchX < 283 + 48 && TouchY > 250
					&& TouchY < 250 + 40)
				buf = 'H';
			else if (TouchX > 283 + (1 * 48) && TouchX < 283 + 48 + (1 * 48)
					&& TouchY > 250 && TouchY < 250 + 40)
				buf = 'I';
			else if (TouchX > 283 + (2 * 48) && TouchX < 283 + 48 + (2 * 48)
					&& TouchY > 250 && TouchY < 250 + 40)
				buf = 'J';
			else if (TouchX > 283 + (3 * 48) && TouchX < 283 + 48 + (3 * 48)
					&& TouchY > 250 && TouchY < 250 + 40)
				buf = 'K';
			else if (TouchX > 283 + (4 * 48) && TouchX < 283 + 48 + (4 * 48)
					&& TouchY > 250 && TouchY < 250 + 40)
				buf = 'L';
			else if (TouchX > 283 + (5 * 48) && TouchX < 283 + 48 + (5 * 48)
					&& TouchY > 250 && TouchY < 250 + 40)
				buf = 'M';
			else if (TouchX > 283 + (6 * 48) && TouchX < 283 + 48 + (6 * 48)
					&& TouchY > 250 && TouchY < 250 + 40)
				buf = 'N';
			else
				buf = 0;

			if (buf) {

//                 stamperstructure.Filter =  RTC_TAMPERFILTER_DISABLE;
//                stamperstructure.Tamper = RTC_TAMPER_1;
//                stamperstructure.PinSelection = RTC_TAMPERPIN_PC13;
//                stamperstructure.Trigger = RTC_TAMPERTRIGGER_FALLINGEDGE;
//                stamperstructure.SamplingFrequency = RTC_TAMPERSAMPLINGFREQ_RTCCLK_DIV4096;
//                stamperstructure.PrechargeDuration = RTC_TAMPERPRECHARGEDURATION_1RTCCLK ;
//                stamperstructure.TamperPullUp = RTC_TAMPER_PULLUP_DISABLE;
//                stamperstructure.TimeStampOnTamperDetection = RTC_TIMESTAMPONTAMPERDETECTION_ENABLE;
//                HAL_RTCEx_SetTamper(&RtcHandle, &stamperstructure);
//
//                HAL_RTCEx_SetTimeStamp_IT(&RtcHandle, RTC_TIMESTAMPEDGE_RISING, RTC_TIMESTAMPPIN_PC13);
//                __HAL_RTC_TIMESTAMP_CLEAR_FLAG(&RtcHandle,RTC_FLAG_TSF);

				if (buf == '1')
					break;

				HAL_RTC_GetTime(&hrtc, &stimestructure, FORMAT_BIN);
				HAL_RTC_GetDate(&hrtc, &sdatestructure, FORMAT_BIN);

				if (buf == 'A' && sdatestructure.Year < 0x64)
					sdatestructure.Year = TimeConvert(sdatestructure.Year, 1);
				else if (buf == 'H' && sdatestructure.Year > 1)
					sdatestructure.Year = TimeConvert(sdatestructure.Year, 2);
				else
					sdatestructure.Year = TimeConvert(sdatestructure.Year, 0);

				if (buf == 'B' && sdatestructure.Month < 0x12)
					sdatestructure.Month = TimeConvert(sdatestructure.Month, 1);
				else if (buf == 'I' && sdatestructure.Month > 1)
					sdatestructure.Month = TimeConvert(sdatestructure.Month, 2);
				else
					sdatestructure.Month = TimeConvert(sdatestructure.Month, 0);

				if (buf == 'C' && sdatestructure.Date < 0x31)
					sdatestructure.Date = TimeConvert(sdatestructure.Date, 1);
				else if (buf == 'J' && sdatestructure.Date > 1)
					sdatestructure.Date = TimeConvert(sdatestructure.Date, 2);
				else
					sdatestructure.Date = TimeConvert(sdatestructure.Date, 0);

				if (buf == 'D' && sdatestructure.WeekDay < 7)
					sdatestructure.WeekDay = TimeConvert(sdatestructure.WeekDay,
							1);
				else if (buf == 'K' && sdatestructure.WeekDay > 1)
					sdatestructure.WeekDay = TimeConvert(sdatestructure.WeekDay,
							2);
				else
					sdatestructure.WeekDay = TimeConvert(sdatestructure.WeekDay,
							0);

				if (buf == 'E' && stimestructure.Hours < 0x23)
					stimestructure.Hours = TimeConvert(stimestructure.Hours, 1);
				else if (buf == 'L' && stimestructure.Hours > 1)
					stimestructure.Hours = TimeConvert(stimestructure.Hours, 2);
				else
					stimestructure.Hours = TimeConvert(stimestructure.Hours, 0);

				if (buf == 'F' && stimestructure.Minutes < 0x59)
					stimestructure.Minutes = TimeConvert(stimestructure.Minutes,
							1);
				else if (buf == 'M' && stimestructure.Minutes > 0)
					stimestructure.Minutes = TimeConvert(stimestructure.Minutes,
							2);
				else
					stimestructure.Minutes = TimeConvert(stimestructure.Minutes,
							0);

				if (buf == 'G' && stimestructure.Seconds < 0x59)
					stimestructure.Seconds = TimeConvert(stimestructure.Seconds,
							1);
				else if (buf == 'N' && stimestructure.Seconds > 0)
					stimestructure.Seconds = TimeConvert(stimestructure.Seconds,
							2);
				else
					stimestructure.Seconds = TimeConvert(stimestructure.Seconds,
							0);

				if (HAL_RTC_SetDate(&hrtc, &sdatestructure, FORMAT_BCD)
						!= HAL_OK)
					Error_Handler();

				stimestructure.TimeFormat = RTC_HOURFORMAT12_AM;
				stimestructure.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
				stimestructure.StoreOperation = RTC_STOREOPERATION_RESET;

				if (HAL_RTC_SetTime(&hrtc, &stimestructure, FORMAT_BCD)
						!= HAL_OK)
					Error_Handler();

				Delay(200);
			}
			TouchClear();
		}
	}
	Delay(200);
	TouchClear();
}

void Timer7Start() {
	HAL_TIM_Base_Start_IT(&htim7);
}
void Timer7Stop() {

	HAL_TIM_Base_Stop_IT(&htim7);
}

void DIO_write(uint32_t addr, iodata_t wd) {
	__HAL_LOCK(&hsram1);
	hsram1.State = HAL_SRAM_STATE_BUSY;
	_DIO_DATA(addr) = wd;
	hsram1.State = HAL_SRAM_STATE_READY;
	__HAL_UNLOCK(&hsram1);
}

void DIO2_write(uint32_t addr, iodata_t wd) {
	__HAL_LOCK(&hsram2);
	hsram2.State = HAL_SRAM_STATE_BUSY;
	_DIO_DATA2(addr) = wd;
	hsram2.State = HAL_SRAM_STATE_READY;
	__HAL_UNLOCK(&hsram2);
}

char DistanceCheckState = 0;
// 점 또는 벡터 구조체
typedef struct {
	float x, y;
} Vector2;

// 사각형 구조체 (4개의 꼭짓점)
typedef struct {
	Vector2 vertices[4];
} Rectangle1;

//#include <stdio.h>
//#include <stdbool.h>
//#include <math.h>


// 두 벡터의 내적
float dot_product(Vector2 a, Vector2 b) {
	return a.x * b.x + a.y * b.y;
}

// 두 점 사이의 벡터를 구하고 수직인 법선 벡터(축) 반환
Vector2 get_normal_axis(Vector2 p1, Vector2 p2) {
	Vector2 edge = { p2.x - p1.x, p2.y - p1.y };
	// 수직 벡터 (-y, x)
	Vector2 normal = { -edge.y, edge.x };
	// 정규화 (길이를 1로 만듦)
	float length = sqrtf(normal.x * normal.x + normal.y * normal.y);
	normal.x /= length;
	normal.y /= length;
	return normal;
}

// 사각형을 특정 축에 투영했을 때의 최소/최대값 계산
void project_rectangle(Rectangle1 rect, Vector2 axis, float* min, float* max) {
	float dot = dot_product(rect.vertices[0], axis);
	*min = *max = dot;

	for (int i = 1; i < 4; i++) {
		dot = dot_product(rect.vertices[i], axis);
		if (dot < *min) *min = dot;
		if (dot > *max) *max = dot;
	}
}

// 두 사각형의 충돌 여부 확인
char is_rect_overlapping(Rectangle1 r1, Rectangle1 r2) {
	Rectangle1* rects[2] = { &r1, &r2 };

	for (int r = 0; r < 2; r++) {
		for (int i = 0; i < 4; i++) {
			// 1. 현재 사각형의 변을 기준으로 수직인 투영축 생성
			Vector2 p1 = rects[r]->vertices[i];
			Vector2 p2 = rects[r]->vertices[(i + 1) % 4];
			Vector2 axis = get_normal_axis(p1, p2);

			// 2. 두 사각형을 축에 투영
			float min1, max1, min2, max2;
			project_rectangle(r1, axis, &min1, &max1);
			project_rectangle(r2, axis, &min2, &max2);

			// 3. 투영된 구간이 겹치지 않으면 '분리축'이 존재하는 것이므로 충돌 X
			if (max1 < min2 || max2 < min1) {
				return 0;
			}
		}
	}
	// 모든 축에서 겹친다면 충돌함
	return 1;
}

Rectangle1 rectA;
Rectangle1 rectB;
double x[2] = { -88.0 + -20, 88.0 + 20 };
double y[2] = { 276.0 + 20, -124.0 + -20 };
double HeadBox[2][4][3];








///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
MemoryDataWrite WritemyData;
MemoryDataRead ReadmyData= {0};
int TouchCheckStart = 0;
unsigned char tx_data_buf[500] = {0,};
unsigned char s=0; unsigned short port=3000;
uint8_t  DestIp[4] = {192, 168, 0, 128};

void TxBufferInit(void)
{
	//MAC Address
	tx_data_buf[0] = 0xFF;
	tx_data_buf[1] = 0xFF;
	tx_data_buf[2] = 0xFF;
	tx_data_buf[3] = 0xFF;
	tx_data_buf[4] = 0xFF;
	tx_data_buf[5] = 0xFF;
	//.mac = {0x00, 0x08, 0xdc, 0, 0, 1},
	tx_data_buf[6] = 0x00;
	tx_data_buf[7] = 0x08;
	tx_data_buf[8] = 0xdc;
	tx_data_buf[9] = 0x00;
	tx_data_buf[10] = 0x00;
	tx_data_buf[11] = 0x01;

	tx_data_buf[12] = 0x88;
	tx_data_buf[13] = 0xA4;
}

void WriteRobotAxisSetup(void)
{
	tx_data_buf[14] = 0x02;
	//short GroupServo[MAX_GROUP_COUNT][GROUP_SERVO_COUNT];
	memcpy(tx_data_buf + 15, &GroupServo, sizeof(GroupServo));
	int total_len = 15 + sizeof(GroupServo);
	sendto(s, (uint8_t *)tx_data_buf, total_len, DestIp, port);
}
void WriteObjectSize(void)
{
	tx_data_buf[14] = 0x03;

}

//int MpgSpeed = 0;
//int MpgSpeedOld = 0;
//int MpgCount = 0;
int sss=0;

#pragma pack(push, 1)
typedef struct {               // typedef를 붙여 '타입'으로 정의
    unsigned char dest_mac[6];
    unsigned char src_mac[6];
    unsigned short ethercat_type;
    unsigned short Input[5];
    unsigned int Mpg;
    unsigned int cnt;
    //unsigned char padding[28];
} FastPacketOut_t;            // 타입 이름
#pragma pack(pop)

// 실제 메모리를 차지하는 '변수'를 만듭니다.
FastPacketOut_t my_packet;

const unsigned short BIT16REV[16] = { 0x8000, 0x4000, 0x2000, 0x1000, 0x0800, 0x0400, 0x0200, 0x0100, 0x0080, 0x0040, 0x0020, 0x0010, 0x0008, 0x0004, 0x0002, 0x0001 };
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
	if (htim->Instance == htim6.Instance) {
	}
	else if (htim->Instance == htim7.Instance)  //16bit
	{
		//Led1Toggle();
		Led1On();
		
		// SOEM 2.0 1ms Timer Loop
		ec_sample_timer_isr();

	}


	Led1Off();

	//sys_check_timeouts(); /* Removed: LwIP stack deleted. SOEM handles Ethernet directly. */
}









SRAM_HandleTypeDef dio_fmc;
FMC_NORSRAM_TimingTypeDef SRAM_Timing;
#define SRAM_MEMORY_WIDTH               FMC_NORSRAM_MEM_BUS_WIDTH_16

#define SRAM_CONTINUOUS_CLOCK    FMC_CONTINUOUS_CLOCK_SYNC_ONLY
//#define SRAM_CONTINUOUS_CLOCK    FMC_CONTINUOUS_CLOCK_SYNC_ASYNC

#define SRAM_TIMEOUT     ((uint32_t)0xFFFF)

void InitFMC_DIO(void) {
	//return;
	GPIO_InitTypeDef GPIO_Init_Structure;

	hsram1.Instance = FMC_NORSRAM_DEVICE;
	hsram1.Extended = FMC_NORSRAM_EXTENDED_DEVICE;

	SRAM_Timing.AddressSetupTime = 2; //6;
	SRAM_Timing.AddressHoldTime = 1;
	SRAM_Timing.DataSetupTime = 20;
	SRAM_Timing.BusTurnAroundDuration = 4;
	SRAM_Timing.CLKDivision = 1;
	SRAM_Timing.DataLatency = 15;

	SRAM_Timing.AccessMode = FMC_ACCESS_MODE_A;

	hsram1.Init.NSBank = FMC_NORSRAM_BANK1;
	hsram1.Init.DataAddressMux = FMC_DATA_ADDRESS_MUX_DISABLE;
	hsram1.Init.MemoryType = FMC_MEMORY_TYPE_SRAM;
	hsram1.Init.MemoryDataWidth = FMC_NORSRAM_MEM_BUS_WIDTH_16;
	hsram1.Init.BurstAccessMode = FMC_BURST_ACCESS_MODE_DISABLE;
	hsram1.Init.WaitSignalPolarity = FMC_WAIT_SIGNAL_POLARITY_LOW;
	hsram1.Init.WaitSignalActive = FMC_WAIT_TIMING_BEFORE_WS;
	hsram1.Init.WriteOperation = FMC_WRITE_OPERATION_ENABLE;
	hsram1.Init.WaitSignal = FMC_WAIT_SIGNAL_DISABLE;
	hsram1.Init.ExtendedMode = FMC_EXTENDED_MODE_DISABLE;
	hsram1.Init.AsynchronousWait = FMC_ASYNCHRONOUS_WAIT_DISABLE;
	hsram1.Init.WriteBurst = FMC_WRITE_BURST_DISABLE;
	hsram1.Init.ContinuousClock = FMC_CONTINUOUS_CLOCK_SYNC_ONLY;
	hsram1.Init.WriteFifo = FMC_WRITE_FIFO_DISABLE;
	hsram1.Init.PageSize = FMC_PAGE_SIZE_NONE;

	/* Initialize the SRAM controller */
	if (HAL_SRAM_Init(&hsram1, &SRAM_Timing, NULL) != HAL_OK) {
		/* Initialization Error */
		Error_Handler();
	}

}

void InitFMC2_DIO(void) {
	//return;
	GPIO_InitTypeDef GPIO_Init_Structure;

	hsram2.Instance = FMC_NORSRAM_DEVICE;
	hsram2.Extended = FMC_NORSRAM_EXTENDED_DEVICE;

//  SRAM_Timing.AddressSetupTime = 10;
//  SRAM_Timing.AddressHoldTime = 10;
//  SRAM_Timing.DataSetupTime = 10;
//  SRAM_Timing.BusTurnAroundDuration = 4;
//  SRAM_Timing.CLKDivision = 5;
//  SRAM_Timing.DataLatency = 10;
//  SRAM_Timing.AccessMode             = FMC_ACCESS_MODE_A;

	SRAM_Timing.AddressSetupTime = 2; //6;
	SRAM_Timing.AddressHoldTime = 1;
	SRAM_Timing.DataSetupTime = 20;
	SRAM_Timing.BusTurnAroundDuration = 4;
	SRAM_Timing.CLKDivision = 1;
	SRAM_Timing.DataLatency = 15;

	hsram2.Instance = FMC_NORSRAM_DEVICE;
	hsram2.Extended = FMC_NORSRAM_EXTENDED_DEVICE;
	/* hsram2.Init */
	//hsram2.Init.NSBank = FMC_NORSRAM_BANK1;
	hsram2.Init.NSBank = FMC_NORSRAM_BANK2;
	hsram2.Init.DataAddressMux = FMC_DATA_ADDRESS_MUX_DISABLE;
	hsram2.Init.MemoryType = FMC_MEMORY_TYPE_SRAM;
	hsram2.Init.MemoryDataWidth = FMC_NORSRAM_MEM_BUS_WIDTH_16;
	hsram2.Init.BurstAccessMode = FMC_BURST_ACCESS_MODE_DISABLE;
	hsram2.Init.WaitSignalPolarity = FMC_WAIT_SIGNAL_POLARITY_LOW;
	hsram2.Init.WaitSignalActive = FMC_WAIT_TIMING_BEFORE_WS;
	hsram2.Init.WriteOperation = FMC_WRITE_OPERATION_ENABLE;
	hsram2.Init.WaitSignal = FMC_WAIT_SIGNAL_DISABLE;
	hsram2.Init.ExtendedMode = FMC_EXTENDED_MODE_DISABLE;
	hsram2.Init.AsynchronousWait = FMC_ASYNCHRONOUS_WAIT_DISABLE;
	hsram2.Init.WriteBurst = FMC_WRITE_BURST_DISABLE;
	hsram2.Init.ContinuousClock = FMC_CONTINUOUS_CLOCK_SYNC_ONLY;
	hsram2.Init.WriteFifo = FMC_WRITE_FIFO_DISABLE;
	hsram2.Init.PageSize = FMC_PAGE_SIZE_NONE;

	/* Initialize the SRAM controller */
	if (HAL_SRAM_Init(&hsram2, &SRAM_Timing, NULL) != HAL_OK) {
		/* Initialization Error */
		Error_Handler();
	}
}




int main(void) {
	union RWDat {
		int DWord;
		short Word;
		char Byte[4];
	} Dat;
	int i, j, k;

	unsigned char test_buf[64];
	int cnt = 0;
	unsigned char buffer[4] = { 0, 1, 2, 3 };
	char str_buf[300];
	int x, y;

	long ecn_val1 = 1;
	long ecn_val2 = 1;
	int flag = 0;
	int sw_flag = 0;
	unsigned int adc_value = 0;
	int res = 0;
	unsigned int test_cnt = 0;

	unsigned char Wsram_data = 0;
	unsigned char Rsram_data = 0;
	unsigned char Rsram_data1 = 0;

	/* MCU Configuration--------------------------------------------------------*/
	MPU_Config();

	SCB_EnableICache();
	SCB_EnableDCache();
	SCB_DisableDCache();

	/* Reset of all peripherals, Initializes the Flash interface and the Systick. */
	HAL_Init();

	/* Configure the system clock */
	SystemClock_Config();

	/* Initialize all configured peripherals */
	MX_GPIO_Init();

#if _USE_UART_DMA
	MX_DMA_Init();
#endif

	MX_USART1_UART_Init();
  {
    char *test_msg = "\r\n[DEBUG] Direct UART Test Success!\r\n";
    HAL_UART_Transmit(&huart1, (uint8_t*)test_msg, 36, 1000);
  }
	MX_ETH_Init(); /* Added back to initialize ETH MAC, DMA, and PHY without LwIP */
	
	MX_DMA2D_Init();
	MX_LTDC_Init();
	//MX_ADC1_Init();
	MX_ADC3_Init();
	MX_I2C1_Init();
	//MX_SPI5_Init();
	MX_SPI6_Init();
	MX_USART2_UART_Init();
	MX_USART3_UART_Init();

	MX_RTC_Init();

	MX_TIM2_Init();
	MX_TIM3_Init();

	MX_TIM13_Init();
	MX_TIM14_Init();
	MX_FATFS_Init();
	MX_USB_HOST_Init();

	MX_TIM6_Init();
	MX_TIM7_Init();
	HAL_TIM_Base_Stop(&htim7);

#if _USE_TFTLCD_
	BSP_LCD_Init();

	BSP_LCD_LayerDefaultInit(1, LCD_FRAME_BUFFER_LAYER0);
	/* Set Foreground Layer */
	BSP_LCD_SelectLayer(1);
	/* Clear the LCD */
	BSP_LCD_Clear(FILE_COLOR);
	//BSP_LCD_Clear(LCD_COLOR_RED);
	//BSP_LCD_SetColorKeying(1, LCD_COLOR_RED);
	BSP_LCD_SetLayerVisible(1, ENABLE);
	BSP_LCD_SelectLayer(1);

	BSP_LCD_DisplayOn();

	BSP_LCD_DrawRect(0, 0, LCD_WIDTH - 1, LCD_HEIGHT - 1);
	LcdBackLightOn();

	//BSP_LCD_DisplayStringAtLine(1, " STM32H743. - LTDC (1024x768 @60hz) Test");
#endif

#if _USE_SFLASH_
	S25_SFlashInit();
	//HAL_Delay(2000);
	//SflahTest(0);
#endif

#if _USE_TOUCH_
	MX_SPI5_Init();
	AR1020_CS_INIT(); AR1020_INT_INIT(); AR1020_SpiInit();

	DisableTouch();
	Delay(50);
	EnableTouch();

	//u8 ver_buf[8];
	//GetVersion(ver_buf);
	//sprintf(str_buf, "AR1020 Ver %d", ver_buf[0]);
	//BSP_LCD_DisplayStringAtLine(3, str_buf);
#endif

#if _USE_ENCODER_
	HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_1 | TIM_CHANNEL_2);
	HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_1 | TIM_CHANNEL_2);
#endif

	Led1Off();

	MX_FATFS_Init();
	MX_USB_HOST_Init();

#if _USE_DIO_
	InitFMC_DIO();
	InitFMC2_DIO();
#endif

#if _USE_W5300_
	_InitW5300();
	wizchip_getnetinfo(&gWIZNETINFO);

	//sprintf(str_buf, "W5300 IP address : %d.%d.%d.%d",gWIZNETINFO.ip[0],gWIZNETINFO.ip[1],gWIZNETINFO.ip[2],gWIZNETINFO.ip[3]);
	//BSP_LCD_DisplayStringAtLine(4, str_buf);
#endif

	//UART_INT_START1();
	UART_INT_START2();
	//UART_INT_START3();

#if _USE_UART_DMA
	HAL_UART_Receive_DMA(&huart1, uart1_rx_dma_buf, DMA_BUF_SIZE);
	HAL_UART_Receive_DMA(&huart3, uart3_rx_dma_buf, DMA_BUF_SIZE);
#else
	UART_INT_START1();
	UART_INT_START3();
#endif
	ComDataBufClear1();
	ComDataBufClear3();

	HAL_Delay(2000);






	//HAL_TIM_Base_Start_IT(&htim6);
	HAL_TIM_Base_Start_IT(&htim7);

	printf("\r\n==========================================\r\n");
	printf(" STM32H743 Axis32-2.0 Firmware Booting... \r\n");
	printf("==========================================\r\n");
	
	printf("Waiting 3 seconds for Ethernet PHY Auto-Negotiation...\r\n");
	HAL_Delay(3000);
	
	ec_sample_init();

	while (1) {
		TimeDisplay();
		ec_sample_status_check();

	}

}



/**
 * @brief System Clock Configuration
 * @retval None
 */
void SystemClock_Config() {  //크리스탈 25mhz

	RCC_OscInitTypeDef RCC_OscInitStruct = { 0 };
	RCC_ClkInitTypeDef RCC_ClkInitStruct = { 0 };

	/** Supply configuration update enable
	 */
	HAL_PWREx_ConfigSupply(PWR_LDO_SUPPLY);

	/** Configure the main internal regulator output voltage
	 */
	__HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

	while (!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {
	}

	__HAL_RCC_SYSCFG_CLK_ENABLE();
	__HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);

	while (!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {
	}

	HAL_PWR_EnableBkUpAccess();
	__HAL_RCC_LSEDRIVE_CONFIG(RCC_LSEDRIVE_HIGH);

	/** Initializes the RCC Oscillators according to the specified parameters
	 * in the RCC_OscInitTypeDef structure.
	 */
	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI48
			| RCC_OSCILLATORTYPE_HSI | RCC_OSCILLATORTYPE_LSE
			| RCC_OSCILLATORTYPE_HSE;
	RCC_OscInitStruct.HSEState = RCC_HSE_ON;
	RCC_OscInitStruct.HSIState = RCC_HSI_DIV1;
	RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
	RCC_OscInitStruct.LSEState = RCC_LSE_ON;
	RCC_OscInitStruct.HSI48State = RCC_HSI48_ON;
	RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
	RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
	RCC_OscInitStruct.PLL.PLLM = 5;
	RCC_OscInitStruct.PLL.PLLN = 192;
	RCC_OscInitStruct.PLL.PLLP = 2;
	RCC_OscInitStruct.PLL.PLLQ = 3;
	RCC_OscInitStruct.PLL.PLLR = 2;
	RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_2;
	RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
	RCC_OscInitStruct.PLL.PLLFRACN = 0;
	if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
		Error_Handler();
	}

	/** Initializes the CPU, AHB and APB buses clocks
	 */
	RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
			| RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2 | RCC_CLOCKTYPE_D3PCLK1
			| RCC_CLOCKTYPE_D1PCLK1;
	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
	RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
	RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
	RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
	RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
	RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
	RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;

	if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK) {
		Error_Handler();
	}
}


//void SystemClock_Config()  //크리스탈 8mhz
//{
////8Mhz
//  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
//  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
//  /** Supply configuration update enable
//  */
//  HAL_PWREx_ConfigSupply(PWR_LDO_SUPPLY);
//  /** Configure the main internal regulator output voltage
//  */
//  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
//  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}
//  __HAL_RCC_SYSCFG_CLK_ENABLE();
//  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);
//  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}
//  /** Configure LSE Drive Capability
//  */
//  HAL_PWR_EnableBkUpAccess();
//  __HAL_RCC_LSEDRIVE_CONFIG(RCC_LSEDRIVE_LOW);
//  /** Initializes the RCC Oscillators according to the specified parameters
//  * in the RCC_OscInitTypeDef structure.
//  */
//  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI48|RCC_OSCILLATORTYPE_HSI
//                              |RCC_OSCILLATORTYPE_LSE;
//  RCC_OscInitStruct.LSEState = RCC_LSE_ON;
//  RCC_OscInitStruct.HSIState = RCC_HSI_DIV1;
//  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
//  RCC_OscInitStruct.HSI48State = RCC_HSI48_ON;
//  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
//  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
//  RCC_OscInitStruct.PLL.PLLM = 4;
//  RCC_OscInitStruct.PLL.PLLN = 60;
//  RCC_OscInitStruct.PLL.PLLP = 2;
//  RCC_OscInitStruct.PLL.PLLQ = 2;
//  RCC_OscInitStruct.PLL.PLLR = 2;
//  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_3;
//  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
//  RCC_OscInitStruct.PLL.PLLFRACN = 0;
//  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
//  {
//    Error_Handler();
//  }
//  /** Initializes the CPU, AHB and APB buses clocks
//  */
//  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
//                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
//                              |RCC_CLOCKTYPE_D3PCLK1|RCC_CLOCKTYPE_D1PCLK1;
//  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
//  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
//  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
//  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
//  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
//  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
//  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;
//  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
//  {
//    Error_Handler();
//  }
//}




/**
 * @brief ADC1 Initialization Function
 * @param None
 * @retval None
 */
static void MX_ADC1_Init(void) {

	/* USER CODE BEGIN ADC1_Init 0 */

	/* USER CODE END ADC1_Init 0 */

	ADC_MultiModeTypeDef multimode = { 0 };
	ADC_ChannelConfTypeDef sConfig = { 0 };

	/* USER CODE BEGIN ADC1_Init 1 */

	/* USER CODE END ADC1_Init 1 */

	/** Common config
	 */
	hadc1.Instance = ADC1;
	hadc1.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV1;
	hadc1.Init.Resolution = ADC_RESOLUTION_12B;
	hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
	hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
	hadc1.Init.LowPowerAutoWait = DISABLE;
	hadc1.Init.ContinuousConvMode = DISABLE;
	hadc1.Init.NbrOfConversion = 1;
	hadc1.Init.DiscontinuousConvMode = DISABLE;
	hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
	hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
	hadc1.Init.ConversionDataManagement = ADC_CONVERSIONDATA_DR;
	hadc1.Init.Overrun = ADC_OVR_DATA_PRESERVED;
	hadc1.Init.LeftBitShift = ADC_LEFTBITSHIFT_NONE;
	hadc1.Init.OversamplingMode = DISABLE;
	if (HAL_ADC_Init(&hadc1) != HAL_OK) {
		Error_Handler();
	}

	/** Configure the ADC multi-mode
	 */
	multimode.Mode = ADC_MODE_INDEPENDENT;
	if (HAL_ADCEx_MultiModeConfigChannel(&hadc1, &multimode) != HAL_OK) {
		Error_Handler();
	}

	/** Configure Regular Channel
	 */
	sConfig.Channel = ADC_CHANNEL_12;
	sConfig.Rank = ADC_REGULAR_RANK_1;
	sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
	sConfig.SingleDiff = ADC_SINGLE_ENDED;
	sConfig.OffsetNumber = ADC_OFFSET_NONE;
	sConfig.Offset = 0;
	sConfig.OffsetSignedSaturation = DISABLE;
	if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN ADC1_Init 2 */

	/* USER CODE END ADC1_Init 2 */

}

/**
 * @brief ADC3 Initialization Function
 * @param None
 * @retval None
 */
static void MX_ADC3_Init(void) {

	ADC_ChannelConfTypeDef sConfig = { 0 };

	/* ADC Periph clock enable */
	__HAL_RCC_ADC3_CLK_ENABLE();
	/* ADC Periph interface clock configuration */
	__HAL_RCC_ADC_CONFIG(RCC_ADCCLKSOURCE_CLKP);

	/*##-1- Configure the ADC peripheral #######################################*/
	hadc3.Instance = ADC3;

	if (HAL_ADC_DeInit(&hadc3) != HAL_OK) {
		/* ADC de-initialization Error */
	}

	hadc3.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV2; /* Asynchronous clock mode, input ADC clock divided by 2*/
	hadc3.Init.Resolution = ADC_RESOLUTION_16B; /* 16-bit resolution for converted data */
	hadc3.Init.ScanConvMode = ENABLE; //DISABLE;                       /* Sequencer disabled (ADC conversion on only 1 channel: channel set on rank 1) */
	hadc3.Init.EOCSelection = ADC_EOC_SINGLE_CONV; /* EOC flag picked-up to indicate conversion end */
	hadc3.Init.LowPowerAutoWait = DISABLE; /* Auto-delayed conversion feature disabled */
	hadc3.Init.ContinuousConvMode = ENABLE; /* Continuous mode disabled to have only 1 conversion at each conversion trig */
	hadc3.Init.NbrOfConversion = 2; /* Parameter discarded because sequencer is disabled */
	hadc3.Init.DiscontinuousConvMode = ENABLE; /* Parameter discarded because sequencer is disabled */
	hadc3.Init.NbrOfDiscConversion = 1; /* Parameter discarded because sequencer is disabled */
	hadc3.Init.ExternalTrigConv = ADC_SOFTWARE_START; /* Software start to trig the 1st conversion manually, without external event */
	hadc3.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE; /* Parameter discarded because software trigger chosen */
	hadc3.Init.ConversionDataManagement = ADC_CONVERSIONDATA_DR; /* Regular Conversion data stored in DR register only */
	hadc3.Init.Overrun = ADC_OVR_DATA_OVERWRITTEN; /* DR register is overwritten with the last conversion result in case of overrun */
	hadc3.Init.OversamplingMode = DISABLE; /* No oversampling */
	if (HAL_ADC_Init(&hadc3) != HAL_OK) {
	}

	/* ### - 2 - Start calibration ############################################ */
	if (HAL_ADCEx_Calibration_Start(&hadc3, ADC_CALIB_OFFSET, ADC_SINGLE_ENDED)
			!= HAL_OK) {
	}

	/*##-2- Configure ADC regular channel ######################################*/
	sConfig.SamplingTime = ADC_SAMPLETIME_64CYCLES_5; /* Sampling time (number of clock cycles unit) */
	sConfig.SingleDiff = ADC_SINGLE_ENDED; /* Single-ended input channel */
	sConfig.OffsetNumber = ADC_OFFSET_NONE; /* No offset subtraction */
	sConfig.Offset = 0; /* Parameter discarded because offset correction is disabled */

	sConfig.Channel = ADC_CHANNEL_0;
	sConfig.Rank = ADC_REGULAR_RANK_1;

	if (HAL_ADC_ConfigChannel(&hadc3, &sConfig) != HAL_OK) {

	}
	sConfig.Channel = ADC_CHANNEL_TEMPSENSOR; /* Sampled channel number */
	sConfig.Rank = ADC_REGULAR_RANK_2; /* Rank of sampled channel number ADCx_CHANNEL */
	if (HAL_ADC_ConfigChannel(&hadc3, &sConfig) != HAL_OK) {
		;
	}

	//HAL_ADC_Start(&hadc3);

}

/**
 * @brief DMA2D Initialization Function
 * @param None
 * @retval None
 */
static void MX_DMA2D_Init(void) {

	/* USER CODE BEGIN DMA2D_Init 0 */

	/* USER CODE END DMA2D_Init 0 */

	/* USER CODE BEGIN DMA2D_Init 1 */

	/* USER CODE END DMA2D_Init 1 */
	hdma2d.Instance = DMA2D;
	hdma2d.Init.Mode = DMA2D_M2M;
	hdma2d.Init.ColorMode = DMA2D_OUTPUT_RGB565;
	hdma2d.Init.OutputOffset = 0;
	hdma2d.LayerCfg[1].InputOffset = 0;
	hdma2d.LayerCfg[1].InputColorMode = DMA2D_INPUT_RGB565;
	hdma2d.LayerCfg[1].AlphaMode = DMA2D_NO_MODIF_ALPHA;
	hdma2d.LayerCfg[1].InputAlpha = 0;
	hdma2d.LayerCfg[1].AlphaInverted = DMA2D_REGULAR_ALPHA;
	hdma2d.LayerCfg[1].RedBlueSwap = DMA2D_RB_REGULAR;
	hdma2d.LayerCfg[1].ChromaSubSampling = DMA2D_NO_CSS;
	if (HAL_DMA2D_Init(&hdma2d) != HAL_OK) {
		Error_Handler();
	}
	if (HAL_DMA2D_ConfigLayer(&hdma2d, 1) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN DMA2D_Init 2 */

	/* USER CODE END DMA2D_Init 2 */

}

/**
 * @brief I2C1 Initialization Function
 * @param None
 * @retval None
 */
static void MX_I2C1_Init(void) {

	/* USER CODE BEGIN I2C1_Init 0 */

	/* USER CODE END I2C1_Init 0 */

	/* USER CODE BEGIN I2C1_Init 1 */

	/* USER CODE END I2C1_Init 1 */
	hi2c1.Instance = I2C1;
	hi2c1.Init.Timing = 0x107075B0;
	hi2c1.Init.OwnAddress1 = 0;
	hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
	hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
	hi2c1.Init.OwnAddress2 = 0;
	hi2c1.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
	hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
	hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
	if (HAL_I2C_Init(&hi2c1) != HAL_OK) {
		Error_Handler();
	}

	/** Configure Analogue filter
	 */
	if (HAL_I2CEx_ConfigAnalogFilter(&hi2c1, I2C_ANALOGFILTER_ENABLE)
			!= HAL_OK) {
		Error_Handler();
	}

	/** Configure Digital filter
	 */
	if (HAL_I2CEx_ConfigDigitalFilter(&hi2c1, 0) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN I2C1_Init 2 */

	/* USER CODE END I2C1_Init 2 */

}

/**
 * @brief LTDC Initialization Function
 * @param None
 * @retval None
 */
static void MX_LTDC_Init(void) {

	/* USER CODE BEGIN LTDC_Init 0 */

	/* USER CODE END LTDC_Init 0 */

	LTDC_LayerCfgTypeDef pLayerCfg = { 0 };
	LTDC_LayerCfgTypeDef pLayerCfg1 = { 0 };

	/* USER CODE BEGIN LTDC_Init 1 */

	/* USER CODE END LTDC_Init 1 */
	hltdc.Instance = LTDC;
	hltdc.Init.HSPolarity = LTDC_HSPOLARITY_AL;
	hltdc.Init.VSPolarity = LTDC_VSPOLARITY_AL;
	hltdc.Init.DEPolarity = LTDC_DEPOLARITY_AL;
	hltdc.Init.PCPolarity = LTDC_PCPOLARITY_IPC;
	hltdc.Init.HorizontalSync = 7;
	hltdc.Init.VerticalSync = 3;
	hltdc.Init.AccumulatedHBP = 14;
	hltdc.Init.AccumulatedVBP = 5;
	hltdc.Init.AccumulatedActiveW = 654;
	hltdc.Init.AccumulatedActiveH = 485;
	hltdc.Init.TotalWidth = 660;
	hltdc.Init.TotalHeigh = 487;
	hltdc.Init.Backcolor.Blue = 0;
	hltdc.Init.Backcolor.Green = 0;
	hltdc.Init.Backcolor.Red = 0;
	if (HAL_LTDC_Init(&hltdc) != HAL_OK) {
		Error_Handler();
	}
	pLayerCfg.WindowX0 = 0;
	pLayerCfg.WindowX1 = 0;
	pLayerCfg.WindowY0 = 0;
	pLayerCfg.WindowY1 = 0;
	pLayerCfg.PixelFormat = LTDC_PIXEL_FORMAT_ARGB8888;
	pLayerCfg.Alpha = 0;
	pLayerCfg.Alpha0 = 0;
	pLayerCfg.BlendingFactor1 = LTDC_BLENDING_FACTOR1_CA;
	pLayerCfg.BlendingFactor2 = LTDC_BLENDING_FACTOR2_CA;
	pLayerCfg.FBStartAdress = 0;
	pLayerCfg.ImageWidth = 0;
	pLayerCfg.ImageHeight = 0;
	pLayerCfg.Backcolor.Blue = 0;
	pLayerCfg.Backcolor.Green = 0;
	pLayerCfg.Backcolor.Red = 0;
	if (HAL_LTDC_ConfigLayer(&hltdc, &pLayerCfg, 0) != HAL_OK) {
		Error_Handler();
	}
	pLayerCfg1.WindowX0 = 0;
	pLayerCfg1.WindowX1 = 0;
	pLayerCfg1.WindowY0 = 0;
	pLayerCfg1.WindowY1 = 0;
	pLayerCfg1.PixelFormat = LTDC_PIXEL_FORMAT_ARGB8888;
	pLayerCfg1.Alpha = 0;
	pLayerCfg1.Alpha0 = 0;
	pLayerCfg1.BlendingFactor1 = LTDC_BLENDING_FACTOR1_CA;
	pLayerCfg1.BlendingFactor2 = LTDC_BLENDING_FACTOR2_CA;
	pLayerCfg1.FBStartAdress = 0;
	pLayerCfg1.ImageWidth = 0;
	pLayerCfg1.ImageHeight = 0;
	pLayerCfg1.Backcolor.Blue = 0;
	pLayerCfg1.Backcolor.Green = 0;
	pLayerCfg1.Backcolor.Red = 0;
	if (HAL_LTDC_ConfigLayer(&hltdc, &pLayerCfg1, 1) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN LTDC_Init 2 */

	/* USER CODE END LTDC_Init 2 */

}

/**
 * @brief RTC Initialization Function
 * @param None
 * @retval None
 */
static void MX_RTC_Init(void) {

	/* USER CODE BEGIN RTC_Init 0 */

	/* USER CODE END RTC_Init 0 */

	/* USER CODE BEGIN RTC_Init 1 */

	/* USER CODE END RTC_Init 1 */

	/** Initialize RTC Only
	 */
	hrtc.Instance = RTC;
	hrtc.Init.HourFormat = RTC_HOURFORMAT_24;
	hrtc.Init.AsynchPrediv = 0x7F;
	hrtc.Init.SynchPrediv = 0xFF;
	hrtc.Init.OutPut = RTC_OUTPUT_DISABLE;
	hrtc.Init.OutPutPolarity = RTC_OUTPUT_POLARITY_HIGH;
	hrtc.Init.OutPutType = RTC_OUTPUT_TYPE_OPENDRAIN;
	hrtc.Init.OutPutRemap = RTC_OUTPUT_REMAP_NONE;
	if (HAL_RTC_Init(&hrtc) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN RTC_Init 2 */

//  RTC_TimeTypeDef sTime = {0};
//  sTime.Hours = 0x10;
//  sTime.Minutes = 0x0;
//  sTime.Seconds = 0x0;
//  sTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
//  sTime.StoreOperation = RTC_STOREOPERATION_RESET;
//  if (HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BCD) != HAL_OK)
//  {
//    Error_Handler();
//  }
	/* USER CODE END RTC_Init 2 */

}

/**
 * @brief SPI5 Initialization Function
 * @param None
 * @retval None
 */
static void MX_SPI5_Init(void) {

	/* USER CODE BEGIN SPI5_Init 0 */

	/* USER CODE END SPI5_Init 0 */

	/* USER CODE BEGIN SPI5_Init 1 */

	/* USER CODE END SPI5_Init 1 */
	/* SPI5 parameter configuration*/
	hspi5.Instance = SPI5;
	hspi5.Init.Mode = SPI_MODE_MASTER;
	hspi5.Init.Direction = SPI_DIRECTION_2LINES;
	hspi5.Init.DataSize = SPI_DATASIZE_8BIT;
	hspi5.Init.CLKPolarity = SPI_POLARITY_LOW;
	hspi5.Init.CLKPhase = SPI_PHASE_2EDGE;
	hspi5.Init.NSS = SPI_NSS_SOFT;
	hspi5.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_64;
	hspi5.Init.FirstBit = SPI_FIRSTBIT_MSB;
	hspi5.Init.TIMode = SPI_TIMODE_DISABLE;
	hspi5.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
	hspi5.Init.CRCPolynomial = 0x7;
	hspi5.Init.NSSPMode = SPI_NSS_PULSE_ENABLE; //-------------------------
	hspi5.Init.NSSPolarity = SPI_NSS_POLARITY_LOW;
	hspi5.Init.FifoThreshold = SPI_FIFO_THRESHOLD_01DATA;
	hspi5.Init.TxCRCInitializationPattern =
			SPI_CRC_INITIALIZATION_ALL_ZERO_PATTERN;
	hspi5.Init.RxCRCInitializationPattern =
			SPI_CRC_INITIALIZATION_ALL_ZERO_PATTERN;
	hspi5.Init.MasterSSIdleness = SPI_MASTER_SS_IDLENESS_00CYCLE;
	hspi5.Init.MasterInterDataIdleness = SPI_MASTER_INTERDATA_IDLENESS_00CYCLE;
	hspi5.Init.MasterReceiverAutoSusp = SPI_MASTER_RX_AUTOSUSP_DISABLE;
	hspi5.Init.MasterKeepIOState = SPI_MASTER_KEEP_IO_STATE_DISABLE;
	hspi5.Init.IOSwap = SPI_IO_SWAP_DISABLE;
	if (HAL_SPI_Init(&hspi5) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN SPI5_Init 2 */

	/* USER CODE END SPI5_Init 2 */

}

/**
 * @brief SPI6 Initialization Function
 * @param None
 * @retval None
 */
static void MX_SPI6_Init(void) {

	/* USER CODE BEGIN SPI6_Init 0 */

	/* USER CODE END SPI6_Init 0 */

	/* USER CODE BEGIN SPI6_Init 1 */

	/* USER CODE END SPI6_Init 1 */
	/* SPI6 parameter configuration*/
	hspi6.Instance = SPI6;
	hspi6.Init.Mode = SPI_MODE_MASTER;
	hspi6.Init.Direction = SPI_DIRECTION_2LINES;
	hspi6.Init.DataSize = SPI_DATASIZE_8BIT;
	hspi6.Init.CLKPolarity = SPI_POLARITY_HIGH;
	hspi6.Init.CLKPhase = SPI_PHASE_2EDGE;
	hspi6.Init.NSS = SPI_NSS_SOFT;
	hspi6.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_64;
	hspi6.Init.FirstBit = SPI_FIRSTBIT_MSB;
	hspi6.Init.TIMode = SPI_TIMODE_DISABLE; //SPI_TIMODE_DISABLE;
	hspi6.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE; //SPI_CRCCALCULATION_ENABLE;//SPI_CRCCALCULATION_DISABLE;
	hspi6.Init.CRCPolynomial = 0x0;
	hspi6.Init.NSSPMode = SPI_NSS_PULSE_DISABLE;
	hspi6.Init.NSSPolarity = SPI_NSS_POLARITY_LOW;
	hspi6.Init.FifoThreshold = SPI_FIFO_THRESHOLD_01DATA;
	hspi6.Init.TxCRCInitializationPattern =
			SPI_CRC_INITIALIZATION_ALL_ZERO_PATTERN;
	hspi6.Init.RxCRCInitializationPattern =
			SPI_CRC_INITIALIZATION_ALL_ZERO_PATTERN;
	hspi6.Init.MasterSSIdleness = SPI_MASTER_SS_IDLENESS_00CYCLE;
	hspi6.Init.MasterInterDataIdleness = SPI_MASTER_SS_IDLENESS_00CYCLE;
	hspi6.Init.MasterReceiverAutoSusp = SPI_MASTER_RX_AUTOSUSP_DISABLE;
	hspi6.Init.MasterKeepIOState = SPI_MASTER_KEEP_IO_STATE_ENABLE; // SPI_MASTER_KEEP_IO_STATE_ENABLE
	hspi6.Init.IOSwap = SPI_IO_SWAP_DISABLE;
	if (HAL_SPI_Init(&hspi6) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN SPI6_Init 2 */

	/* USER CODE END SPI6_Init 2 */

}

/**
 * @brief TIM2 Initialization Function
 * @param None
 * @retval None
 */
static void MX_TIM2_Init(void) {

	/* USER CODE BEGIN TIM2_Init 0 */

	/* USER CODE END TIM2_Init 0 */

	TIM_Encoder_InitTypeDef sConfig = { 0 };
	TIM_MasterConfigTypeDef sMasterConfig = { 0 };

	/* USER CODE BEGIN TIM2_Init 1 */

	/* USER CODE END TIM2_Init 1 */
	htim2.Instance = TIM2;
	htim2.Init.Prescaler = 0;
	htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
	htim2.Init.Period = 4294967295;
	htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
	//sConfig.EncoderMode = TIM_ENCODERMODE_TI1;  //2채배
	sConfig.EncoderMode = TIM_ENCODERMODE_TI12;  //4채배
	sConfig.IC1Polarity = TIM_ICPOLARITY_RISING;
	sConfig.IC1Selection = TIM_ICSELECTION_DIRECTTI;
	sConfig.IC1Prescaler = TIM_ICPSC_DIV1;
	sConfig.IC1Filter = 0;
	sConfig.IC2Polarity = TIM_ICPOLARITY_RISING;
	sConfig.IC2Selection = TIM_ICSELECTION_DIRECTTI;
	sConfig.IC2Prescaler = TIM_ICPSC_DIV1;
	sConfig.IC2Filter = 0;
	if (HAL_TIM_Encoder_Init(&htim2, &sConfig) != HAL_OK) {
		Error_Handler();
	}
	sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
	sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
	if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig)
			!= HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN TIM2_Init 2 */

	/* USER CODE END TIM2_Init 2 */

}

/**
 * @brief TIM3 Initialization Function
 * @param None
 * @retval None
 */
static void MX_TIM3_Init(void) {

	/* USER CODE BEGIN TIM3_Init 0 */

	/* USER CODE END TIM3_Init 0 */

	TIM_Encoder_InitTypeDef sConfig = { 0 };
	TIM_MasterConfigTypeDef sMasterConfig = { 0 };

	/* USER CODE BEGIN TIM3_Init 1 */

	/* USER CODE END TIM3_Init 1 */
	htim3.Instance = TIM3;
	htim3.Init.Prescaler = 0;
	htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
	htim3.Init.Period = 65535;
	htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
	//sConfig.EncoderMode = TIM_ENCODERMODE_TI1;  //2채배
	sConfig.EncoderMode = TIM_ENCODERMODE_TI12;  //4채배
	sConfig.IC1Polarity = TIM_ICPOLARITY_RISING;
	sConfig.IC1Selection = TIM_ICSELECTION_DIRECTTI;
	sConfig.IC1Prescaler = TIM_ICPSC_DIV1;
	sConfig.IC1Filter = 0;
	sConfig.IC2Polarity = TIM_ICPOLARITY_RISING;
	sConfig.IC2Selection = TIM_ICSELECTION_DIRECTTI;
	sConfig.IC2Prescaler = TIM_ICPSC_DIV1;
	sConfig.IC2Filter = 0;
	if (HAL_TIM_Encoder_Init(&htim3, &sConfig) != HAL_OK) {
		Error_Handler();
	}
	sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
	sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
	if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig)
			!= HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN TIM3_Init 2 */

	/* USER CODE END TIM3_Init 2 */

}

/**
 * @brief TIM6 Initialization Function
 * @param None
 * @retval None
 */
static void MX_TIM6_Init(void) {

	/* USER CODE BEGIN TIM6_Init 0 */

	/* USER CODE END TIM6_Init 0 */

	TIM_MasterConfigTypeDef sMasterConfig = { 0 };

	/* USER CODE BEGIN TIM6_Init 1 */

	/* USER CODE END TIM6_Init 1 */
	htim6.Instance = TIM6;

	//TIM7->ARR = 48000;   // 204Mhz/(4+1) = 48Mhz   // htim7.Init.Prescaler = 4; 48000000 / 1000 = 48000  = 1ms
	//TIM7->ARR = 24000;   // 204Mhz/(9+1) = 24Mhz   // htim7.Init.Prescaler = 9; 24000000 / 1000 = 24000 =  1ms  = 48000 =  2ms
	htim6.Init.Prescaler = 4;
	htim6.Init.CounterMode = TIM_COUNTERMODE_UP;
	htim6.Init.Period = 48000;
	htim6.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
	if (HAL_TIM_Base_Init(&htim6) != HAL_OK) {
		Error_Handler();
	}
	sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
	sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
	if (HAL_TIMEx_MasterConfigSynchronization(&htim6, &sMasterConfig)
			!= HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN TIM6_Init 2 */

	/* USER CODE END TIM6_Init 2 */

}

/**
 * @brief TIM7 Initialization Function
 * @param None
 * @retval None
 */
/*
 static void MX_TIM7_Init(void)
 {

 TIM_MasterConfigTypeDef sMasterConfig = {0};

 htim7.Instance = TIM7;
 htim7.Init.Prescaler = 0;
 htim7.Init.CounterMode = TIM_COUNTERMODE_UP;
 htim7.Init.Period = 65535;
 htim7.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
 if (HAL_TIM_Base_Init(&htim7) != HAL_OK)
 {
 Error_Handler();
 }
 sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
 sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
 if (HAL_TIMEx_MasterConfigSynchronization(&htim7, &sMasterConfig) != HAL_OK)
 {
 Error_Handler();
 }


 }*/

static void MX_TIM7_Init(void) {

	/* USER CODE BEGIN TIM7_Init 0 */

	/* USER CODE END TIM7_Init 0 */

	TIM_MasterConfigTypeDef sMasterConfig = { 0 };

	/* USER CODE BEGIN TIM7_Init 1 */

	/* USER CODE END TIM7_Init 1 */
	htim7.Instance = TIM7;

	//TIM7->ARR = 48000;   // 204Mhz/(4+1) = 48Mhz   // htim7.Init.Prescaler = 2; 48000000 / 1000 = 48000  = 1ms
	//TIM7->ARR = 24000;   // 204Mhz/(9+1) = 24Mhz   // htim7.Init.Prescaler = 5; 24000000 / 1000 = 24000 =  1ms  = 48000 =  2ms

	//if (SYNC0TIME == 1000000)
		htim7.Init.Prescaler = 4;
	//else
	//	htim7.Init.Prescaler = 9;

	htim7.Init.CounterMode = TIM_COUNTERMODE_UP;
	//htim7.Init.Period = 1000-1;
	htim7.Init.Period = 48000;

	htim7.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
	if (HAL_TIM_Base_Init(&htim7) != HAL_OK) {
		Error_Handler();
	}
	sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
	sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
	if (HAL_TIMEx_MasterConfigSynchronization(&htim7, &sMasterConfig)
			!= HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN TIM7_Init 2 */

	/* USER CODE END TIM7_Init 2 */

}

/**
 * @brief TIM13 Initialization Function
 * @param None
 * @retval None
 */
static void MX_TIM13_Init(void) {

	/* USER CODE BEGIN TIM13_Init 0 */

	/* USER CODE END TIM13_Init 0 */

	/* USER CODE BEGIN TIM13_Init 1 */

	/* USER CODE END TIM13_Init 1 */
	htim13.Instance = TIM13;
	htim13.Init.Prescaler = 0;
	htim13.Init.CounterMode = TIM_COUNTERMODE_UP;
	htim13.Init.Period = 65535;
	htim13.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	htim13.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
	if (HAL_TIM_Base_Init(&htim13) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN TIM13_Init 2 */

	/* USER CODE END TIM13_Init 2 */

}

/**
 * @brief TIM14 Initialization Function
 * @param None
 * @retval None
 */
static void MX_TIM14_Init(void) {

	/* USER CODE BEGIN TIM14_Init 0 */

	/* USER CODE END TIM14_Init 0 */

	/* USER CODE BEGIN TIM14_Init 1 */

	/* USER CODE END TIM14_Init 1 */
	htim14.Instance = TIM14;
	htim14.Init.Prescaler = 0;
	htim14.Init.CounterMode = TIM_COUNTERMODE_UP;
	htim14.Init.Period = 65535;
	htim14.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	htim14.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
	if (HAL_TIM_Base_Init(&htim14) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN TIM14_Init 2 */

	/* USER CODE END TIM14_Init 2 */

}

/**
 * @brief USART1 Initialization Function
 * @param None
 * @retval None
 */
static void MX_USART1_UART_Init(void) {

	/* USER CODE BEGIN USART1_Init 0 */

	/* USER CODE END USART1_Init 0 */

	/* USER CODE BEGIN USART1_Init 1 */

	/* USER CODE END USART1_Init 1 */
	huart1.Instance = USART1;
	huart1.Init.BaudRate = 115200;
	huart1.Init.WordLength = UART_WORDLENGTH_8B;
	huart1.Init.StopBits = UART_STOPBITS_1;
	huart1.Init.Parity = UART_PARITY_NONE;
	huart1.Init.Mode = UART_MODE_TX_RX;
	huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart1.Init.OverSampling = UART_OVERSAMPLING_16;
	huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
	huart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
	huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
	if (HAL_UART_Init(&huart1) != HAL_OK) {
		Error_Handler();
	}
	if (HAL_UARTEx_SetTxFifoThreshold(&huart1, UART_TXFIFO_THRESHOLD_1_8)
			!= HAL_OK) {
		Error_Handler();
	}
	if (HAL_UARTEx_SetRxFifoThreshold(&huart1, UART_RXFIFO_THRESHOLD_1_8)
			!= HAL_OK) {
		Error_Handler();
	}
	if (HAL_UARTEx_DisableFifoMode(&huart1) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN USART1_Init 2 */

	/* USER CODE END USART1_Init 2 */

}
static void MX_USART2_UART_Init(void) {

	/* USER CODE BEGIN USART1_Init 0 */

	/* USER CODE END USART1_Init 0 */

	/* USER CODE BEGIN USART1_Init 1 */

	/* USER CODE END USART1_Init 1 */
	huart2.Instance = USART2;
	huart2.Init.BaudRate = 9600;
	huart2.Init.WordLength = UART_WORDLENGTH_8B;
	huart2.Init.StopBits = UART_STOPBITS_1;
	huart2.Init.Parity = UART_PARITY_NONE;
	huart2.Init.Mode = UART_MODE_TX_RX;
	huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart2.Init.OverSampling = UART_OVERSAMPLING_16;
	huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
	huart2.Init.ClockPrescaler = UART_PRESCALER_DIV1;
	huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
	if (HAL_UART_Init(&huart2) != HAL_OK) {
		Error_Handler();
	}
	if (HAL_UARTEx_SetTxFifoThreshold(&huart2, UART_TXFIFO_THRESHOLD_1_8)
			!= HAL_OK) {
		Error_Handler();
	}
	if (HAL_UARTEx_SetRxFifoThreshold(&huart2, UART_RXFIFO_THRESHOLD_1_8)
			!= HAL_OK) {
		Error_Handler();
	}
	if (HAL_UARTEx_DisableFifoMode(&huart2) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN USART1_Init 2 */

	/* USER CODE END USART1_Init 2 */

}

/**
 * @brief USART3 Initialization Function
 * @param None
 * @retval None
 */
static void MX_USART3_UART_Init(void) {

	/* USER CODE BEGIN USART3_Init 0 */

	/* USER CODE END USART3_Init 0 */

	/* USER CODE BEGIN USART3_Init 1 */

	/* USER CODE END USART3_Init 1 */
	huart3.Instance = USART3;
	huart3.Init.BaudRate = 115200;
	huart3.Init.WordLength = UART_WORDLENGTH_8B;
	huart3.Init.StopBits = UART_STOPBITS_1;
	huart3.Init.Parity = UART_PARITY_NONE;
	huart3.Init.Mode = UART_MODE_TX_RX;
	huart3.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart3.Init.OverSampling = UART_OVERSAMPLING_16;
	huart3.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
	huart3.Init.ClockPrescaler = UART_PRESCALER_DIV1;
	huart3.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
	if (HAL_UART_Init(&huart3) != HAL_OK) {
		Error_Handler();
	}
	if (HAL_UARTEx_SetTxFifoThreshold(&huart3, UART_TXFIFO_THRESHOLD_1_8)
			!= HAL_OK) {
		Error_Handler();
	}
	if (HAL_UARTEx_SetRxFifoThreshold(&huart3, UART_RXFIFO_THRESHOLD_1_8)
			!= HAL_OK) {
		Error_Handler();
	}
	if (HAL_UARTEx_DisableFifoMode(&huart3) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN USART3_Init 2 */

	/* USER CODE END USART3_Init 2 */

}

/**
 * @brief GPIO Initialization Function
 * @param None
 * @retval None
 */
static void MX_GPIO_Init(void) {
	GPIO_InitTypeDef GPIO_InitStruct = { 0 };
	/* USER CODE BEGIN MX_GPIO_Init_1 */
	/* USER CODE END MX_GPIO_Init_1 */

	/* GPIO Ports Clock Enable */
	__HAL_RCC_GPIOC_CLK_ENABLE();
	__HAL_RCC_GPIOI_CLK_ENABLE();
	__HAL_RCC_GPIOF_CLK_ENABLE();
	__HAL_RCC_GPIOH_CLK_ENABLE();
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();
	__HAL_RCC_GPIOG_CLK_ENABLE();
	__HAL_RCC_GPIOE_CLK_ENABLE();
	__HAL_RCC_GPIOD_CLK_ENABLE();

	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13 | GPIO_PIN_3, GPIO_PIN_RESET);

	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(GPIOF, GPIO_PIN_7, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOI, GPIO_PIN_3, GPIO_PIN_RESET); //GPIO_PIN_SET

	HAL_GPIO_WritePin(GPIOF, GPIO_PIN_6, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9 | GPIO_PIN_10, GPIO_PIN_SET);

	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10 | GPIO_PIN_4 | GPIO_PIN_9, GPIO_PIN_RESET);
	WIFI_RST_On();

	/*Configure GPIO pins : PC13 PC3 */
	GPIO_InitStruct.Pin = GPIO_PIN_13 | GPIO_PIN_3;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

	/*Configure GPIO pin : PF7 */
	GPIO_InitStruct.Pin = GPIO_PIN_6 | GPIO_PIN_7;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

	/*Configure GPIO pins : PB10 PB4 PB9 */
	GPIO_InitStruct.Pin = GPIO_PIN_10 | GPIO_PIN_4 | GPIO_PIN_9;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

	/*Configure GPIO pin : PD3 */
	GPIO_InitStruct.Pin = GPIO_PIN_3;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

	GPIO_InitStruct.Pin = GPIO_PIN_8;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

	GPIO_InitStruct.Pin = GPIO_PIN_13;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

	GPIO_InitStruct.Pin = GPIO_PIN_2;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

	/*Configure GPIO pin : PI3 */  //IO RESET CONTROL
	GPIO_InitStruct.Pin = GPIO_PIN_3;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	HAL_GPIO_Init(GPIOI, &GPIO_InitStruct);

	GPIO_InitStruct.Pin = GPIO_PIN_12;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOG, &GPIO_InitStruct);

	GPIO_InitStruct.Pin = GPIO_PIN_3;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(GPIOH, &GPIO_InitStruct);

	GPIO_InitStruct.Pin = GPIO_PIN_2;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOH, &GPIO_InitStruct);

	GPIO_InitStruct.Pin = GPIO_PIN_3 | GPIO_PIN_4;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

	/* USER CODE BEGIN MX_GPIO_Init_2 */
	/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/* MPU Configuration */

void MPU_Config(void) {

	MPU_Region_InitTypeDef MPU_InitStruct = { 0 };

	/* Disables the MPU */
	HAL_MPU_Disable();

	/** Initializes and configures the Region and the memory to be protected
	 */
	MPU_InitStruct.Enable = MPU_REGION_ENABLE;
	MPU_InitStruct.Number = MPU_REGION_NUMBER0;
	MPU_InitStruct.BaseAddress = 0x0;
	MPU_InitStruct.Size = MPU_REGION_SIZE_4GB;
	MPU_InitStruct.SubRegionDisable = 0x87;
	MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL0;
	MPU_InitStruct.AccessPermission = MPU_REGION_NO_ACCESS;
	MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_DISABLE;
	MPU_InitStruct.IsShareable = MPU_ACCESS_SHAREABLE;
	MPU_InitStruct.IsCacheable = MPU_ACCESS_NOT_CACHEABLE;
	MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE;

	HAL_MPU_ConfigRegion(&MPU_InitStruct);

	/** Initializes and configures the Region and the memory to be protected*/ //RAM D2
	MPU_InitStruct.Number = MPU_REGION_NUMBER1;
	MPU_InitStruct.BaseAddress = 0x30020000;
	MPU_InitStruct.Size = MPU_REGION_SIZE_512KB;   //MPU_REGION_SIZE_128KB;
	MPU_InitStruct.SubRegionDisable = 0x0;
	MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL1;
	MPU_InitStruct.AccessPermission = MPU_REGION_FULL_ACCESS;
	MPU_InitStruct.IsShareable = MPU_ACCESS_NOT_SHAREABLE;
	MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE;

	HAL_MPU_ConfigRegion(&MPU_InitStruct);

	/** Initializes and configures the Region and the memory to be protected	  */
	MPU_InitStruct.Number = MPU_REGION_NUMBER2;
	MPU_InitStruct.BaseAddress = 0x30040000;
	MPU_InitStruct.Size = MPU_REGION_SIZE_256KB;
	MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL0;
	MPU_InitStruct.IsShareable = MPU_ACCESS_SHAREABLE;
	MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE; //MPU_ACCESS_BUFFERABLE;

	HAL_MPU_ConfigRegion(&MPU_InitStruct);

	/* Configure the MPU attributes as WT for SDRAM */
	MPU_InitStruct.Enable = MPU_REGION_ENABLE;
	MPU_InitStruct.BaseAddress = 0xD0000000;
	MPU_InitStruct.Size = MPU_REGION_SIZE_64MB;   //MPU_REGION_SIZE_32MB;
	MPU_InitStruct.AccessPermission = MPU_REGION_FULL_ACCESS;
	MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE;
	MPU_InitStruct.IsCacheable = MPU_ACCESS_CACHEABLE;
	MPU_InitStruct.IsShareable = MPU_ACCESS_NOT_SHAREABLE;
	MPU_InitStruct.Number = MPU_REGION_NUMBER1;
	MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL0;
	MPU_InitStruct.SubRegionDisable = 0x00;
	MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_ENABLE;

	HAL_MPU_ConfigRegion(&MPU_InitStruct);

	/// Enable the MPU for W5300
	MPU_InitStruct.Enable = MPU_REGION_ENABLE;
	MPU_InitStruct.BaseAddress = 0x60000000;
	MPU_InitStruct.Size = MPU_REGION_SIZE_512MB;   //MPU_REGION_SIZE_1MB;
	MPU_InitStruct.AccessPermission = MPU_REGION_FULL_ACCESS;
	MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL0;
	MPU_InitStruct.IsCacheable = MPU_ACCESS_NOT_CACHEABLE;
	MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE; //MPU_ACCESS_BUFFERABLE;
	MPU_InitStruct.IsShareable = MPU_ACCESS_NOT_SHAREABLE;
	MPU_InitStruct.Number = MPU_REGION_NUMBER0;
	MPU_InitStruct.SubRegionDisable = 0x00;
	MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_ENABLE;
	HAL_MPU_ConfigRegion(&MPU_InitStruct);

	/* Enables the MPU */
	HAL_MPU_Enable(MPU_PRIVILEGED_DEFAULT);
}

/**
 * @brief  This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler(void) {
	/* USER CODE BEGIN Error_Handler_Debug */
	/* User can add his own implementation to report the HAL error return state */
	__disable_irq();
	while (1) {
	}
	/* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

