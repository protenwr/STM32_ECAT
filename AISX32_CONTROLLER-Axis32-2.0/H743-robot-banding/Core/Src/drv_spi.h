#define SPI_SPEED_1MHZ						1
#define SPI_SPEED_4MHZ						2
#define SPI_SPEED_500KHZ					10
#define SPI_SPEED_MAX					    0xFF

#define _SPI_MODE0                          0
#define _SPI_MODE1                          1
#define _SPI_MODE2                          2
#define _SPI_MODE3                          3



#ifdef _SPI5_ENABLE
//----------------------------------------------------------------
void SPI5_Init(void);
unsigned char SPI5_WriteReadByte(unsigned char Data);
unsigned char SPI5_ReadByte(void);
void SPI5_SetSpeed(unsigned int SpiSpeed);
void SPI5_WriteByte(unsigned char Data);
#endif //_SPI5_ENABLE

#ifdef _SPI6_ENABLE
//----------------------------------------------------------------
void SPI6_Init(void);
unsigned char SPI6_WriteReadByte(unsigned char Data);
unsigned char SPI6_ReadByte(void);
void SPI6_SetSpeed(unsigned int SpiSpeed);
void SPI6_WriteByte(unsigned char Data);
#endif //_SPI5_ENABLE

