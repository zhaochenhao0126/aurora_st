#ifndef __LCD_BSP_DRV_H_
#define __LCD_BSP_DRV_H_

#include "main.h"




typedef struct AuroLCD{
	SPI_HandleTypeDef *hspi;
	GPIO_TypeDef* CS_Port;
    uint16_t CS_Pin;
	GPIO_TypeDef* RS_Port;
    uint16_t RS_Pin;
	GPIO_TypeDef* RESET_Port;
    uint16_t RESET_Pin;
	uint16_t LCD_W;
	uint16_t LCD_H;
}AuroLCD;



void LCD_bsp_init( AuroLCD *lcd );
void LCD_bsp_draw_point( AuroLCD *lcd , uint16_t x , uint16_t y , uint16_t color ); 
void LCD_bsp_draw_buff(  AuroLCD *lcd , uint16_t x , uint16_t y , uint16_t w , uint16_t h , uint16_t *buff);
void LCD_bsp_draw_full(  AuroLCD *lcd , uint16_t color  );


void _LCD_bsp_set_spi_mode( AuroLCD *lcd );
void _LCD_bsp_cs_H( AuroLCD *lcd );
void _LCD_bsp_cs_L( AuroLCD *lcd );
void _LCD_bsp_CMD( AuroLCD *lcd );
void _LCD_bsp_DATA( AuroLCD *lcd );
void _LCD_bsp_Write_CMD( AuroLCD *lcd , uint8_t cmd );
void _LCD_bsp_Write_DATA( AuroLCD *lcd , uint8_t data);
void _LCD_bsp_set_address( AuroLCD *lcd , uint16_t x1 , uint16_t y1 , uint16_t x2 , uint16_t y2 );

 



#endif 
