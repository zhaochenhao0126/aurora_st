#ifndef __EFLASH_BSP_DRV_H_
#define __EFLASH_BSP_DRV_H_

#include "main.h"

#define MAX_ADDR        0x1000000    //16M
#define BLOCK_SIZE      0x10000     //
#define SECTOR_SIZE     0x1000      //4096
#define FLASH_PAGE_SIZE 0x100       //256


typedef struct Auroeflash{
	SPI_HandleTypeDef *hspi;
	GPIO_TypeDef* CS_Port;
    uint16_t CS_Pin;
}Auroeflash;


void Eflash_bsp_init( Auroeflash *eflash );
void Eflash_bsp_write( Auroeflash *eflash , uint32_t addr , uint8_t *wbuff , uint32_t len);
void Eflash_bsp_read( Auroeflash *eflash , uint32_t addr , uint8_t *rbuff , uint32_t len);
void Eflash_bsp_sector_erase( Auroeflash *eflash , uint32_t addr);
void Eflash_bsp_block_erase( Auroeflash *eflash , uint32_t addr );

uint16_t Eflash_bsp_read_jedec_id( Auroeflash *eflash );


void _Eflash_bsp_set_spi_mode( Auroeflash *eflash );
void _Eflash_bsp_cs_H( Auroeflash *eflash );
void _Eflash_bsp_cs_L( Auroeflash *eflash );
void _Eflash_bsp_wenable( Auroeflash *eflash );
void _Eflash_bsp_busy_wait( Auroeflash *eflash );

#endif
