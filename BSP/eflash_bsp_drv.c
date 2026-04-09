
#include "eflash_bsp_drv.h"



void Eflash_bsp_init( Auroeflash *eflash ){
	_Eflash_bsp_cs_H( eflash );
}


void Eflash_bsp_write( Auroeflash *eflash , uint32_t addr , uint8_t *wbuff , uint32_t len){

    _Eflash_bsp_set_spi_mode( eflash );

    uint8_t inst = 0x02;
    uint16_t start_page_offset;  //开始PAGE偏移地址
   // uint16_t end_page_offset;  //开始PAGE偏移地址
    uint32_t start_len;

    start_page_offset = addr & 0x000000FF;

    start_len = (start_page_offset + len > 256 ) ? (256 - start_page_offset) : len;
   // usb_printf("%d offset : %d start_len %d\r\n",addr,start_page_offset,start_len);
	_Eflash_bsp_busy_wait( eflash );
    _Eflash_bsp_wenable( eflash );
    uint8_t addrbuf[3];
    addrbuf[0] = (addr >> 16) & 0x00ff;
    addrbuf[1] = (addr >> 8)  & 0x0000ff;
    addrbuf[2] = (addr) & 0x000000ff;
    _Eflash_bsp_cs_L( eflash );
    HAL_SPI_Transmit( eflash->hspi , &inst , 1 , 0xffff );
    HAL_SPI_Transmit( eflash->hspi , &addrbuf[0] , 1 , 0xffff );
    HAL_SPI_Transmit( eflash->hspi , &addrbuf[1] , 1 , 0xffff );
    HAL_SPI_Transmit( eflash->hspi , &addrbuf[2] , 1 , 0xffff );
    HAL_SPI_Transmit( eflash->hspi , wbuff,start_len , 0xffff );
    _Eflash_bsp_cs_H( eflash );


    if( start_page_offset +  len > 256 ){
        addr  += start_len;
        wbuff += start_len;
        len   -= start_len;
        while(len >= 256){
			_Eflash_bsp_busy_wait( eflash );
			_Eflash_bsp_wenable( eflash );
            addrbuf[0] = (addr >> 16) & 0x00ff;
            addrbuf[1] = (addr >> 8)  & 0x0000ff;
            addrbuf[2] = (addr) & 0x000000ff;
            _Eflash_bsp_cs_L( eflash );
            HAL_SPI_Transmit( eflash->hspi , &inst , 1 , 0xffff );
            HAL_SPI_Transmit( eflash->hspi , &addrbuf[0] , 1 , 0xffff );
            HAL_SPI_Transmit( eflash->hspi , &addrbuf[1] , 1 , 0xffff );
            HAL_SPI_Transmit( eflash->hspi , &addrbuf[2] , 1 , 0xffff );
            HAL_SPI_Transmit( eflash->hspi , wbuff , 256 , 0xffff );
            _Eflash_bsp_cs_H( eflash );
            addr += 256;
            wbuff += 256;
            len -= 256;
        }
        if(len != 0){
			_Eflash_bsp_busy_wait( eflash );
			_Eflash_bsp_wenable( eflash );
            addrbuf[0] = (addr >> 16) & 0x00ff;
            addrbuf[1] = (addr >> 8)  & 0x0000ff;
            addrbuf[2] = (addr) & 0x000000ff;
            _Eflash_bsp_cs_L( eflash );
            HAL_SPI_Transmit( eflash->hspi , &inst , 1 , 0xffff) ;
            HAL_SPI_Transmit( eflash->hspi , &addrbuf[0] , 1 , 0xffff );
            HAL_SPI_Transmit( eflash->hspi , &addrbuf[1] , 1 , 0xffff );
            HAL_SPI_Transmit( eflash->hspi , &addrbuf[2] , 1 , 0xffff );
            HAL_SPI_Transmit( eflash->hspi , wbuff , len , 0xffff );
            _Eflash_bsp_cs_H( eflash );
        }
    }
}
void Eflash_bsp_read( Auroeflash *eflash , uint32_t addr , uint8_t *rbuff , uint32_t len){
    _Eflash_bsp_set_spi_mode( eflash );
    uint8_t inst = 0x03;
    _Eflash_bsp_busy_wait( eflash );
    _Eflash_bsp_cs_L( eflash );
    uint8_t addrbuf[3];
    addrbuf[0] = (addr >> 16) & 0x00ff;
    addrbuf[1] = (addr >> 8)  & 0x0000ff;
    addrbuf[2] = (addr) & 0x000000ff;
    HAL_SPI_Transmit( eflash->hspi , &inst , 1 , 0xffff );
    HAL_SPI_Transmit( eflash->hspi , &addrbuf[0] , 1 , 0xffff);
    HAL_SPI_Transmit( eflash->hspi , &addrbuf[1] , 1 , 0xffff);
    HAL_SPI_Transmit( eflash->hspi  ,&addrbuf[2] , 1 , 0xffff);
    //HAL_SPI_Receive(eflash->hspi,rbuff,len,0xffffff);
    HAL_SPI_Receive_DMA( eflash->hspi , rbuff , len );
    while(HAL_DMA_GetState(eflash->hspi->hdmarx) != HAL_DMA_STATE_READY);
    _Eflash_bsp_cs_H( eflash );

}

void Eflash_bsp_sector_erase( Auroeflash *eflash , uint32_t addr){
    _Eflash_bsp_set_spi_mode( eflash );
    uint8_t inst = 0x20;
	_Eflash_bsp_busy_wait( eflash );
    _Eflash_bsp_wenable( eflash );
    _Eflash_bsp_cs_L( eflash );
    uint8_t addrbuf[3];
    addrbuf[0] = (addr >> 16) & 0x00ff;
    addrbuf[1] = (addr >> 8)  & 0x0000ff;
    addrbuf[2] = (addr) & 0x000000ff;
    HAL_SPI_Transmit( eflash->hspi , &inst , 1 , 0xffff );
    HAL_SPI_Transmit( eflash->hspi , &addrbuf[0] , 1 , 0xffff );
    HAL_SPI_Transmit( eflash->hspi , &addrbuf[1] , 1 , 0xffff );
    HAL_SPI_Transmit( eflash->hspi , &addrbuf[2] , 1 , 0xffff );
    _Eflash_bsp_cs_H( eflash );
}
void Eflash_bsp_block_erase( Auroeflash *eflash , uint32_t addr ){
	_Eflash_bsp_set_spi_mode( eflash );
    uint8_t inst = 0xD8;
	_Eflash_bsp_busy_wait( eflash );
    _Eflash_bsp_wenable( eflash );
    _Eflash_bsp_cs_L( eflash );
    uint8_t addrbuf[3];
    addrbuf[0] = (addr >> 16) & 0x00ff;
    addrbuf[1] = (addr >> 8)  & 0x0000ff;
    addrbuf[2] = (addr) & 0x000000ff;
    HAL_SPI_Transmit( eflash->hspi , &inst , 1 , 0xffff );
    HAL_SPI_Transmit( eflash->hspi , &addrbuf[0] , 1 , 0xffff );
    HAL_SPI_Transmit( eflash->hspi , &addrbuf[1] , 1 , 0xffff );
    HAL_SPI_Transmit( eflash->hspi , &addrbuf[2] , 1 , 0xffff );
    _Eflash_bsp_cs_H( eflash );

}

uint16_t Eflash_bsp_read_jedec_id( Auroeflash *eflash ){
	uint8_t rbuff[3];
	uint8_t inst = 0x9F;
	uint8_t status;
	_Eflash_bsp_set_spi_mode( eflash );
	_Eflash_bsp_cs_L( eflash );
    HAL_SPI_Transmit( eflash->hspi , &inst , 1  ,0xffff);
    HAL_SPI_Receive( eflash->hspi , rbuff , 3 , 0xffff);
    _Eflash_bsp_cs_H( eflash );
	return ( rbuff[1] << 8) + rbuff[2];
}



void _Eflash_bsp_set_spi_mode( Auroeflash *eflash ){

    if (HAL_SPI_DeInit( eflash->hspi ) != HAL_OK)
    {
        while( 1 )
            usb_printf("eflash spi deinit error\r\n");
    }

    eflash->hspi->Instance = eflash->hspi->Instance;
    eflash->hspi->Init.Mode = SPI_MODE_MASTER;
    eflash->hspi->Init.Direction = SPI_DIRECTION_2LINES;
    eflash->hspi->Init.DataSize = SPI_DATASIZE_8BIT;
    eflash->hspi->Init.CLKPolarity = SPI_POLARITY_LOW;
    eflash->hspi->Init.CLKPhase = SPI_PHASE_1EDGE;
    eflash->hspi->Init.NSS = SPI_NSS_SOFT;
    eflash->hspi->Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
    eflash->hspi->Init.FirstBit = SPI_FIRSTBIT_MSB;
    eflash->hspi->Init.TIMode = SPI_TIMODE_DISABLE;
    eflash->hspi->Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
    eflash->hspi->Init.CRCPolynomial = 10;
    if (HAL_SPI_Init( eflash->hspi ) != HAL_OK)
    {
        while( 1 )
            usb_printf("eflash spi deinit error\r\n");
    }
}
void _Eflash_bsp_cs_H( Auroeflash *eflash ){
	HAL_GPIO_WritePin( eflash->CS_Port , eflash->CS_Pin , GPIO_PIN_SET );
}
void _Eflash_bsp_cs_L( Auroeflash *eflash ){
	HAL_GPIO_WritePin( eflash->CS_Port , eflash->CS_Pin , GPIO_PIN_RESET );
}

void _Eflash_bsp_wenable( Auroeflash *eflash ){
	_Eflash_bsp_set_spi_mode( eflash );
    uint8_t inst = 0x06;
    _Eflash_bsp_cs_L( eflash );
    HAL_SPI_Transmit( eflash->hspi ,&inst,1,0xffff);
    _Eflash_bsp_cs_H( eflash );
}
	
	
void _Eflash_bsp_busy_wait( Auroeflash *eflash ){
	_Eflash_bsp_set_spi_mode( eflash );

    uint8_t inst = 0x05;
    uint8_t rbuff;
    _Eflash_bsp_cs_L( eflash );
    HAL_SPI_Transmit( eflash->hspi , &inst , 1 ,0xffff );
    while( 1 ) {
        HAL_SPI_Receive( eflash->hspi , &rbuff, 1, 0xffff);
        if ((rbuff & 0x01) == 0x0)
            break;
    }
    _Eflash_bsp_cs_H( eflash );
}
