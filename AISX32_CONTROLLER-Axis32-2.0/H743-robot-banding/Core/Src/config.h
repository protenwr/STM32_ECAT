#include "stm32h7xx_hal.h"


#define BIT0						0x01
#define BIT1						0x02
#define BIT2						0x04
#define BIT3						0x08
#define BIT4						0x10
#define BIT5						0x20
#define BIT6						0x40
#define BIT7						0x80
#define BIT8						0x0100
#define BIT9						0x0200
#define BIT10						0x0400
#define BIT11						0x0800
#define BIT12						0x1000
#define BIT13						0x2000
#define BIT14						0x4000
#define BIT15						0x8000

#define BIT16						0x00010000
#define BIT17						0x00020000
#define BIT18						0x00040000
#define BIT19						0x00080000
#define BIT20						0x00100000
#define BIT21						0x00200000
#define BIT22						0x00400000
#define BIT23						0x00800000
#define BIT24						0x01000000
#define BIT25						0x02000000
#define BIT26						0x04000000
#define BIT27						0x08000000
#define BIT28				  		0x10000000
#define BIT29						0x20000000
#define BIT30						0x40000000
#define BIT31						0x80000000

#define GPIO_S_NUMBER           	(16U)
#define sbi(port, bit)				port->BSRR = (bit)
#define cbi(port, bit)				port->BSRR = (bit<<GPIO_S_NUMBER)

#define FAT_DRIVER_SD				"0:"
#define FAT_DRIVER_USB				"0:" //"1:"

#define DebugPrint                  printf




/*
//------------------------------------------------------------------------------
#define LCD_FRAME_BUFFER_LAYER0                  (LCD_FRAME_BUFFER+0x130000)
#define LCD_FRAME_BUFFER_LAYER1                  LCD_FRAME_BUFFER
#define CONVERTED_FRAME_BUFFER                   (LCD_FRAME_BUFFER+0x260000)

#define LCD_FRAME_BUFFER_LAYER0                  (LCD_FRAME_BUFFER+(LCD_WIDTH*LCD_HEIGHT*_PIXEL_OFFSET))
#define LCD_FRAME_BUFFER_LAYER1                  LCD_FRAME_BUFFER
*/


/*/
//------------------------------------------------------------------------------
#define LCD_FRAME_BUFFER_LAYER0                  (LCD_FRAME_BUFFER+0x130000)
#define LCD_FRAME_BUFFER_LAYER1                  LCD_FRAME_BUFFER
#define CONVERTED_FRAME_BUFFER                   (LCD_FRAME_BUFFER+0x260000)

#define LCD_FRAME_BUFFER_LAYER0                  (LCD_FRAME_BUFFER+(LCD_WIDTH*LCD_HEIGHT*_PIXEL_OFFSET))
#define LCD_FRAME_BUFFER_LAYER1                  LCD_FRAME_BUFFER
*/

//#define LCD_FRAME_BUFFER_LAYER0                  (LCD_FRAME_BUFFER+0x130000)
//#define LCD_FRAME_BUFFER_LAYER1                  LCD_FRAME_BUFFER
//#define CONVERTED_FRAME_BUFFER                   (LCD_FRAME_BUFFER+0x260000)

//#define LCD_FRAME_BUFFER_LAYER0                  (LCD_FRAME_BUFFER+(LCD_WIDTH*LCD_HEIGHT*_PIXEL_OFFSET))
//#define LCD_FRAME_BUFFER_LAYER1                  LCD_FRAME_BUFFER
#define Delay(x)								HAL_Delay(x)


// S25FL164K   64MBIT == 8MBYTE            //1 Meg Bits x 16 Bits x 4 Banks (64-MBIT) SYNCHRONOUS DYNAMIC RAM     >   (8MBYTE) = 최대 0x7A1200
#define LCD_FRAME_BUFFER_LAYER0          (LCD_FRAME_BUFFER)           // 0x000000 - 0x180000  = 0x180000 (1572864)     (1024*768)*2 BYTE    칼라는16비트이다
//#define LCD_FRAME_BUFFER_LAYER1          (LCD_FRAME_BUFFER+0x180000)  // 0x180000 - 0x300000  = 0x180000 (1572864)     (1024*768)*2 BYTE    칼라는16비트이다

#define STEP_POSITION          (LCD_FRAME_BUFFER+0x180000)  // 0x180000 - 0x300000  = 0x180000 (1572864)

#define HFONT12_BUFFER                   (LCD_FRAME_BUFFER+0x300000)  // 0x300000 -  0x350000  = 0x50000 (327680)
#define HFONT16_BUFFER                   (LCD_FRAME_BUFFER+0x350000)  // 0x350000 -  0x3A0000  = 0x50000 (327680)
#define HFONT24_BUFFER                   (LCD_FRAME_BUFFER+0x3A0000)  // 0x3A0000 -  0x450000  = 0xB0000 (720896)

//#define MESSAGE_BUFFER                   (LCD_FRAME_BUFFER+0x450000)  // 0x450000 -  0x520000  = 0xD0000 (851968)
//#define MESSAGE_BUFFER1                  (LCD_FRAME_BUFFER+0x520000)  // 0x520000 -  0x5D0000  = 0xB0000 (720896)

#define MESSAGE_BUFFER                   (LCD_FRAME_BUFFER+0x450000)  // 0x450000 -  0x689C40  = 0x239C40 (2333760)
//#define MESSAGE_BUFFER1                  (LCD_FRAME_BUFFER+0x689C40)  // 0x540000 -  0x5D0000  = 0x90000 (589824)
#define MESSAGE_BUFFER1                  (LCD_FRAME_BUFFER+0x689C40)  // 0x689C40 -  0x719C40  = 0x90000 (589824)


//#define FILE_NAME_BUFFER                (LCD_FRAME_BUFFER+0x5D0000)    // 0x5D0000 - 0x5D9C40  = 0x9C40 (40000)     //1000 * 40 = 40000      //1000개파일  //파일명기장은 최대40문자로한다
#define FILE_NAME_BUFFER                (LCD_FRAME_BUFFER+0x719C40)    // 0x719C40 - 0x723880  = 0x9C40 (40000)     //1000 * 40 = 40000      //1000개파일  //파일명기장은 최대40문자로한다

//#define GRAPHIC_PHOTO                   (LCD_FRAME_BUFFER+0x5D9C40)    // 0x5D9C40 - 0x689C40  = B0000 (720896)
//#define LOGO_PHOTO                      (LCD_FRAME_BUFFER+0x689C40)    // 0x689C40 - 0x7A1200 = 1175C0 (1144256)

//#define UART_BUFFER                      (LCD_FRAME_BUFFER+0x723880)





//#define BACKUP_FILE_NO_DATA ((volatile int *)(0x40024000))
//#define BACKUP_SETUP_COUNT ((volatile int *)(0x40024000 + (1*4)))
//#define BACKUP_WORK_COUNT ((volatile int *)(0x40024000 + (82*4)))
//#define BACKUP_FILE_OUT_NIMBER ((volatile int *)(0x40024000 + ((82*2)+4)))
//#define BACKUP_LANGUAGE ((int *)(0x40024000 + ((82*2)+8)))

#define BACKUP_FILE_NO_DATA 	0
#define BACKUP_SETUP_COUNT 		1
#define BACKUP_WORK_COUNT 		82
#define BACKUP_FILE_OUT_NIMBER 	83
#define BACKUP_LANGUAGE 		84
#define PARAMETER_PASS_WORD		85
#define PROGRAM_PASS_WORD 		86

//Switch Driver
#define SW1_PORT         GPIOA
#define SW1_BIT            BIT8
#define GetSw1()            !HAL_GPIO_ReadPin(SW1_PORT, SW1_BIT)

#define SW2_PORT         GPIOH
#define SW2_BIT            BIT3
#define GetSw2()            !HAL_GPIO_ReadPin(SW2_PORT, SW2_BIT)


#define ENC_FILTER              				6
#define MAX_COUNT               				0xFFFFFFFF
#define MAX_COUNT2               				(65535)
#define ENCODER_TIM_PERIOD      				(MAX_COUNT*1)

#define ENCODER1_TIM                             TIM2
#define GetEncoderValue1()           			(ENCODER1_TIM->CNT)

#define ENCODER2_TIM                             TIM3
#define GetEncoderValue2()           			(ENCODER2_TIM->CNT)



#define Led1Toggle()							(GPIOC->ODR ^= GPIO_PIN_13)
#define LED_PORT					GPIOC
#define LED_BIT						BIT13
#define Led1On()					cbi(LED_PORT, LED_BIT)
#define Led1Off()					sbi(LED_PORT, LED_BIT)
//------------------------------------------------------------------------------


#define LCD_BACK_LIGHT_PORT			GPIOF
#define LCD_BACK_LIGHT_BIT			GPIO_PIN_7

#define LcdBackLightOff()					HAL_GPIO_WritePin(LCD_BACK_LIGHT_PORT, LCD_BACK_LIGHT_BIT, GPIO_PIN_RESET)
#define LcdBackLightOn()					HAL_GPIO_WritePin(LCD_BACK_LIGHT_PORT, LCD_BACK_LIGHT_BIT, GPIO_PIN_SET)

#define IoControlOff()				    cbi(GPIOI, BIT3)
#define IoControlOOn()				sbi(GPIOI, BIT3)

/*
define LCD_BACK_LIGHT_PORT			GPIOF
#define LCD_BACK_LIGHT_BIT			BIT7

#define LcdBackLightInit()		        __GPIOF_CLK_ENABLE();\
                                        GPIO_InitStructure.Pin     = LCD_BACK_LIGHT_BIT;\
                                        GPIO_InitStructure.Mode    = GPIO_MODE_OUTPUT_PP;\
                                        GPIO_InitStructure.Pull    = GPIO_NOPULL;\
                                        GPIO_InitStructure.Speed   = GPIO_SPEED_FAST;\
                                        HAL_GPIO_Init(LCD_BACK_LIGHT_PORT, &GPIO_InitStructure);\

#define LcdBackLightOff()				HAL_GPIO_WritePin(LCD_BACK_LIGHT_PORT, LCD_BACK_LIGHT_BIT, GPIO_PIN_RESET)
#define LcdBackLightOn()				HAL_GPIO_WritePin(LCD_BACK_LIGHT_PORT, LCD_BACK_LIGHT_BIT, GPIO_PIN_SET)

#define LcdBackLightToggle()         HAL_GPIO_TogglePin(LCD_BACK_LIGHT_PORT, LCD_BACK_LIGHT_BIT);
*/


#define _SPI6_ENABLE					1
//-----------------------------------------------------------------------------
// TOUCH HAL
#define S25_CS_PORT						GPIOB
#define S25_CS_BIT						BIT9
//#define S25_HOLD_PORT					GPIOG
//#define S25_HOLD_BIT					BIT3
#define S25_CS_INIT()
#define S25_CS_L()						cbi(S25_CS_PORT, S25_CS_BIT)//HAL_GPIO_WritePin(S25_CS_PORT, S25_CS_BIT, GPIO_PIN_RESET)
#define S25_CS_H()						sbi(S25_CS_PORT, S25_CS_BIT)//HAL_GPIO_WritePin(S25_CS_PORT, S25_CS_BIT, GPIO_PIN_SET)

// S25 ?÷?????? 2
#define S25_CS_PORT						GPIOB
#define S25_CS_BIT2						BIT10
//#define S25_HOLD_PORT2
//#define S25_HOLD_BIT2
//#define S25_CS_INIT2()
#define S25_CS_L2()						cbi(S25_CS_PORT, S25_CS_BIT2)
#define S25_CS_H2()						sbi(S25_CS_PORT, S25_CS_BIT2)


#define S25_CS3_PORT					GPIOF
#define S25_CS_BIT3						BIT6

#define S25_CS_L3()						cbi(S25_CS3_PORT, S25_CS_BIT3)
#define S25_CS_H3()						sbi(S25_CS3_PORT, S25_CS_BIT3)


#define S25_SpiInit()					SPI6_Init();
#define S25_SendByte					SPI6_WriteReadByte
//-----------------------------------------------------------------------------


#define _SPI5_ENABLE					1


//-----------------------------------------------------------------------------
// TOUCH HAL

//#define TOUCH_CS_PORT                           GPIOBD
//#define TOUCH_CS_BIT                            BIT13

#define TOUCH_CS_PORT                           GPIOB
#define TOUCH_CS_BIT                            BIT4

#define TOUCH_INT_PORT					GPIOE
#define TOUCH_INT_BIT					BIT2


#define AR1020_CS_INIT()
#define AR1020_INT_INIT()


//#define AR1020_CS_LOW()					cbi(TOUCH_CS_PORT, TOUCH_CS_BIT)//HAL_GPIO_WritePin(TOUCH_CS_PORT, TOUCH_CS_BIT, GPIO_PIN_RESET)
//#define AR1020_CS_HIGH()				sbi(TOUCH_CS_PORT, TOUCH_CS_BIT)//HAL_GPIO_WritePin(TOUCH_CS_PORT, TOUCH_CS_BIT, GPIO_PIN_SET)
#define AR1020_CS_LOW()					HAL_GPIO_WritePin(TOUCH_CS_PORT, TOUCH_CS_BIT, GPIO_PIN_RESET)
#define AR1020_CS_HIGH()				HAL_GPIO_WritePin(TOUCH_CS_PORT, TOUCH_CS_BIT, GPIO_PIN_SET)
#define AR1020_GET_INT()				1//!(HAL_GPIO_ReadPin(TOUCH_INT_PORT, TOUCH_INT_BIT))

#define AR1020_SpiInit()				//SPI5_Init()
#define AR1020_SendByte(x)				SPI5_WriteReadByte(x)
//-----------------------------------------------------------------------------

extern void EtherCatReadTest(unsigned char *buf, unsigned int size);



//-----------------------------------------------------------------------------
#define W5300_BANK_ADDR                 ((uint32_t)0x68000000)

//#define W5300_BANK_ADDR                 ((uint32_t)0x64000000)
//#define W5300_DATA_ADDR                 (*(unsigned short *) (W5300_BANK_ADDR))
//#define _W5300_DATA(p)                  (*(unsigned short *) (W5300_BANK_ADDR+p))
                                        

#define _W5300_DATA(p)                  (*(volatile unsigned short*) (W5300_BANK_ADDR + (p<<1)))
//#define _W5300_DATA(p)                  (*(volatile unsigned short*) (W5300_BANK_ADDR + (p<<2)))
                                        
#define W5300_RST_PORT					GPIOH
#define W5300_RST_BIT					BIT2

#define IINCHIP_RSToff()				HAL_GPIO_WritePin(W5300_RST_PORT, W5300_RST_BIT, GPIO_PIN_RESET)
#define IINCHIP_RSTon()					HAL_GPIO_WritePin(W5300_RST_PORT, W5300_RST_BIT, GPIO_PIN_SET)


#define W5300_IO_INIT()					//__GPIOH_CLK_ENABLE();\
                                        GPIO_InitStructure.Pin     = W5300_RST_BIT;\
                                        GPIO_InitStructure.Mode    = GPIO_MODE_OUTPUT_PP;\
                                        GPIO_InitStructure.Pull    = GPIO_NOPULL;\
                                        GPIO_InitStructure.Speed   = GPIO_SPEED_FAST;\
                                        HAL_GPIO_Init(GPIOH, &GPIO_InitStructure);
//-----------------------------------------------------------------------------
                                        
                                        
#define DIO_BANK_ADDR                   ((uint32_t)0x60000000)
#define _DIO_DATA(p)                  (*(volatile unsigned short*) (DIO_BANK_ADDR + (p<<1)))

#define STEPPING_BANK_ADDR                 ((uint32_t)0x64000000)
#define _STEPPING_DATA(p)                  (*(volatile unsigned short*) (STEPPING_BANK_ADDR + (p<<1)))

#define DIO_BANK_ADDR2                  ((uint32_t)0x64000000)
#define _DIO_DATA2(p)                  (*(volatile unsigned short*) (DIO_BANK_ADDR2 + (p<<1)))


#define RS485_DIR_PORT				GPIOC
#define RS485_DIR_BIT				GPIO_PIN_3

#define RS485_RxEnable()			HAL_GPIO_WritePin(RS485_DIR_PORT, RS485_DIR_BIT, GPIO_PIN_RESET)
#define RS485_TxEnable()			HAL_GPIO_WritePin(RS485_DIR_PORT, RS485_DIR_BIT, GPIO_PIN_SET)



#define WIFI_RST_PORT				GPIOE
#define WIFI_RST_BIT				GPIO_PIN_3

#define WIFI_RST_On()				HAL_GPIO_WritePin(WIFI_RST_PORT, WIFI_RST_BIT, GPIO_PIN_SET)
#define WIFI_RST_Off()				HAL_GPIO_WritePin(WIFI_RST_PORT, WIFI_RST_BIT, GPIO_PIN_RESET)
#define WIFI_Reset()				WIFI_RST_Off();HAL_Delay(200);WIFI_RST_On()










