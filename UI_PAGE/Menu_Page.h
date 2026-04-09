#ifndef __MENU_PAGE_H_
#define __MENU_PAGE_H_

#include "AuroLabel.h"
#include "encoderkey_bsp_drv.h"


enum menu_index{
	gif_label_index = 0,
	nrf_remote_control_index,
	enter_balance_car_mode_index,
	quit_balance_car_mode_index,
	motor_info_label_index,
	photo_label_index,
};


typedef struct Menu_Page_Info{
	uint8_t curr_index;
	uint8_t max_index;
	uint8_t min_index;
	int start_x[6];
	int end_x[6];
	AuroLabel_Info title_label;
	AuroLabel_Info label[6];
}Menu_Page_Info;



void menu_page_load(Menu_Page_Info *page);
void menu_page_reload(Menu_Page_Info *page);
void menu_page_unload( Menu_Page_Info *page );


void menu_page_label_next( Menu_Page_Info *page );
void menu_page_label_prev( Menu_Page_Info *page );


uint8_t deal_menu_page_event( Menu_Page_Info *page , EncoderKeyState key_state );





#endif