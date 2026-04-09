#include "Page_Manage.h"
#include "Gif_Page.h"
#include "Photo_Page.h"
#include "Menu_Page.h"
#include "Motor_info_Page.h"
#include "Nrf_Remote_Ctrl_Page.h"

#include "LcdEvent.h"
#include "AuroCar.h"

Page_Manage_Info manage;

uint8_t curr_page;

void page_manage_init(){
	curr_page = 0;
	menu_page_load( &manage.menu_page );
	motor_info_page_load();
}


void dealEncoderkeyEvent( EncoderKeyState key_state){
	if( curr_page == 0){
		curr_page = deal_menu_page_event( &manage.menu_page , key_state );	
		if( curr_page == gif_label_index + 1 ){
			LCD_bsp_draw_full( &lcd , BG_COLOR );
			update_gif_image_page();
		}
		else if( curr_page == nrf_remote_control_index + 1 ){
			AuroCar_WireLessControl();
			LCD_bsp_draw_full( &lcd , BG_COLOR );
			nrf_remote_ctrl_page_load();
		}
		else if( curr_page == enter_balance_car_mode_index + 1){
			AuroCar_enter();
			curr_page = 0;
		}
		else if( curr_page == quit_balance_car_mode_index + 1 ){
			AuroCar_exit();
			curr_page = 0;
		}
		else if( curr_page == motor_info_label_index + 1){
			LCD_bsp_draw_full( &lcd , BG_COLOR );
			motor_info_page_reloadid();
			motor_info_page_reload();
		}
		else if( curr_page == photo_label_index + 1)
			photo_page_next();
			
	}
	else if( curr_page == gif_label_index + 1 ){
		curr_page = deal_gif_page_event( key_state );
		if( curr_page == 0 ){
			menu_page_reload( &manage.menu_page );
		}
		
	}
	else if( curr_page == nrf_remote_control_index + 1 ){
		curr_page = deal_nrf_remote_ctrl_page_event( key_state );
		if( curr_page == 0 ){
			menu_page_reload( &manage.menu_page );
			nrf24l01.mode_change_flag = 2;		//恢复为接收模式
		}
	}
	else if( curr_page == motor_info_label_index + 1 ){
		curr_page = deal_motor_info_page_event( key_state );
		if( curr_page == 0 ){
			menu_page_reload( &manage.menu_page );
		}
	}
	else if( curr_page == photo_label_index + 1  ){
		curr_page = deal_photo_page_event( key_state );
		if( curr_page == 0 ){
			menu_page_reload( &manage.menu_page );
		}
	}
}