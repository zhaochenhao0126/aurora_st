#ifndef __LCDEVENT_H_
#define __LCDEVENT_H_


#include "main.h"
#include "lcd_bsp_drv.h"
#include "eflash_bsp_drv.h"
#include "nrf24l01_bsp_drv.h"


void LcdEvent_Start(void);



extern AuroLCD lcd;
extern Auroeflash eflash;
extern AuroNRF24L01 nrf24l01;
extern uint8_t	nrf24l01_recv_flag;
#endif