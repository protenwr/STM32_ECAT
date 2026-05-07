#include "drv_spi.h"
#include "config.h"


extern SPI_HandleTypeDef hspi5;
extern SPI_HandleTypeDef hspi6;



#if _SPI5_ENABLE
#define SPIx_TIMEOUT_MAX                      0xffff//((uint32_t)0x1000)

void SPI5_SetMode(int Mode)
{
	switch(Mode)
	{
		case _SPI_MODE0:
            hspi5.Init.CLKPhase       = SPI_PHASE_2EDGE;
            hspi5.Init.CLKPolarity    = SPI_POLARITY_LOW;
            //HAL_SPI_Init(&SpiHandle);
			break;
            
		case _SPI_MODE1:
            hspi5.Init.CLKPhase       = SPI_PHASE_2EDGE;
            hspi5.Init.CLKPolarity    = SPI_POLARITY_HIGH;
            //HAL_SPI_Init(&SpiHandle);
			break;

		case _SPI_MODE2:

			break;

		case _SPI_MODE3:

			break;            
	}
}

void SPI5_Init(void)
{
 
}



unsigned char SPI5_WriteReadByte(unsigned char Data)
{

  uint8_t receivedbyte = 0;
  
  /* Send a Byte through the SPI peripheral */
  /* Read byte from the SPI bus */
  if(HAL_SPI_TransmitReceive(&hspi5, (uint8_t*) &Data, (uint8_t*) &receivedbyte, 1, SPIx_TIMEOUT_MAX) != HAL_OK)
  //if(HAL_SPI_TransmitReceive(&hspi5, (uint8_t*) &Data, (uint8_t*) &receivedbyte, 1, 100) != HAL_OK)
  {
    //SPIx_Error();
  }
  
  return receivedbyte;
}




#endif //_SPI0_ENABLE




#if _SPI6_ENABLE
#define SPIx_TIMEOUT_MAX                      ((uint32_t)0x5000)

void SPI6_SetMode(int Mode)
{
	switch(Mode)
	{
		case _SPI_MODE0:
            hspi6.Init.CLKPhase       = SPI_PHASE_2EDGE;
            hspi6.Init.CLKPolarity    = SPI_POLARITY_LOW;
            //HAL_SPI_Init(&SpiHandle);
			break;
            
		case _SPI_MODE1:
            hspi6.Init.CLKPhase       = SPI_PHASE_2EDGE;
            hspi6.Init.CLKPolarity    = SPI_POLARITY_HIGH;
            //HAL_SPI_Init(&SpiHandle);
			break;

		case _SPI_MODE2:

			break;

		case _SPI_MODE3:

			break;            
	}
}

void SPI6_Init(void)
{

}




unsigned char SPI6_WriteReadByte(unsigned char Data)
{

  uint8_t receivedbyte = 0;
  
  /* Send a Byte through the SPI peripheral */
  /* Read byte from the SPI bus */
  if(HAL_SPI_TransmitReceive(&hspi6, (uint8_t*) &Data, (uint8_t*) &receivedbyte, 1, SPIx_TIMEOUT_MAX) != HAL_OK)
  {
    //SPIx_Error();
  }
  
  return receivedbyte;
}




#endif //_SPI6_ENABLE
