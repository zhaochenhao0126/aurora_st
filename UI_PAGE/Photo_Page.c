#include "Photo_Page.h"
#include "LcdEvent.h"
#include "AuroFont.h"
#include "Menu_Page.h"
uint8_t curr_photo_image_index = 0;

void photo_page_next(){
	if( curr_photo_image_index == MAX_PHOTO_IMAGE_NUM - 1)
		return ;
	else
		curr_photo_image_index += 1;
	uint32_t offset_size = PHOTO_IMAGE_BASE_ADDR + curr_photo_image_index * ONE_PHOTO_IMAGE_SIZE;
	uint16_t color[320*20];
	
	uint8_t i;
	uint16_t start_y = 0;
	for(i = 0 ; i < 8 ; i++){
		Eflash_bsp_read( &eflash , offset_size , ( uint8_t *)color , 320*40 );
        offset_size += 320*40;
		LCD_bsp_draw_buff( &lcd , 0 , start_y , lcd.LCD_W , 20 , color );
        start_y += 20;
    }
	Eflash_bsp_read( &eflash , offset_size , ( uint8_t *)color , 320*24 );
	LCD_bsp_draw_buff( &lcd , 0 , start_y , lcd.LCD_W , 12 , color );
}
	
void photo_page_prev(){
	if( curr_photo_image_index ==  0 )
		return ;
	else
		curr_photo_image_index -= 1;
	uint32_t offset_size = PHOTO_IMAGE_BASE_ADDR + curr_photo_image_index * ONE_PHOTO_IMAGE_SIZE;
	uint16_t color[320*20];
	uint8_t i;
	uint16_t start_y = 0;
	for(i = 0 ; i < 8 ; i++){
		Eflash_bsp_read( &eflash , offset_size , ( uint8_t *)color , 320*40 );
        offset_size += 320*40;
		LCD_bsp_draw_buff( &lcd , 0 , start_y , lcd.LCD_W , 20 , color );
        start_y += 20;
    }
	Eflash_bsp_read( &eflash , offset_size , ( uint8_t *)color , 320*24 );
	LCD_bsp_draw_buff( &lcd , 0 , start_y , lcd.LCD_W , 12 , color );
}



uint8_t deal_photo_page_event( EncoderKeyState key_state ){
	uint8_t status = photo_label_index + 1;
	switch (key_state){
        case EncoderKey_Left:
            photo_page_prev();
            break;
        case EncoderKey_Right:
			photo_page_next();
			break;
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