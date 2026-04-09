#ifndef __PAGE_MANAGE_H_
#define __PAGE_MANAGE_H_


#include "Menu_Page.h"
#include "encoderkey_bsp_drv.h"



typedef struct Page_Manage_Info{
	Menu_Page_Info menu_page;
}Page_Manage_Info;



void page_manage_init();

void dealEncoderkeyEvent( EncoderKeyState key_state);


#endif