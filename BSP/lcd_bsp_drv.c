
#include "lcd_bsp_drv.h"




void LCD_bsp_init( AuroLCD *lcd ){
	_LCD_bsp_cs_H( lcd );
	_LCD_bsp_CMD( lcd );
	
	HAL_GPIO_WritePin( lcd->RESET_Port, lcd->RESET_Pin , GPIO_PIN_RESET );
    HAL_Delay(30);
    HAL_GPIO_WritePin( lcd->RESET_Port , lcd->RESET_Pin , GPIO_PIN_SET );
    HAL_Delay(100);
	
	
    _LCD_bsp_Write_CMD( lcd , 0x11 );
    _LCD_bsp_Write_CMD( lcd , 0x36 );
    _LCD_bsp_Write_DATA( lcd , 0xA0 );  //0x70  0xC0  0x00
 
    _LCD_bsp_Write_CMD( lcd , 0x3A );
    _LCD_bsp_Write_DATA( lcd , 0x05 );

    _LCD_bsp_Write_CMD( lcd , 0xB2 );
    _LCD_bsp_Write_DATA( lcd , 0x0C );
    _LCD_bsp_Write_DATA( lcd , 0x0C );
    _LCD_bsp_Write_DATA( lcd , 0x00 );
    _LCD_bsp_Write_DATA( lcd , 0x33 );
    _LCD_bsp_Write_DATA( lcd , 0x33 );

    _LCD_bsp_Write_CMD( lcd , 0xB7 );
    _LCD_bsp_Write_DATA( lcd , 0x35 );

    _LCD_bsp_Write_CMD( lcd , 0xBB );
    _LCD_bsp_Write_DATA( lcd , 0x35 );

    _LCD_bsp_Write_CMD( lcd , 0xC0 );
    _LCD_bsp_Write_DATA( lcd , 0x2C );

    _LCD_bsp_Write_CMD( lcd , 0xC2 );
    _LCD_bsp_Write_DATA( lcd , 0x01 );

    _LCD_bsp_Write_CMD( lcd , 0xC3 );
    _LCD_bsp_Write_DATA( lcd , 0x13 );

    _LCD_bsp_Write_CMD( lcd , 0xC4 );
    _LCD_bsp_Write_DATA( lcd , 0x20 );

    _LCD_bsp_Write_CMD( lcd , 0xC6 );
    _LCD_bsp_Write_DATA( lcd , 0x0F );

    _LCD_bsp_Write_CMD( lcd , 0xD0 );
    _LCD_bsp_Write_DATA( lcd , 0xA4 );
    _LCD_bsp_Write_DATA( lcd , 0xA1 );

    _LCD_bsp_Write_CMD( lcd , 0xD6 );
    _LCD_bsp_Write_DATA( lcd , 0xA1 );

    _LCD_bsp_Write_CMD( lcd , 0xE0  );
    _LCD_bsp_Write_DATA( lcd , 0xF0 );
    _LCD_bsp_Write_DATA( lcd , 0x00 );
    _LCD_bsp_Write_DATA( lcd , 0x04 );
    _LCD_bsp_Write_DATA( lcd , 0x04 );
    _LCD_bsp_Write_DATA( lcd , 0x04 );
    _LCD_bsp_Write_DATA( lcd , 0x05 );
    _LCD_bsp_Write_DATA( lcd , 0x29 );
    _LCD_bsp_Write_DATA( lcd , 0x33 );
    _LCD_bsp_Write_DATA( lcd , 0x3E );
    _LCD_bsp_Write_DATA( lcd , 0x38 );
    _LCD_bsp_Write_DATA( lcd , 0x12 );
    _LCD_bsp_Write_DATA( lcd , 0x12 );
    _LCD_bsp_Write_DATA( lcd , 0x28 );
    _LCD_bsp_Write_DATA( lcd , 0x30 );

    _LCD_bsp_Write_CMD( lcd , 0xE1  );
    _LCD_bsp_Write_DATA( lcd , 0xF0 );
    _LCD_bsp_Write_DATA( lcd , 0x07 );
    _LCD_bsp_Write_DATA( lcd , 0x0A );
    _LCD_bsp_Write_DATA( lcd , 0x0D );
    _LCD_bsp_Write_DATA( lcd , 0x0B );
    _LCD_bsp_Write_DATA( lcd , 0x07 );
    _LCD_bsp_Write_DATA( lcd , 0x28 );
    _LCD_bsp_Write_DATA( lcd , 0x33 );
    _LCD_bsp_Write_DATA( lcd , 0x3E );
    _LCD_bsp_Write_DATA( lcd , 0x36 );
    _LCD_bsp_Write_DATA( lcd , 0x14 );
    _LCD_bsp_Write_DATA( lcd , 0x14 );
    _LCD_bsp_Write_DATA( lcd , 0x29 );
    _LCD_bsp_Write_DATA( lcd , 0x32 );

// 	_LCD_bsp_Write_CMD( lcd , 0x2A);
//	__LCD_bsp_Write_DATA( lcd , 0x00);
//	__LCD_bsp_Write_DATA( lcd , 0x22);
//	__LCD_bsp_Write_DATA( lcd , 0x00);
//	__LCD_bsp_Write_DATA( lcd , 0xCD);
//	__LCD_bsp_Write_DATA( lcd , 0x2B);
//	__LCD_bsp_Write_DATA( lcd , 0x00);
//	__LCD_bsp_Write_DATA( lcd , 0x00);
//	__LCD_bsp_Write_DATA( lcd , 0x01);
//	__LCD_bsp_Write_DATA( lcd , 0x3F);
//	_LCD_bsp_Write_CMD( lcd , 0x2C);
    _LCD_bsp_Write_CMD( lcd , 0x21);

    _LCD_bsp_Write_CMD( lcd , 0x11 );
    HAL_Delay(120);
    _LCD_bsp_Write_CMD( lcd , 0x29 );
	
}

void LCD_bsp_draw_point( AuroLCD *lcd , uint16_t x , uint16_t y , uint16_t color ){
    _LCD_bsp_set_spi_mode( lcd );
    _LCD_bsp_set_address( lcd , x , y , x , y );
    _LCD_bsp_DATA( lcd );
    _LCD_bsp_cs_L( lcd );
    HAL_SPI_Transmit( lcd->hspi , (uint8_t *)&color , 2 , 0xffff );
    _LCD_bsp_cs_H( lcd );
}
void LCD_bsp_draw_buff(  AuroLCD *lcd , uint16_t x , uint16_t y , uint16_t w , uint16_t h , uint16_t *buff){
	_LCD_bsp_set_spi_mode( lcd );
    _LCD_bsp_set_address( lcd , x , y , x + w -1 , y + h -1);
	_LCD_bsp_DATA( lcd );
    _LCD_bsp_cs_L( lcd );
   // HAL_SPI_Transmit( lcd->hspi , (uint8_t *)buff , (w * h)*2 , 0xffff );
	HAL_SPI_Transmit_DMA( lcd->hspi , (uint8_t *)buff , (w * h)*2  );
    while(HAL_DMA_GetState( lcd->hspi->hdmatx ) != HAL_DMA_STATE_READY );
    _LCD_bsp_cs_H( lcd );
}

void LCD_bsp_draw_full( AuroLCD *lcd , uint16_t color ){
	uint32_t i;
	uint16_t buff[860];
    for(i=0;i< 860 ;i++)
        buff[i] = color;
    _LCD_bsp_set_spi_mode( lcd );
	_LCD_bsp_set_address( lcd ,0,0,lcd->LCD_W - 1,lcd->LCD_H - 1 );
    _LCD_bsp_DATA( lcd );
    _LCD_bsp_cs_L( lcd );
    for(i=0;i< 64 ;i++){
        HAL_SPI_Transmit_DMA( lcd->hspi , (uint8_t *)buff , 1720 );
        while(HAL_DMA_GetState( lcd->hspi->hdmatx ) != HAL_DMA_STATE_READY );
    }
    _LCD_bsp_cs_H( lcd );
}


void _LCD_bsp_set_spi_mode( AuroLCD *lcd ){
	if (HAL_SPI_DeInit( lcd->hspi ) != HAL_OK)
    {
        while( 1 );
   //        usb_printf("lcd spi deinit error\r\n");
    }
    lcd->hspi->Instance =  lcd->hspi->Instance;
    lcd->hspi->Init.Mode = SPI_MODE_MASTER;
    lcd->hspi->Init.Direction = SPI_DIRECTION_2LINES;
    lcd->hspi->Init.DataSize = SPI_DATASIZE_8BIT;
    lcd->hspi->Init.CLKPolarity = SPI_POLARITY_LOW;
    lcd->hspi->Init.CLKPhase = SPI_PHASE_1EDGE;
    lcd->hspi->Init.NSS = SPI_NSS_SOFT;
    lcd->hspi->Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
    lcd->hspi->Init.FirstBit = SPI_FIRSTBIT_MSB;
    lcd->hspi->Init.TIMode = SPI_TIMODE_DISABLE;
    lcd->hspi->Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
    lcd->hspi->Init.CRCPolynomial = 10;
    if (HAL_SPI_Init( lcd->hspi ) != HAL_OK)
    {
        while( 1 );
   //         usb_printf("lcd spi deinit error\r\n");
    }
}
void _LCD_bsp_cs_H( AuroLCD *lcd ){
	HAL_GPIO_WritePin(lcd->CS_Port, lcd->CS_Pin, GPIO_PIN_SET);
}
void _LCD_bsp_cs_L( AuroLCD *lcd ){
	HAL_GPIO_WritePin(lcd->CS_Port, lcd->CS_Pin, GPIO_PIN_RESET);
}
void _LCD_bsp_CMD( AuroLCD *lcd ){
	HAL_GPIO_WritePin(lcd->RS_Port, lcd->RS_Pin, GPIO_PIN_RESET);
}
void _LCD_bsp_DATA( AuroLCD *lcd ){
	HAL_GPIO_WritePin(lcd->RS_Port, lcd->RS_Pin, GPIO_PIN_SET);
}

void _LCD_bsp_Write_CMD( AuroLCD *lcd , uint8_t cmd ){
	_LCD_bsp_CMD( lcd );
	_LCD_bsp_set_spi_mode( lcd );
    _LCD_bsp_cs_L( lcd );
    HAL_SPI_Transmit( lcd->hspi , &cmd , 1 , 0xffff );
    _LCD_bsp_cs_H( lcd );
}

void _LCD_bsp_Write_DATA( AuroLCD *lcd , uint8_t data){
	_LCD_bsp_DATA( lcd );
	_LCD_bsp_set_spi_mode( lcd );
    _LCD_bsp_cs_L( lcd );
    HAL_SPI_Transmit( lcd->hspi , &data , 1 , 0xffff );
    _LCD_bsp_cs_H( lcd );
}

void _LCD_bsp_set_address( AuroLCD *lcd , uint16_t x1 , uint16_t y1 , uint16_t x2 , uint16_t y2 ){
	_LCD_bsp_Write_CMD( lcd , 0x2a );
	_LCD_bsp_Write_DATA( lcd , x1 >> 8);
	_LCD_bsp_Write_DATA( lcd , x1);
	_LCD_bsp_Write_DATA( lcd , x2 >> 8);
	_LCD_bsp_Write_DATA( lcd , x2);
	_LCD_bsp_Write_CMD( lcd , 0x2b );
	_LCD_bsp_Write_DATA( lcd , ((y1 + 34) >> 8));
	_LCD_bsp_Write_DATA( lcd , (y1 + 34));
	_LCD_bsp_Write_DATA( lcd , ((y2 + 34) >> 8));
	_LCD_bsp_Write_DATA( lcd , (y2 + 34));
	_LCD_bsp_Write_CMD( lcd , 0x2c );
}
