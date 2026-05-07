/*
int ecx_outframe(ecx_portt *port, int idx, int stacknumber)
{
   int lp, rval;
   ec_stackT *stack;

   if (!stacknumber)
   {
      stack = &(port->stack);
   }
   else
   {
      stack = &(port->redport->stack);
   }
   lp = (*stack->txbuflength)[idx];
   (*stack->rxbufstat)[idx] = EC_BUF_TX;
   //rval = send(*stack->sock, (*stack->txbuf)[idx], lp, 0);
   rval = ether_macraw_output((*stack->txbuf)[idx], lp);
   if (rval == -1)
   {
      (*stack->rxbufstat)[idx] = EC_BUF_EMPTY;
   }

   return rval;
}
*/
 
/*
int aa,bb,cc;
int ecx_inframe(ecx_portt *port, int idx, int stacknumber)
{
   uint16  l;
   int     rval;
   int     idxf;
   ec_etherheadert *ehp;
   ec_comt *ecp;
   ec_stackT *stack;
   ec_bufT *rxbuf;

   if (!stacknumber)
   {
      stack = &(port->stack);
   }
   else
   {
      stack = &(port->redport->stack);
   }
   rval = EC_NOFRAME;
   rxbuf = &(*stack->rxbuf)[idx];

   if ((idx < EC_MAXBUF) && ((*stack->rxbufstat)[idx] == EC_BUF_RCVD))
   {
      l = (*rxbuf)[0] + ((uint16)((*rxbuf)[1] & 0x0f) << 8);

      rval = ((*rxbuf)[l] + ((uint16)(*rxbuf)[l + 1] << 8));

      (*stack->rxbufstat)[idx] = EC_BUF_COMPLETE;
   }
   else //////////////////
   {
        //pthread_mutex_lock(&(port->rx_mutex));

     if (ether_macraw_input(&gnetif) == ERR_OK)
      //if (ecx_recvpkt(port, stacknumber))
      {
         rval = EC_OTHERFRAME;  //#define EC_OTHERFRAME      -2
         ehp =(ec_etherheadert*)(stack->tempbuf);


         bb=ehp->etype;
         if (ehp->etype == htons(ETH_P_ECAT))
         {
            ecp =(ec_comt*)(&(*stack->tempbuf)[ETH_HEADERSIZE]);
            l = etohs(ecp->elength) & 0x0fff;
            idxf = ecp->index;

            if (idxf == idx)
            {

               memcpy(rxbuf, &(*stack->tempbuf)[ETH_HEADERSIZE], (*stack->txbuflength)[idx] - ETH_HEADERSIZE);

               rval = ((*rxbuf)[l] + ((uint16)((*rxbuf)[l + 1]) << 8));

               (*stack->rxbufstat)[idx] = EC_BUF_COMPLETE;

               (*stack->rxsa)[idx] = ntohs(ehp->sa1);
            }
            else
            {
              aa=idxf;
              cc=(*stack->rxbufstat)[idxf];

               if (idxf < EC_MAXBUF && (*stack->rxbufstat)[idxf] == EC_BUF_TX)
               {
                  rxbuf = &(*stack->rxbuf)[idxf];

                  memcpy(rxbuf, &(*stack->tempbuf)[ETH_HEADERSIZE], (*stack->txbuflength)[idxf] - ETH_HEADERSIZE);

                  (*stack->rxbufstat)[idxf] = EC_BUF_RCVD;
                  (*stack->rxsa)[idxf] = ntohs(ehp->sa1);
               }
            }
         }
      }
     //pthread_mutex_unlock( &(port->rx_mutex) );
   }

   return rval;
}
*/
