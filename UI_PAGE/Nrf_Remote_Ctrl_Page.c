
#include "Nrf_Remote_Ctrl_Page.h"
#include "Menu_Page.h"
#include "LcdEvent.h"
#include "AuroLabel.h"
#include "stdio.h"
#include "AuroCar.h"
void nrf_remote_ctrl_page_load(){
	AuroLabel_Info title;


	title.color = 0x00;
	title.sel_color = BG_COLOR;
	title.font.font_size = font_size_big;
	title.x = 52;
	title.y = 10;
	snprintf( title.str , 50 , "NRF无线控制器");
	AuroLabel_draw_str(title);
	
}

#define center_x 	160
#define center_y 	86

uint16_t last_x = 0,last_y = 0;
void update_nrf_ctrl_state(){
	static uint16_t nrf_times = 0;
	
	nrf_times += 1;
	if( nrf_times == 1500 )
		nrf_times = 0;
	else
		return;
	
	float speed_p; //系数
	float turn_p;  //系数
	uint16_t x,y;
	speed_p = car.mpu6050.angle.pitch / 90.0f;
	turn_p  = car.mpu6050.angle.roll / 90.0f;
	
	x = center_x - turn_p  * 100;
	y = center_y + speed_p * 100;
	
	
	uint16_t buff[100] , i;
	for( i = 0 ; i < 100 ;i++ )
		buff[i] = BG_COLOR;
	LCD_bsp_draw_buff(&lcd ,last_x , last_y , 10,10,buff);
	for( i = 0 ; i < 100 ;i++ )
		buff[i] = 0xFE00;
	LCD_bsp_draw_buff(&lcd ,x , y , 10,10,buff);
	
	last_x = x;
	last_y = y;
}


uint8_t deal_nrf_remote_ctrl_page_event( EncoderKeyState key_state ){
	uint8_t status = nrf_remote_control_index + 1;
	update_nrf_ctrl_state();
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