#include "Menu_Page.h"
#include <stdlib.h>
#include "string.h"
#include "AuroImage.h"
#include "LcdEvent.h"

void menu_page_load(Menu_Page_Info *page){
	//page = (Menu_Page_Info *)malloc(sizeof(Menu_Page_Info));
	
	
	page->curr_index = 0;
	page->max_index = 6;
	page->min_index = 0;
	
	page->title_label.color = 0x0000;
	page->title_label.sel_color = BG_COLOR;
	page->title_label.font.font_size = font_size_big ;
	page->title_label.x = 82;
	page->title_label.y = 0;
	strcpy(page->title_label.str,"AuroraFOC");
	AuroLabel_draw_str(  page->title_label ); 

	uint8_t i;
	uint16_t buff[100*5];
	for( i = 0 ; i < 10; i++){
		Eflash_bsp_read( &eflash , LOGO_IMAGE_BASE_ADDR + (100 * 5 * 2) * i, (uint8_t *)buff , 1000 );
		LCD_bsp_draw_buff( &lcd , 110 , 121  + i * 5 , 100, 5 , buff );
	}
	
	
	page->label[gif_label_index].color 		= 0x0000;
	page->label[gif_label_index].sel_color  = BG_COLOR;
	page->label[gif_label_index].font.font_size  = font_size_middle;
	strcpy(page->label[gif_label_index].str,"GIF动画显示");
	page->start_x[gif_label_index] = 160 - ( strlen(page->label[gif_label_index].str) / 2 ) * 9;
	page->end_x[gif_label_index]   = 30 - ( strlen(page->label[gif_label_index].str)  ) * 9;
	page->label[gif_label_index].x = 160 - ( strlen(page->label[gif_label_index].str) / 2 ) * 9;
	page->label[gif_label_index].y = 65;

	AuroLabel_draw_str(  page->label[gif_label_index] ); 
	
	
	page->label[nrf_remote_control_index].color 		= 0x0000;
	page->label[nrf_remote_control_index].sel_color  = BG_COLOR;
	page->label[nrf_remote_control_index].font.font_size  = font_size_middle;
    strcpy(page->label[nrf_remote_control_index].str,"NRF遥控器");
	page->start_x[nrf_remote_control_index] = 160 - ( strlen(page->label[nrf_remote_control_index].str) / 2 ) * 9;
	page->end_x[nrf_remote_control_index]   = 30 - ( strlen(page->label[nrf_remote_control_index].str)) * 9;
	page->label[nrf_remote_control_index].x = 285;
	page->label[nrf_remote_control_index].y = 65;
	AuroLabel_draw_str(  page->label[nrf_remote_control_index] ); 
	
		
	page->label[enter_balance_car_mode_index].color 		= 0x0000;
	page->label[enter_balance_car_mode_index].sel_color  = BG_COLOR;
	page->label[enter_balance_car_mode_index].font.font_size  = font_size_middle;
    strcpy(page->label[enter_balance_car_mode_index].str,"进入平衡车模式");
	page->start_x[enter_balance_car_mode_index] = 160 - ( strlen(page->label[enter_balance_car_mode_index].str) / 2 ) * 9;
	page->end_x[enter_balance_car_mode_index]   = 30 - ( strlen(page->label[enter_balance_car_mode_index].str)) * 9;
	page->label[enter_balance_car_mode_index].x = 285;
	page->label[enter_balance_car_mode_index].y = 65;
	AuroLabel_draw_str(  page->label[enter_balance_car_mode_index] ); 
	
	page->label[quit_balance_car_mode_index].color 		= 0x0000;
	page->label[quit_balance_car_mode_index].sel_color  = BG_COLOR;
	page->label[quit_balance_car_mode_index].font.font_size  = font_size_middle;
    strcpy(page->label[quit_balance_car_mode_index].str,"退出平衡车模式");
	page->start_x[quit_balance_car_mode_index] = 160 - ( strlen(page->label[quit_balance_car_mode_index].str) / 2 ) * 9;
	page->end_x[quit_balance_car_mode_index]   = 30 - ( strlen(page->label[quit_balance_car_mode_index].str)) * 9;
	page->label[quit_balance_car_mode_index].x = 285;
	page->label[quit_balance_car_mode_index].y = 65;
	AuroLabel_draw_str(  page->label[quit_balance_car_mode_index] ); 
	
	
	
	page->label[motor_info_label_index].color 		= 0x0000;
	page->label[motor_info_label_index].sel_color  = BG_COLOR;
	page->label[motor_info_label_index].font.font_size  = font_size_middle;
    strcpy(page->label[motor_info_label_index].str,"电机信息显示");
	page->start_x[motor_info_label_index] = 160 - ( strlen(page->label[motor_info_label_index].str) / 2 ) * 9;
	page->end_x[motor_info_label_index]   = 30 - ( strlen(page->label[motor_info_label_index].str)) * 9;
	page->label[motor_info_label_index].x = 285;
	page->label[motor_info_label_index].y = 65;
	AuroLabel_draw_str(  page->label[motor_info_label_index] ); 
	
	
	
	page->label[photo_label_index].color 		= 0x0000;
	page->label[photo_label_index].sel_color  = BG_COLOR;
	page->label[photo_label_index].font.font_size  = font_size_middle;
	strcpy(page->label[photo_label_index].str,"电子相册");
	page->start_x[photo_label_index] = 160 - ( strlen(page->label[photo_label_index].str) / 2 ) * 9;
	page->end_x[photo_label_index]   = 30 - ( strlen(page->label[photo_label_index].str) ) * 9;
	page->label[photo_label_index].x = 285;
	page->label[photo_label_index].y = 65;
}
void menu_page_reload(Menu_Page_Info *page){
	page->title_label.color = 0x0000;
	page->title_label.sel_color = BG_COLOR;
	page->title_label.font.font_size = font_size_big ;
	page->title_label.x = 82;
	page->title_label.y = 0;
	strcpy(page->title_label.str,"AuroraFOC");
	AuroLabel_draw_str(  page->title_label ); 

	uint8_t i;
	uint16_t buff[100*5];
	for( i = 0 ; i < 10; i++){
		Eflash_bsp_read( &eflash , LOGO_IMAGE_BASE_ADDR + (100 * 5 * 2) * i, (uint8_t *)buff , 1000 );
		LCD_bsp_draw_buff( &lcd , 110 , 121  + i * 5 , 100, 5 , buff );
	}
	for( i = 0 ; i < page->max_index ; i++ ){
		AuroLabel_draw_str(  page->label[i] );
	}
}
void menu_page_unload( Menu_Page_Info *page ){
	//free( page );
}

void menu_page_label_next( Menu_Page_Info *page ){
	uint8_t flag = 0;
	if( page->curr_index == page->max_index -1 )
		return;
	uint16_t i;
	uint16_t buff[320*15];
	for( i = 0 ; i < 320*15 ; i++)
		buff[i] = 0xFFFF;
	while( 1 ){
		
		for( i = 0 ; i < 30; i+=15){
			LCD_bsp_draw_buff( &lcd , 0 , 65 + i , 320 , 15 , buff );
		}
		if( flag == 1){
			page->label[ page->curr_index ].x = page->end_x[page->curr_index];
			page->label[ page->curr_index +1 ].x = page->start_x[ page->curr_index +1 ];
			
			AuroLabel_draw_str(  page->label[page->curr_index] ); 
			AuroLabel_draw_str(  page->label[page->curr_index + 1] ); 
			page->curr_index += 1;
			if( page->curr_index != page->max_index -1){
				page->label[ page->curr_index + 1 ].x = 285;
				AuroLabel_draw_str(  page->label[page->curr_index + 1] ); 
			}
			break;
		}

		page->label[ page->curr_index ].x = page->label[ page->curr_index ].x - 5;
		page->label[ page->curr_index +1 ].x = page->label[ page->curr_index +1].x - 5;
		
		page->label[ page->curr_index ].color = 0x0000;
		page->label[ page->curr_index + 1].color = 0x0000;
		AuroLabel_draw_str(  page->label[page->curr_index] ); 
		AuroLabel_draw_str(  page->label[page->curr_index + 1] ); 
		if( page->label[ page->curr_index +1 ].x - page->start_x[ page->curr_index +1 ] < 0 )
			flag = 1;
		else if( page->label[ page->curr_index +1 ].x < 100 )
			flag = 1;

		uint32_t delay = 0xffff;
		while( delay--);
	}
	
	
}
void menu_page_label_prev( Menu_Page_Info *page ){
	uint8_t flag = 0;
	if( page->curr_index == page->min_index )
		return;
	uint16_t i;
	uint16_t buff[320*15];
	for( i = 0 ; i < 320*15 ; i++)
		buff[i] = 0xFFFF;
	while( 1 ){
		for( i = 0 ; i < 30; i+=15){
			LCD_bsp_draw_buff( &lcd , 0 , 65 + i , 320 , 15 , buff );
		}
		if( flag == 1){
			page->label[ page->curr_index ].x = 285;
			page->label[ page->curr_index - 1 ].x = page->start_x[ page->curr_index - 1 ];

			AuroLabel_draw_str(  page->label[page->curr_index] ); 
			AuroLabel_draw_str(  page->label[page->curr_index - 1] ); 
			page->curr_index -= 1;
			if( page->curr_index != page->min_index ){
				page->label[ page->curr_index - 1 ].x = page->end_x[ page->curr_index - 1 ];
				AuroLabel_draw_str(  page->label[page->curr_index - 1] ); 
			}
			break;
		}
		
		page->label[ page->curr_index ].x = page->label[ page->curr_index ].x + 5;
		page->label[ page->curr_index - 1 ].x = page->label[ page->curr_index -1 ].x + 5;
		page->label[ page->curr_index ].color = 0x0000;
		page->label[ page->curr_index - 1].color = 0x0000;
		AuroLabel_draw_str(  page->label[page->curr_index] ); 
		AuroLabel_draw_str(  page->label[page->curr_index - 1] ); 
		
	
		if( page->label[ page->curr_index - 1 ].x - page->start_x[ page->curr_index - 1 ] > 0 )
			flag = 1;
		else if( page->label[ page->curr_index - 1 ].x > 200 )
			flag = 1;
		uint32_t delay = 0xffff;
		while( delay--);
	}
}


uint8_t deal_menu_page_event( Menu_Page_Info *page , EncoderKeyState key_state ){
	switch (key_state){
        case EncoderKey_Left:
            menu_page_label_prev( page );
            break;
        case EncoderKey_Right:
			menu_page_label_next( page );
			break;
		case EncoderKey_Click:
			return page->curr_index + 1;
			break;
		case EncoderKey_LClick:
			HAL_NVIC_SystemReset();
			break;
		default:
			break;
	}
	return 0;
}
 

