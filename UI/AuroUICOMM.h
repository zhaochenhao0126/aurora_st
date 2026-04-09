

#ifndef __AURORACOMM_H_
#define __AURORACOMM_H_

#include "main.h"
#include "protocol.h"


typedef enum UI_status{
	NONE = 0,
	font_size_big_status,
	font_size_middle_status,
	font_size_small_status,
	
	logo_image_status,
	boot_image_status,
	photo_image_status,
}UI_status;


typedef struct AuroUI_Status{
	UI_status status;
	uint32_t curr_file_size;
	uint32_t totoal_file_size;
}AuroUI_Status;






void AuroUI_Recv_Data( COMM_MSG_PACKAGE package );
void AuroUI_Recv_RealData( uint8_t *data , uint16_t len);


void ui_set_logoiamge_param( COMM_MSG_PACKAGE package );
void ui_set_fontsizebig_param( COMM_MSG_PACKAGE package );
void ui_set_fontsizemiddle_param( COMM_MSG_PACKAGE package );
void ui_set_fontsizesmall_param( COMM_MSG_PACKAGE package );


void ui_set_logoimage_param( COMM_MSG_PACKAGE package );
void ui_set_bootimage_param( COMM_MSG_PACKAGE package );
void ui_set_photoimage_param( COMM_MSG_PACKAGE package );




#endif