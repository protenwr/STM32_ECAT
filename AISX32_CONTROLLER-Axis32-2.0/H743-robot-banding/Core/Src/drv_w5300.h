#include "main.h"
#include "config.h"
#include "w5300/w5300.h"
#include "socket.h"

#define true					1
#define false					0

#define SOCK_TCPS       0
#define SOCK_UDPS       1
#define PORT_TCPS		5000
#define PORT_UDPS       3000

#define RESET_W5300_GPIO_Port			GPIOH
#define RESET_W5300_Pin					GPIO_PIN_2


extern wiz_NetInfo gWIZNETINFO;
extern uint8_t ethBuf0[];

void InitFMC_W5300(void);
void _InitW5300(void);
