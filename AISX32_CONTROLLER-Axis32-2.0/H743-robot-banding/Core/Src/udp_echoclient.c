/**
  ******************************************************************************
  * @file    LwIP/LwIP_UDP_Echo_Client/Src/udp_echoclient.c
  * @author  MCD Application Team
  * @version V1.0.2
  * @date    21-September-2015
  * @brief   UDP echo client
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT(c) 2015 STMicroelectronics</center></h2>
  *
  * Licensed under MCD-ST Liberty SW License Agreement V2, (the "License");
  * You may not use this file except in compliance with the License.
  * You may obtain a copy of the License at:
  *
  *        http://www.st.com/software_license_agreement_liberty_v2
  *
  * Unless required by applicable law or agreed to in writing, software 
  * distributed under the License is distributed on an "AS IS" BASIS, 
  * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  * See the License for the specific language governing permissions and
  * limitations under the License.
  *
  ******************************************************************************
  */
#if 1
/* Includes ------------------------------------------------------------------*/
#include "stm32H7xx_hal.h"
#include "lwip/pbuf.h"
#include "lwip/udp.h"
#include "lwip/tcp.h"
#include <string.h>
#include <stdio.h>
#include "udp_echoclient.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
void udp_receive_callback(void *arg, struct udp_pcb *pcb, struct pbuf *p,const ip_addr_t *addr, u16_t port);

#define DEST_IP_ADDR0 192
#define DEST_IP_ADDR1 168
#define DEST_IP_ADDR2 1
#define DEST_IP_ADDR3 2
#define DEST_PORT 50000


u8_t   data[100];
__IO uint32_t message_count = 0;
struct udp_pcb *upcb;


/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Connect to UDP echo server
  * @param  None
  * @retval None
  */
void udp_echoclient_connect(void)
{
  struct ip4_addr DestIPaddr;
  err_t err;
  
  /* Create a new UDP control block  */
  upcb = udp_new();
  
  if (upcb!=NULL)
  {
    /*assign destination IP address */
    IP4_ADDR( &DestIPaddr, DEST_IP_ADDR0, DEST_IP_ADDR1, DEST_IP_ADDR2, DEST_IP_ADDR3 );
    
    /* configure destination IP address and port */
    err= udp_connect(upcb, &DestIPaddr, DEST_PORT);
    
    if (err == ERR_OK)
    {
      /* Set a receive callback for the upcb */
      udp_recv(upcb, udp_receive_callback, NULL);  
    }
  }
}

/**
  * @brief This function is called when an UDP datagrm has been received on the port UDP_PORT.
  * @param arg user supplied argument (udp_pcb.recv_arg)
  * @param pcb the udp_pcb which received data
  * @param p the packet buffer that was received
  * @param addr the remote IP address from which the packet was received
  * @param port the remote port from which the packet was received
  * @retval None
  */
void udp_echoclient_send(void)
{
  struct pbuf *p;
  
  sprintf((char*)data, "sending udp client message %d", (int)message_count);
  
  /* allocate pbuf from pool*/
  p = pbuf_alloc(PBUF_TRANSPORT,strlen((char*)data), PBUF_POOL);
  
  if (p != NULL)
  {
    /* copy data to pbuf */
    pbuf_take(p, (char*)data, strlen((char*)data));
    
    /* send udp data */
    udp_send(upcb, p); 
    
    /* free pbuf */
    pbuf_free(p);
  }
}

void udp_echoclient_sendEx(char * pdata)
{
  struct pbuf *p;

  /* allocate pbuf from pool*/
  p = pbuf_alloc(PBUF_TRANSPORT,strlen((char*)pdata), PBUF_POOL);
  
  if (p != NULL)
  {
    /* copy data to pbuf */
    pbuf_take(p, (char*)pdata, strlen((char*)pdata));
    
    printf("%x, %x\r\n", (unsigned char*)(p->payload+0), (unsigned char*)(p->payload+1));
    /* send udp data */
    udp_send(upcb, p); 
    
    /* free pbuf */
    pbuf_free(p);
  }
}

/**
  * @brief This function is called when an UDP datagrm has been received on the port UDP_PORT.
  * @param arg user supplied argument (udp_pcb.recv_arg)
  * @param pcb the udp_pcb which received data
  * @param p the packet buffer that was received
  * @param addr the remote IP address from which the packet was received
  * @param port the remote port from which the packet was received
  * @retval None
  */
void udp_receive_callback(void *arg, struct udp_pcb *pcb, struct pbuf *p,const ip_addr_t *addr, u16_t port)
{

  /*increment message count */
  message_count++;
	
	// printf("udp_receive_callback %d\r\n", message_count);
	printf("udp_receive_callback %s\r\n", p->payload);
  
  /* Free receive pbuf */
  pbuf_free(p);
}

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
#endif


#if 0
#include "main.h"
#include "lwip/pbuf.h"
#include "lwip/udp.h"
#include "lwip/tcp.h"
#include <string.h>
#include <stdio.h>
//#include "udp_echoserver.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
#define UDP_SERVER_PORT    7   /* define the UDP local connection port */
#define UDP_CLIENT_PORT    7   /* define the UDP remote connection port */

/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
void udp_echoserver_receive_callback(void *arg, struct udp_pcb *upcb, struct pbuf *p, const ip_addr_t *addr, u16_t port);

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Initialize the server application.
  * @param  None
  * @retval None
  */
struct udp_pcb *upcb;
void udp_echoserver_init(void)
{

   err_t err;

   /* Create a new UDP control block  */
   upcb = udp_new();

   if (upcb)
   {
     /* Bind the upcb to the UDP_PORT port */
     /* Using IP_ADDR_ANY allow the upcb to be used by any local interface */
      err = udp_bind(upcb, IP_ADDR_ANY, UDP_SERVER_PORT);

      if(err == ERR_OK)
      {
        /* Set a receive callback for the upcb */
        udp_recv(upcb, udp_echoserver_receive_callback, NULL);
      }
      else
      {
        udp_remove(upcb);
      }
   }
}

/**
  * @brief This function is called when an UDP datagrm has been received on the port UDP_PORT.
  * @param arg user supplied argument (udp_pcb.recv_arg)
  * @param pcb the udp_pcb which received data
  * @param p the packet buffer that was received
  * @param addr the remote IP address from which the packet was received
  * @param port the remote port from which the packet was received
  * @retval None
  */
void udp_echoserver_receive_callback(void *arg, struct udp_pcb *upcb, struct pbuf *p, const ip_addr_t *addr, u16_t port)
{

  /* Connect to the remote client */
  udp_connect(upcb, addr, UDP_CLIENT_PORT);

  int i;
  unsigned char tcp_buf_rx[2048];

  upcb->remote_ip = *addr;
  upcb->remote_port = port;

      //???? IP ??????? ???
  printf("%d.%d.%d.%d\r\n",
                      (addr->addr)&0xFF, (addr->addr>>8)&0xFF,
                      (addr->addr>>16)&0xFF, (addr->addr>>24)&0xFF
            );


  //????????? ??????? ???
  printf("rx size = %d\r\n", p->len);

  for(i=0;i<p->len;i++)
  {
      //?????? ??????..
      //????? ???? ?????? ???? -> ???? ??????? p->payload ?? ????
      tcp_buf_rx[i] = *((unsigned char*)p->payload+i);

      printf("%x ", tcp_buf_rx[i]);
  }


  /* Tell the client that we have accepted it */
  udp_send(upcb, p);

  /* free the UDP connection, so we can accept new clients */
  udp_disconnect(upcb);

  /* Free the p buffer */
  pbuf_free(p);

}


const char test_msg[] = "This is a UDP test packet";
static const ip_addr_t * test_destIp = IP_ADDR_BROADCAST; //or wherever your destination device is
#define TEST_MSG_SIZE (sizeof(test_msg)/sizeof(test_msg[0]))
void udp_test_send(void){
	struct pbuf * p = pbuf_alloc(PBUF_TRANSPORT, TEST_MSG_SIZE, PBUF_POOL); // arguments are configuration dependent!
	if(!p){
		//error!
		return;
	}

	strcpy(p->payload, test_msg);
	printf("%s\r\n", test_msg);

	udp_sendto(upcb, p, test_destIp, 5000);

	pbuf_free(p);
}

void eth_udp_tx()
{
    struct pbuf *p;
    uint8_t buf[4];
    ip4_addr_t ipaddr;

    p = pbuf_alloc(PBUF_TRANSPORT, 4, PBUF_POOL);
    p->len = 4;
    p->tot_len = 4;
    p->payload = buf;

    if (p)
    {
        udp_sendto(upcb, p, &ipaddr, 5000);
        pbuf_free(p);
    }
}



void UdpTest(void)
{
  /* USER CODE BEGIN 5 */
  struct udp_pcb *pcb;
  struct pbuf *p;
  err_t err;
  ip4_addr_t dst_addr;
  const unsigned short src_port = 54321;
  const unsigned short dst_port = 50000;

  IP4_ADDR(&dst_addr,192,168,1,2);
  ip_addr_t myIPADDR;
  IP_ADDR4(&myIPADDR, 192, 168, 1, 4);

  pcb = udp_new();
  err = udp_bind(pcb, &myIPADDR, src_port);

  uint32_t cnt = 0;
  const int data_len=8;
  uint8_t send_data[data_len];
  for(int i=0;i<data_len;i++)send_data[i]=0;

  /* Infinite loop */
  for(;;)
  {

    p = pbuf_alloc(PBUF_TRANSPORT, sizeof(send_data), PBUF_RAM);//???????????????????
    p->payload = (uint8_t *)send_data; //????????????????
    err = udp_sendto(pcb, p, &dst_addr, dst_port);
    pbuf_free(p);

    for(int i=0;i<data_len;i++)send_data[i]=cnt++;


	printf("send data %x\r\n", send_data[0]);

	HAL_Delay(3000);
  }
  /* USER CODE END 5 */
}
/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
#endif
