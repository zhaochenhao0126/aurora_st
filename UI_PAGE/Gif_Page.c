
#include "Gif_Page.h"
#include "Menu_Page.h"
#include "LcdEvent.h"



static int gif_image_index = 0;

uint16_t color[320*80];
void update_gif_image_page(){

	uint32_t offset_size = GIF_IMAGE_BASE_ADDR + gif_image_index * ONE_GIF_IMAGE_SIZE;
	
	uint16_t start_y = 0;
	Eflash_bsp_read( &eflash , offset_size , ( uint8_t *)color , 320*160 );
	offset_size += 320*160;
	LCD_bsp_draw_buff( &lcd , 0 , start_y , lcd.LCD_W , 80 , color );
	start_y += 80;
	
	Eflash_bsp_read( &eflash , offset_size , ( uint8_t *)color , 320*160 );
	offset_size += 320*160;
	LCD_bsp_draw_buff( &lcd , 0 , start_y , lcd.LCD_W , 80 , color );
	start_y += 80;
	
    
	Eflash_bsp_read( &eflash , offset_size , ( uint8_t *)color , 320*24 );
	LCD_bsp_draw_buff( &lcd , 0 , start_y , lcd.LCD_W , 12 , color );
	gif_image_index += 1;
	if( gif_image_index == MAX_GIF_IMAGE_NUM )
		gif_image_index = 0;
}






uint8_t deal_gif_page_event( EncoderKeyState key_state ){
	uint8_t status = gif_label_index + 1;
	update_gif_image_page();
	switch (key_state){
		case EncoderKey_Click:
			LCD_bsp_draw_full( &lcd , BG_COLOR );
			status  = 0;
			break;
		case EncoderKey_LClick:
			break;
		default:
			break;
	}
	return status;
}