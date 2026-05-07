/*
err_t ether_macraw_output( unsigned char *buf, unsigned long len)
{
    struct netif *g_netif;
    struct pbuf *p;
    err_t result = ERR_OK;

    //
    p = pbuf_alloc(PBUF_RAW, len, PBUF_RAM);
    //p = pbuf_alloc(PBUF_RAW, len, PBUF_POOL);

    if(p == NULL)return ERR_MEM;

    p->payload = buf;

    //HDrawText16(800,120,"gg",LCD_COLOR_BLACK,MAIN_SCREEN_COLOR);


    low_level_output(g_netif, p);

    pbuf_free(p);
    p = NULL;

    return result;
}

err_t ether_macraw_input(struct netif *netif)
{
    struct pbuf *p;

    p = (struct pbuf *)low_level_input(netif);

	if (p == NULL)        return ERR_MEM;

	ec_stackT *stack;
	stack = &(ecx_context.port->stack);
	memcpy(stack->tempbuf, (unsigned char*)p->payload, p->len);

	pbuf_free(p);
	return ERR_OK;
}
*/
