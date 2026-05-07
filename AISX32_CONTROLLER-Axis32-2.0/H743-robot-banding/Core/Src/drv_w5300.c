#include "drv_w5300.h"


extern SRAM_HandleTypeDef hsram3;
#define W5300_hsram				hsram3

void InitFMC_W5300(void)
{
	FMC_NORSRAM_TimingTypeDef Timing = {0};
	FMC_SDRAM_TimingTypeDef SdramTiming = {0};

	W5300_hsram.Instance = FMC_NORSRAM_DEVICE;
	W5300_hsram.Extended = FMC_NORSRAM_EXTENDED_DEVICE;
	/* hsram3.Init */
	//hsram2.Init.NSBank = FMC_NORSRAM_BANK1;
	W5300_hsram.Init.NSBank = FMC_NORSRAM_BANK3;
	W5300_hsram.Init.DataAddressMux = FMC_DATA_ADDRESS_MUX_DISABLE;
	W5300_hsram.Init.MemoryType = FMC_MEMORY_TYPE_SRAM;
	W5300_hsram.Init.MemoryDataWidth = FMC_NORSRAM_MEM_BUS_WIDTH_16;
	W5300_hsram.Init.BurstAccessMode = FMC_BURST_ACCESS_MODE_DISABLE;
	W5300_hsram.Init.WaitSignalPolarity = FMC_WAIT_SIGNAL_POLARITY_LOW;
	W5300_hsram.Init.WaitSignalActive = FMC_WAIT_TIMING_BEFORE_WS;
	W5300_hsram.Init.WriteOperation = FMC_WRITE_OPERATION_ENABLE;
	W5300_hsram.Init.WaitSignal = FMC_WAIT_SIGNAL_DISABLE;
	W5300_hsram.Init.ExtendedMode = FMC_EXTENDED_MODE_DISABLE;
	W5300_hsram.Init.AsynchronousWait = FMC_ASYNCHRONOUS_WAIT_DISABLE;
	W5300_hsram.Init.WriteBurst = FMC_WRITE_BURST_DISABLE;
	W5300_hsram.Init.ContinuousClock = FMC_CONTINUOUS_CLOCK_SYNC_ONLY;
	W5300_hsram.Init.WriteFifo = FMC_WRITE_FIFO_DISABLE;
	W5300_hsram.Init.PageSize = FMC_PAGE_SIZE_NONE;
	/* Timing */
	Timing.AddressSetupTime = 2;
	Timing.AddressHoldTime = 2;
	Timing.DataSetupTime = 10;
	Timing.BusTurnAroundDuration = 4;
	Timing.CLKDivision = 16;
	Timing.DataLatency = 16;


//	Timing.AddressSetupTime = 2;
//		Timing.AddressHoldTime = 2;
//		Timing.DataSetupTime = 5;
//		Timing.BusTurnAroundDuration = 15;
//		Timing.CLKDivision = 16;
//		Timing.DataLatency = 15;



	Timing.AccessMode = FMC_ACCESS_MODE_A;
	/* ExtTiming */

	if (HAL_SRAM_Init(&W5300_hsram, &Timing, NULL) != HAL_OK)
	{
	Error_Handler( );
	}
}


//-----------------------------------------------------------------------------



uint8_t wiznet_memsize[2][8] = {{8,8,8,8,8,8,8,8}, {8,8,8,8,8,8,8,8}};

#define ETH_MAX_BUF_SIZE		2048

uint8_t ethBuf0[ETH_MAX_BUF_SIZE];

/*
wiz_NetInfo gWIZNETINFO = {
		.mac = {0x00, 0x08, 0xdc, 0, 0, 0},
		.ip = {192, 168, 1, 184},
		.sn = {255, 255, 255, 0},
		.gw = {192, 198, 1, 1},
		.dns = {0, 0, 0, 0},
		.dhcp = NETINFO_STATIC
};
*/
/*
wiz_NetInfo gWIZNETINFO = {
		.mac = {0x00, 0x08, 0xdc, 0, 0, 0},
		.ip = {172, 30, 1, 104},
		.sn = {255, 255, 0, 0},
		.gw = {172, 30, 1, 254},
		.dns = {0, 0, 0, 0},
		.dhcp = NETINFO_STATIC
};
*/

wiz_NetInfo gWIZNETINFO = {
		.mac = {0x00, 0x08, 0xdc, 0, 0, 1},
		.ip = {192, 168, 0, 104},
		.sn = {255, 255, 255, 0},
		.gw = {192, 168, 0, 1},
		.dns = {0, 0, 0, 0},
		.dhcp = NETINFO_STATIC
};

void Reset_W5300()
{
	HAL_GPIO_WritePin(RESET_W5300_GPIO_Port, RESET_W5300_Pin, GPIO_PIN_RESET);
	HAL_Delay(10);
	HAL_GPIO_WritePin(RESET_W5300_GPIO_Port, RESET_W5300_Pin, GPIO_PIN_SET);
	HAL_Delay(100);
}

void W5300_write(uint32_t addr, iodata_t wd)
{
	_W5300_DATA(addr) = wd;
}

iodata_t W5300_read(uint32_t addr)
{
	return _W5300_DATA(addr);
}



void print_network_information(void)
{
    wizchip_getnetinfo(&gWIZNETINFO);
    printf("Mac address: %02x:%02x:%02x:%02x:%02x:%02x\n\r",gWIZNETINFO.mac[0],gWIZNETINFO.mac[1],gWIZNETINFO.mac[2],gWIZNETINFO.mac[3],gWIZNETINFO.mac[4],gWIZNETINFO.mac[5]);
    printf("IP address : %d.%d.%d.%d\n\r",gWIZNETINFO.ip[0],gWIZNETINFO.ip[1],gWIZNETINFO.ip[2],gWIZNETINFO.ip[3]);
    printf("SM Mask    : %d.%d.%d.%d\n\r",gWIZNETINFO.sn[0],gWIZNETINFO.sn[1],gWIZNETINFO.sn[2],gWIZNETINFO.sn[3]);
    printf("Gate way   : %d.%d.%d.%d\n\r",gWIZNETINFO.gw[0],gWIZNETINFO.gw[1],gWIZNETINFO.gw[2],gWIZNETINFO.gw[3]);
    printf("DNS Server : %d.%d.%d.%d\n\r",gWIZNETINFO.dns[0],gWIZNETINFO.dns[1],gWIZNETINFO.dns[2],gWIZNETINFO.dns[3]);


}



void _InitW5300(void)
{
	InitFMC_W5300();

	unsigned int tmpaddr[4];

	Reset_W5300();
	reg_wizchip_bus_cbfunc(W5300_read, W5300_write);

	printf("getMR() = %04X\r\n", getMR());

	if (ctlwizchip(CW_INIT_WIZCHIP, (void*)wiznet_memsize) == -1)
	{
		printf("W5300 memory initialization failed\r\n");
	}

	ctlnetwork(CN_SET_NETINFO, (void *)&gWIZNETINFO);
	print_network_information();
}

