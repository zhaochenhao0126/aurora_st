
#include "AuroUICOMM.h"
#include "AuroFont.h"
#include "AuroImage.h"
AuroUI_Status ui_status;

void AuroUI_Recv_Data( COMM_MSG_PACKAGE package){
	if((package.func2 & (char)0xF0) == (char)0x00 ){
		switch ( package.func2) {
            case 0x01: ui_set_fontsizebig_param( package );break; 	 
			case 0x02: ui_set_fontsizemiddle_param( package );break;
			case 0x03: ui_set_fontsizesmall_param( package );break;
        }
	}
	else if((package.func2 & (char)0xF0) == (char)0x10 ){
        switch ( package.func2) {
            case 0x10: ui_set_logoimage_param( package ); break; 
			case 0x11: ui_set_bootimage_param( package ); break; 
			case 0x12: ui_set_photoimage_param( package ); break; 
        }
    }
	else if( package.func2 == 0xFF ){
		HAL_NVIC_SystemReset();  // reset
	}
}

void AuroUI_Recv_RealData( uint8_t *data , uint16_t len){
	if( ui_status.status == font_size_big_status ){
		update_font_data( font_size_big , ui_status.curr_file_size , data , len );
		ui_status.curr_file_size += len;
	}
	else if( ui_status.status == font_size_middle_status ){
		update_font_data( font_size_middle , ui_status.curr_file_size , data , len );
		ui_status.curr_file_size += len;
	}
	else if( ui_status.status == font_size_small_status ){
		update_font_data( font_size_small , ui_status.curr_file_size , data , len );
		ui_status.curr_file_size += len;
	}
	else if(  ui_status.status == logo_image_status ) {
		update_logo_image( ui_status.curr_file_size , data , len );
		ui_status.curr_file_size += len;
	}
	else if(  ui_status.status == boot_image_status ) {
		update_gif_image( ui_status.curr_file_size , data , len );
		ui_status.curr_file_size += len;
	}
	else if(  ui_status.status == photo_image_status ) {
		update_photo_image( ui_status.curr_file_size , data , len );
		ui_status.curr_file_size += len;
	}
	//数据接收结束
	if( ui_status.curr_file_size >= ui_status.totoal_file_size ){
		protocol_status = inst_status;
		
	}
}


void ui_set_logoiamge_param( COMM_MSG_PACKAGE package ){

}

void ui_set_fontsizebig_param( COMM_MSG_PACKAGE package ){
	delete_font_data( font_size_big );
	ui_status.status = font_size_big_status;
	ui_status.curr_file_size = 0;
	ui_status.totoal_file_size = package.data1.u32_data;
	protocol_status = file_status;
}
void ui_set_fontsizemiddle_param( COMM_MSG_PACKAGE package ){
	delete_font_data( font_size_middle );
	
	ui_status.status = font_size_middle_status;
	ui_status.curr_file_size = 0;
	ui_status.totoal_file_size = package.data1.u32_data;
	protocol_status = file_status;
}
void ui_set_fontsizesmall_param( COMM_MSG_PACKAGE package ){
	delete_font_data( font_size_small );
	
	ui_status.status = font_size_small_status;
	ui_status.curr_file_size = 0;
	ui_status.totoal_file_size = package.data1.u32_data;
	protocol_status = file_status;
}


void ui_set_logoimage_param( COMM_MSG_PACKAGE package ){
	delete_logo_image();
	
	ui_status.status = logo_image_status;
	ui_status.curr_file_size = 0;
	ui_status.totoal_file_size = package.data1.u32_data;
	protocol_status = file_status;
}

void ui_set_bootimage_param( COMM_MSG_PACKAGE package ){
	delete_gif_image();
	
	ui_status.status = boot_image_status;
	ui_status.curr_file_size = 0;
	ui_status.totoal_file_size = package.data1.u32_data;
	protocol_status = file_status;
}
void ui_set_photoimage_param( COMM_MSG_PACKAGE package ){
	delete_photo_image();
	
	ui_status.status = photo_image_status;
	ui_status.curr_file_size = 0;
	ui_status.totoal_file_size = package.data1.u32_data;
	protocol_status = file_status;
}


